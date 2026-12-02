#include "common/diagnostics.h"

#include "common/hostStats.h"
#include "common/logging/log.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <thread>
#include <vector>
#include <fmt/format.h>

#if defined(_WIN32)
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#else
#include <unistd.h>
#endif

namespace Common::Diagnostics {

namespace {

constexpr size_t FrameBucketCount = 64;

struct FramePacingStats {
	uint64_t count = 0;
	uint64_t total_ns = 0;
	uint64_t max_ns = 0;
	uint64_t hitches_50ms = 0;
	std::array<uint64_t, FrameBucketCount> histogram {};
};

std::mutex      g_file_mutex;
std::mutex      g_event_mutex;
std::FILE*      g_file = nullptr;
const char*     g_file_location = "emulator-directory";
std::set<std::string> g_events;
std::atomic<bool> g_initialized {false};
std::jthread   g_host_sampler;
std::chrono::steady_clock::time_point g_next_gpu_report {};
std::atomic<uint64_t> g_last_flip_ns {};
std::atomic<uint64_t> g_frame_count {};
std::atomic<uint64_t> g_frame_total_ns {};
std::atomic<uint64_t> g_frame_max_ns {};
std::atomic<uint64_t> g_frame_hitches_50ms {};
std::array<std::atomic<uint64_t>, FrameBucketCount> g_frame_histogram {};

std::filesystem::path ExecutableDirectory() {
#if defined(_WIN32)
	std::array<wchar_t, 32768> path {};
	const auto length = GetModuleFileNameW(nullptr, path.data(), static_cast<DWORD>(path.size()));
	if (length != 0 && length < path.size()) {
		return std::filesystem::path(std::wstring(path.data(), length)).parent_path();
	}
#elif defined(__APPLE__)
	uint32_t size = 0;
	(void)_NSGetExecutablePath(nullptr, &size);
	std::vector<char> path(size);
	if (size != 0 && _NSGetExecutablePath(path.data(), &size) == 0) {
		return std::filesystem::path(path.data()).parent_path();
	}
#else
	std::error_code error;
	const auto      path = std::filesystem::read_symlink("/proc/self/exe", error);
	if (!error) {
		return path.parent_path();
	}
#endif
	std::error_code fallback_error;
	return std::filesystem::current_path(fallback_error);
}

std::FILE* OpenFile(const std::filesystem::path& path, const char* mode) {
#if defined(_WIN32)
	const wchar_t* wide_mode = mode[0] == 'w' ? L"w" : L"a";
	return _wfopen(path.c_str(), wide_mode);
#else
	return std::fopen(path.c_str(), mode);
#endif
}

std::string Percent(const std::optional<double>& value) {
	return value ? std::to_string(static_cast<int>(*value + 0.5)) + "%" : "n/a";
}

double MiB(const std::optional<uint64_t>& bytes) {
	return bytes ? static_cast<double>(*bytes) / (1024.0 * 1024.0) : 0.0;
}

std::string MemoryLabel(const std::optional<uint64_t>& bytes) {
	return bytes ? fmt::format("{:.0f}MiB", MiB(bytes)) : "n/a";
}

std::string RateLabel(const std::optional<double>& bytes_per_second) {
	return bytes_per_second ? fmt::format("{:.2f}MiB/s", *bytes_per_second / (1024.0 * 1024.0))
	                        : "n/a";
}

void StoreMax(std::atomic<uint64_t>& target, uint64_t value) noexcept {
	auto current = target.load(std::memory_order_relaxed);
	while (value > current &&
	       !target.compare_exchange_weak(current, value, std::memory_order_relaxed)) {
	}
}

FramePacingStats TakeFramePacingStats() noexcept {
	FramePacingStats stats;
	stats.count        = g_frame_count.exchange(0, std::memory_order_relaxed);
	stats.total_ns     = g_frame_total_ns.exchange(0, std::memory_order_relaxed);
	stats.max_ns       = g_frame_max_ns.exchange(0, std::memory_order_relaxed);
	stats.hitches_50ms = g_frame_hitches_50ms.exchange(0, std::memory_order_relaxed);
	for (size_t i = 0; i < stats.histogram.size(); i++) {
		stats.histogram[i] = g_frame_histogram[i].exchange(0, std::memory_order_relaxed);
	}
	return stats;
}

double PercentileMs(const FramePacingStats& stats, uint64_t percentile) {
	const uint64_t target = (stats.count * percentile + 99) / 100;
	uint64_t       seen   = 0;
	for (size_t i = 0; i < stats.histogram.size(); i++) {
		seen += stats.histogram[i];
		if (seen >= target) {
			return static_cast<double>(std::min(i + 1, stats.histogram.size() - 1));
		}
	}
	return 0.0;
}

void ReportFramePacing() {
	const auto stats = TakeFramePacingStats();
	if (stats.count == 0) {
		WriteLine("FRAME_PACING guest_flip_intervals count=0 no_flips_since_last_report");
		return;
	}
	WriteLine(fmt::format(
	    "FRAME_PACING guest_flip_intervals count={} avg={:.2f}ms p95_floor={:.0f}ms p99_floor={:.0f}ms "
	    "worst={:.2f}ms hitches_ge_50ms={}",
	    stats.count, static_cast<double>(stats.total_ns) / static_cast<double>(stats.count) / 1e6,
	    PercentileMs(stats, 95), PercentileMs(stats, 99),
	    static_cast<double>(stats.max_ns) / 1e6, stats.hitches_50ms));
}

void SampleHost(const std::stop_token& stop) {
	HostStatsSampler sampler;
	(void)sampler.Sample();
	std::this_thread::sleep_for(std::chrono::seconds(1));
	auto next = std::chrono::steady_clock::now();
	while (!stop.stop_requested()) {
		const auto stats = sampler.Sample();
		WriteLine(fmt::format(
		    "HOST cpu_process_all_cores={} cpu_system={} threads={} ram_process={} ram_system={}/{} "
		    "page_faults={}/s io_read={} io_write={}",
		    Percent(stats.process_cpu_percent), Percent(stats.system_cpu_percent),
		    stats.thread_count ? std::to_string(*stats.thread_count) : "n/a",
		    MemoryLabel(stats.process_memory), MemoryLabel(stats.system_memory_used),
		    MemoryLabel(stats.system_memory_total),
		    stats.page_faults_per_s ? fmt::format("{:.0f}", *stats.page_faults_per_s) : "n/a",
		    RateLabel(stats.disk_read_per_s), RateLabel(stats.disk_write_per_s)));
		ReportFramePacing();
		next += std::chrono::seconds(30);
		while (!stop.stop_requested() && std::chrono::steady_clock::now() < next) {
			std::this_thread::sleep_for(std::chrono::seconds(1));
		}
	}
}

bool IsUsefulEvent(std::string_view lower) {
	static constexpr std::array<std::string_view, 6> markers {
		"exception", "fatal", "error", "failed", "device lost", "gpu fault"
	};
	return std::any_of(markers.begin(), markers.end(),
	                   [lower](std::string_view marker) { return lower.find(marker) != std::string_view::npos; });
}

} // namespace

void Initialize() {
	if (g_initialized.exchange(true, std::memory_order_acq_rel)) {
		return;
	}

	const auto path = ExecutableDirectory() / "kyty-diagnostics.log";
	const auto mode = std::getenv(Log::RelaunchedVariable) == nullptr ? "w" : "a";
	g_file = OpenFile(path, mode);
	if (g_file == nullptr) {
		std::error_code error;
		const auto fallback = std::filesystem::current_path(error) / "kyty-diagnostics.log";
		if (!error && fallback != path) {
			g_file = OpenFile(fallback, mode);
			if (g_file != nullptr) {
				g_file_location = "working-directory";
			}
		}
	}
	if (g_file == nullptr) {
		g_initialized.store(false, std::memory_order_release);
		std::fprintf(stderr, "Diagnostics: cannot open kyty-diagnostics.log beside the emulator\n");
		return;
	}

	WriteLine("SESSION started; snapshots every 30 seconds; GPU utilization is not reported when unavailable");
	WriteLine(fmt::format("FILE kyty-diagnostics.log location={}", g_file_location));
	g_host_sampler = std::jthread(SampleHost);
}

void Shutdown() {
	if (!g_initialized.load(std::memory_order_acquire)) {
		return;
	}
	if (g_host_sampler.joinable()) {
		g_host_sampler.request_stop();
		g_host_sampler.join();
	}
	WriteLine("SESSION ended");
	std::scoped_lock lock(g_file_mutex);
	if (g_file != nullptr) {
		std::fclose(g_file);
		g_file = nullptr;
	}
	g_initialized.store(false, std::memory_order_release);
}

void WriteLine(std::string_view line) {
	std::scoped_lock lock(g_file_mutex);
	if (g_file == nullptr) {
		return;
	}
	const auto now = std::chrono::system_clock::now();
	const auto time = std::chrono::system_clock::to_time_t(now);
	std::tm local {};
#if defined(_WIN32)
	localtime_s(&local, &time);
#else
	localtime_r(&time, &local);
#endif
	std::fprintf(g_file, "%02d:%02d:%02d ", local.tm_hour, local.tm_min, local.tm_sec);
	std::fwrite(line.data(), 1, line.size(), g_file);
	std::fputc('\n', g_file);
	std::fflush(g_file);
}

void WriteEvent(std::string_view line) {
	if (!g_initialized.load(std::memory_order_acquire)) {
		return;
	}
	std::string event(line.substr(0, 2048));
	{
		std::scoped_lock lock(g_event_mutex);
		if (g_events.size() >= 500 || !g_events.insert(event).second) {
			return;
		}
	}
	WriteLine("EVENT " + event);
}

void CaptureLog(std::string_view text) {
	if (!g_initialized.load(std::memory_order_acquire)) {
		return;
	}
	for (size_t start = 0; start < text.size();) {
		const auto end = text.find('\n', start);
		const auto line = text.substr(start, end == std::string_view::npos ? text.size() - start : end - start);
		start = end == std::string_view::npos ? text.size() : end + 1;
		std::string lower(line);
		std::transform(lower.begin(), lower.end(), lower.begin(),
		               [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
		if (!IsUsefulEvent(lower)) {
			continue;
		}
		WriteEvent(line);
	}
}

void RecordMainFlip() noexcept {
	if (!g_initialized.load(std::memory_order_relaxed)) {
		return;
	}
	const auto now_ns = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(
	                                              std::chrono::steady_clock::now().time_since_epoch())
	                                              .count());
	const auto previous = g_last_flip_ns.exchange(now_ns, std::memory_order_relaxed);
	if (previous == 0 || now_ns <= previous) {
		return;
	}
	const auto interval = now_ns - previous;
	g_frame_count.fetch_add(1, std::memory_order_relaxed);
	g_frame_total_ns.fetch_add(interval, std::memory_order_relaxed);
	StoreMax(g_frame_max_ns, interval);
	if (interval >= 50'000'000) {
		g_frame_hitches_50ms.fetch_add(1, std::memory_order_relaxed);
	}
	const auto bucket = std::min<uint64_t>(interval / 1'000'000, FrameBucketCount - 1);
	g_frame_histogram[bucket].fetch_add(1, std::memory_order_relaxed);
}

bool GpuReportDue() {
	if (!g_initialized.load(std::memory_order_acquire)) {
		return false;
	}
	const auto now = std::chrono::steady_clock::now();
	if (g_next_gpu_report == std::chrono::steady_clock::time_point {} || now >= g_next_gpu_report) {
		g_next_gpu_report = now + std::chrono::seconds(30);
		return true;
	}
	return false;
}

} // namespace Common::Diagnostics
