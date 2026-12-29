// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "desktop.internal.hpp"

#if SR_PLATFORM != SR_WINDOWS

namespace LAUNCHER::DESKTOP::SYSTEM {
namespace {
constexpr STRING::Hot RUNNER = "sh ", SCRIPT = "desktop.sh";
constexpr STRING::Hot MUTE = " 2>/dev/null";
}  // namespace
}  // namespace LAUNCHER::DESKTOP::SYSTEM

auto LAUNCHER::DESKTOP::SYSTEM::first(const String &assets) -> String {
  return RUNNER + SHELL::OS::quote(assets + SCRIPT) + MUTE;
}

auto LAUNCHER::DESKTOP::SYSTEM::next(const String &) -> String { return {}; }

auto LAUNCHER::DESKTOP::SYSTEM::changed(const Vector<String> &said) -> Flag {
  return !said.empty();
}

void LAUNCHER::DESKTOP::SYSTEM::close() {}
#endif
