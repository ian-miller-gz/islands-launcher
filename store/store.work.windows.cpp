// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

#if SR_PLATFORM == SR_WINDOWS
void LAUNCHER::STORE::WORK::open(SHELL::OS::Process &shell) {
  SHELL::OS::PROCESS::spawn(shell);
}
#endif
