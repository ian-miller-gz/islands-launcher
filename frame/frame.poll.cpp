// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

void LAUNCHER::poll() {
  RUNS::poll();
  LIBRARY::poll();
  STORE::poll();
  STORE::reach();
  WIRE::poll();
  KNOWN::poll();
  QUEUE::poll();
  LINE::poll();
  EVERYTHING::poll();
  SOURCES::poll();
  LOGS::poll();
  SETTINGS::poll();
  WIDE::poll();
  BEAMS::poll();
}
