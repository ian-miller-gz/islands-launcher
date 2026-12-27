// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

void LAUNCHER::STORE::WORK::open(SHELL::OS::Process &shell) {
  SHELL::OS::PROCESS::spawn(shell);
}

auto LAUNCHER::STORE::WORK::close(SHELL::OS::Process &shell) -> Flag {
  SHELL::OS::PROCESS::stop(shell);
  return true;
}
