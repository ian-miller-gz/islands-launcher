// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <cartridge.hpp>

#include "../cartridge.hpp"

#if SR_PLATFORM == SR_WINDOWS

namespace LAUNCHER::STORE::ASSET {
namespace {
constexpr STRING::Hot AXIS = "platform", NAME = "windows";
}  // namespace

const STRING::Hot TAIL = "-windows-x64.zip";
const Flag PACKED = true, COMPILES = false;
}  // namespace LAUNCHER::STORE::ASSET

auto LAUNCHER::STORE::ASSET::native(const CARTRIDGE::Manifest &manifest)
  -> Flag {
  for (const CARTRIDGE::Demand &demand : manifest.demands)
    if (demand.axis == AXIS)
      return std::ranges::find(demand.values, NAME) != demand.values.end();
  return true;
}
#endif
