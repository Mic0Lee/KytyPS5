#ifndef KYTY_COMMON_DIAGNOSTICS_H_
#define KYTY_COMMON_DIAGNOSTICS_H_

#include <string_view>

namespace Common::Diagnostics {

void Initialize();
void Shutdown();
void WriteLine(std::string_view line);
void WriteEvent(std::string_view line);
void CaptureLog(std::string_view text);
void RecordMainFlip() noexcept;
[[nodiscard]] bool GpuReportDue();

struct Lifecycle {
	static constexpr const char* name       = "Diagnostics";
	static constexpr auto        initialize = Diagnostics::Initialize;
	static constexpr auto        shutdown   = Diagnostics::Shutdown;
	static constexpr auto        emergency_shutdown = Diagnostics::Shutdown;
};

} // namespace Common::Diagnostics

#endif // KYTY_COMMON_DIAGNOSTICS_H_
