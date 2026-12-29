// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

void LAUNCHER::STORE::remove(Whole row) {
  if (row < offers.size() && offers[row].installed)
    UNINSTALL::ask(GET::placed(offers[row]));
}

auto LAUNCHER::STORE::GET::working(const Offer &offer) -> Flag {
  return installing < offers.size() && offers[installing].leaf == offer.leaf;
}

auto LAUNCHER::STORE::GET::fetching() -> Flag {
  const String now = step();
  return now == ASKING || now == FETCHING;
}
