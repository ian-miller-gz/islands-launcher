// SPDX-License-Identifier: AGPL-3.0-or-later
#include <logger.hpp>

#include "../cartridge.hpp"

namespace LAUNCHER::STORE {
namespace {
constexpr STRING::Hot CATEGORY = "~/launcher/store";
constexpr STRING::Hot BARS[] = {UNREACHED, REFUSED, ELSEWHERE};

auto sought() -> Whole {
  for (Whole row = 0; row < offers.size(); row += 1)
    if (GET::root(offers[row].repository) == GET::root(wanted)) return row;
  return ISLANDS::SELECT::NONE;
}

auto barred(const Offer &offer) -> Flag {
  for (const STRING::Hot bar : BARS) {
    if (offer.state.key != bar) continue;
    LOGGER::get(CATEGORY).error(
      "%s: %s, not installed", offer.leaf.c_str(), bar);
    return true;
  }
  return false;
}
}  // namespace
}  // namespace LAUNCHER::STORE

void LAUNCHER::STORE::argued() {
  const Vector<String> &given = CARTRIDGE::GET::arguments();
  if (given.size() != 2) return;
  if (given[0] == LINK) keep(given[1]);
  if (given[0] != WANT) return;
  keep(given[1]);
  wanted = STRING::trim(given[1]);
  PAGES::open(PAGES::STORE);
  claim();
}

void LAUNCHER::STORE::claim() {
  if (wanted.empty()) return;
  const Whole row = sought();
  if (row >= offers.size()) return wanted.clear();
  Offer &offer = offers[row];
  if (offer.state.key == REACHING) return;
  if (barred(offer)) return wanted.clear();
  if (offer.name.empty()) return;
  wanted.clear();
  installed(offer);
  if (!offer.installed) QUEUE::add(offer.leaf);
}
