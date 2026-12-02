#ifndef EMULATOR_SRC_GRAPHICS_HOST_GPU_NULLPRTWORKAROUND_H_
#define EMULATOR_SRC_GRAPHICS_HOST_GPU_NULLPRTWORKAROUND_H_

#include <cstdint>

namespace Libs::Graphics {

inline bool BrokenNullPrt(uint32_t vendor_id, uint32_t driver_id, uint32_t driver_version) {
	constexpr uint32_t AmdVendorId      = 0x1002;
	constexpr uint32_t MesaRadvDriverId = 3;
	constexpr uint32_t RadvFixedVersion = (26u << 22u) | (2u << 12u);
	return vendor_id == AmdVendorId &&
	       (driver_id != MesaRadvDriverId || driver_version < RadvFixedVersion);
}

inline bool WantZeroPageTable(const char* force, uint32_t vendor_id, uint32_t driver_id,
                              uint32_t driver_version) {
	if (force != nullptr && force[0] == '1' && force[1] == '\0') {
		return true;
	}
	if (force != nullptr && force[0] == '0' && force[1] == '\0') {
		return false;
	}
	return BrokenNullPrt(vendor_id, driver_id, driver_version);
}

} // namespace Libs::Graphics

#endif // EMULATOR_SRC_GRAPHICS_HOST_GPU_NULLPRTWORKAROUND_H_
