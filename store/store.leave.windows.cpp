// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

#if SR_PLATFORM == SR_WINDOWS
void LAUNCHER::STORE::WORK::leave(SHELL::OS::Process &shell, const String &) {
  SHELL::OS::PROCESS::stop(shell);
}

void LAUNCHER::STORE::WORK::poll() {}

void LAUNCHER::STORE::WORK::close() {}

auto LAUNCHER::STORE::WORK::GET::leaving() -> Flag { return false; }
#endif
