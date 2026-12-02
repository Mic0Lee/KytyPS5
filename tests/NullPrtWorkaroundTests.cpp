#include "graphics/host_gpu/nullPrtWorkaround.h"

#include <cstdio>
#include <cstdlib>

using Libs::Graphics::BrokenNullPrt;
using Libs::Graphics::WantZeroPageTable;

namespace {

void Check(bool value, const char* message) {
	if (!value) {
		std::fprintf(stderr, "NullPrtWorkaroundTests: failed: %s\n", message);
		std::abort();
	}
}

constexpr uint32_t Version(uint32_t major, uint32_t minor, uint32_t patch) {
	return (major << 22u) | (minor << 12u) | patch;
}

} // namespace

int main() {
	constexpr uint32_t Amd      = 0x1002;
	constexpr uint32_t Nvidia   = 0x10de;
	constexpr uint32_t Radv     = 3;
	constexpr uint32_t AmdProp  = 1;
	constexpr uint32_t AmdVlk   = 2;
	constexpr uint32_t NvidiaId = 4;

	Check(BrokenNullPrt(Amd, AmdProp, Version(2, 0, 300)), "AMD proprietary driver");
	Check(BrokenNullPrt(Amd, AmdVlk, Version(26, 9, 0)), "AMDVLK driver");
	Check(BrokenNullPrt(Amd, Radv, Version(26, 1, 99)), "RADV before 26.2");
	Check(!BrokenNullPrt(Amd, Radv, Version(26, 2, 0)), "RADV 26.2");
	Check(!BrokenNullPrt(Amd, Radv, Version(27, 0, 0)), "RADV 27");
	Check(!BrokenNullPrt(Nvidia, NvidiaId, Version(580, 0, 0)), "NVIDIA driver");
	Check(WantZeroPageTable("1", Nvidia, NvidiaId, 0), "forced on");
	Check(!WantZeroPageTable("0", Amd, AmdProp, 0), "forced off");
	Check(WantZeroPageTable(nullptr, Amd, AmdProp, 0), "automatic AMD selection");
	Check(!WantZeroPageTable(nullptr, Nvidia, NvidiaId, 0), "automatic NVIDIA selection");
	Check(WantZeroPageTable("", Amd, AmdProp, 0), "unknown setting uses driver selection");
	Check(WantZeroPageTable("1x", Amd, AmdProp, 0), "invalid setting uses driver selection");
	std::puts("NullPrtWorkaroundTests: all passed");
	return 0;
}
