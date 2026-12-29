// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

void LAUNCHER::react() {
  BEAMS::react();
  CARDS::react();
  MENU::poll();
  PAGES::react();
}
