// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <logger.hpp>
#include <set>

#include "../cartridge.hpp"

namespace LAUNCHER::STORE {
namespace {
constexpr STRING::Hot CATEGORY = "~/launcher/store";
constexpr Char COMMENT = '#';

std::set<String> logged;

auto stocked() -> Vector<Offer> {
  Vector<Offer> rows;
  IO::STREAMS::Input in(GET::list());
  String line, key, value;
  while (std::getline(in, line)) {
    const String text = LAUNCHER::GET::bare(line);
    if (text.empty() || text[0] == COMMENT) continue;
    if (!STRING::pair(text, key, value)) continue;
    if (key == REPOSITORY)
      rows.push_back({.repository = value, .leaf = GET::leaf(value)});
    if (rows.empty()) continue;
    if (key == DESCRIBED) rows.back().description = value;
    if (key == TITLED) rows.back().label = value;
  }
  return rows;
}

auto seated(const Offer &offer) -> Flag {
  if (GET::seatable(offer.leaf)) return true;
  LOGGER::get(CATEGORY).warn(
    "%s: not listed, its name cannot be a folder", offer.repository.c_str());
  return false;
}

void enlist(const Offer &offer) {
  if (GET::taken(offer.repository) || !seated(offer)) return;
  offers.push_back(offer);
  offers.back().state = {UNREACHED};
}
}  // namespace
}  // namespace LAUNCHER::STORE

auto LAUNCHER::STORE::GET::list() -> String { return String(LIST); }

auto LAUNCHER::STORE::GET::taken(const String &repository) -> Flag {
  const auto same = [&](const Offer &offer) {
    return root(offer.repository) == root(repository);
  };
  if (std::ranges::any_of(offers, same)) return true;
  const Whole row = listed(leaf(repository));
  if (row >= offers.size()) return false;
  if (logged.insert(repository).second)
    LOGGER::get(CATEGORY).warn(
      "%s: not listed, %s has its folder", repository.c_str(),
      offers[row].repository.c_str());
  return true;
}

void LAUNCHER::STORE::load() {
  offers.clear();
  for (const Offer &offer : stocked()) enlist(offer);
  for (const String &link : GET::links())
    enlist({.repository = link, .leaf = GET::leaf(link), .linked = true});
}
