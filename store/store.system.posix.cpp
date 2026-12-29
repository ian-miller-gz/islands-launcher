// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cartridge.hpp>

#include "../cartridge.hpp"

#if SR_PLATFORM != SR_WINDOWS

namespace LAUNCHER::STORE::ASSET {
#if defined(__linux__) && defined(__x86_64__)
const STRING::Hot TAIL = "-linux-x64.zip";
const Flag PACKED = true, COMPILES = true;
#else
const STRING::Hot TAIL = "";
const Flag PACKED = false, COMPILES = true;
#endif
}  // namespace LAUNCHER::STORE::ASSET

auto LAUNCHER::STORE::ASSET::native(const CARTRIDGE::Manifest &) -> Flag {
  return true;
}
#endif
