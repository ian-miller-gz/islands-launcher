// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

void LAUNCHER::LIBRARY::poll() {
  PICTURES::poll();
  UNINSTALL::poll();
  BACK::poll();
}
