// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

auto LAUNCHER::STORE::forget(const String &leaf) -> STRING::Hot {
  const Whole row = GET::listed(leaf);
  if (row >= offers.size() || !offers[row].linked) return FORGOTTEN;
  if (GET::running()) return TEXT::BARRED::BUSY;
  const Offer offer = offers[row];
  desist();
  KNOWN::drop(leaf);
  QUEUE::cancel(leaf);
  Vector<String> links = GET::links();
  std::erase_if(links, [&](const String &each) {
    return GET::root(each) == GET::root(offer.repository);
  });
  link(links);
  offers.erase(offers.begin() + static_cast<std::ptrdiff_t>(row));
  KNOWN::keep();
  return offer.installed ? STAYS : FORGOTTEN;
}
