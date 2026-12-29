// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

void LAUNCHER::STORE::settle() {
  for (Offer &offer : offers) installed(offer);
}
