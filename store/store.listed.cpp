// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

auto LAUNCHER::STORE::GET::listed(const String &leaf) -> Whole {
  for (Whole at = 0; at < offers.size(); at += 1)
    if (alike(offers[at].leaf, leaf)) return at;
  return ISLANDS::SELECT::NONE;
}

auto LAUNCHER::STORE::GET::called(Whole row) -> String {
  if (row >= offers.size()) return {};
  const Offer &offer = offers[row];
  for (const String &name : {offer.name, offer.title, offer.label})
    if (!name.empty()) return name;
  return offer.leaf;
}
