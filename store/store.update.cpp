// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

auto LAUNCHER::STORE::GET::update(Whole row) -> Flag {
  if (row >= offers.size()) return false;
  const Offer &offer = offers[row];
  if (!offer.installed || offer.state.key == ELSEWHERE) return false;
  if (named(offer))
    return !offer.tip.empty() && offer.tip != LINE::GET::tip(offer.leaf);
  return !offer.held.empty() && !offer.release.empty() &&
         offer.held != offer.release;
}

auto LAUNCHER::STORE::GET::update(const String &leaf) -> Flag {
  return update(listed(leaf));
}

void LAUNCHER::STORE::begin(Whole row, const Vector<Step> &walk) {
  if (GET::running() || row >= offers.size()) return;
  installing = row;
  run(offers[row], walk);
}
