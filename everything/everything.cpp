// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

namespace LAUNCHER::EVERYTHING {
namespace {
constexpr STRING::Hot LEFT = "left.";
constexpr STRING::Hot ALL = "everything.all", RESTART = "everything.restart";
constexpr STRING::Hot COUNT = "everything.count";

auto lower(const STORE::Offer &offer) -> Flag {
  return !STORE::GET::named(offer) &&
         STORE::GET::newer(offer.held, offer.release);
}

auto due(Whole row) -> Flag {
  const STORE::Offer &offer = STORE::offers[row];
  if (!STORE::GET::update(row) || QUEUE::GET::underway(offer.leaf))
    return false;
  if (STORE::GET::beyond(row) || lower(offer)) return false;
  return KEPT::GET::value(LEFT + offer.leaf) != STORE::GET::version(offer);
}

auto programs() -> Vector<Whole> {
  Vector<Whole> rows;
  for (Whole row = 0; row < STORE::offers.size(); row += 1)
    if (due(row)) rows.push_back(row);
  return rows;
}

auto islands() -> Flag {
  if (!LINE::GET::update() || QUEUE::GET::underway(LINE::ITEM)) return false;
  return LINE::GET::wanted() != LINE::skipped ||
         std::ranges::any_of(programs(), [](Whole row) {
           return STORE::GET::above(STORE::offers[row].engine);
         });
}

auto underway() -> Flag {
  return std::ranges::any_of(QUEUE::items, [](const QUEUE::Item &item) {
    if (item.state == QUEUE::State::FAILED) return false;
    return item.leaf == LINE::ITEM || STORE::GET::update(item.leaf);
  });
}
}  // namespace
}  // namespace LAUNCHER::EVERYTHING

void LAUNCHER::EVERYTHING::press() {
  Vector<String> leaves;
  if (islands()) leaves.push_back(LINE::ITEM);
  for (const Whole row : programs()) leaves.push_back(STORE::offers[row].leaf);
  for (const String &leaf : leaves) QUEUE::add(leaf);
}

auto LAUNCHER::EVERYTHING::click(const String &id) -> Flag {
  if (id != STORE::IDS::ALL) return false;
  press();
  return true;
}

void LAUNCHER::EVERYTHING::poll() {
  const Whole count = GET::count();
  PAGES::name(PAGES::STORE, count ? TEXT::fill(COUNT, count) : String());
}

void LAUNCHER::EVERYTHING::refresh() {
  using STORE::document;
  const Flag live = GET::count() != 0;
  show(document, STORE::IDS::ALL, live || underway());
  GUI::set(
    document, STORE::IDS::ALL,
    GUI::Text{TEXT::get(GET::restarts() ? RESTART : ALL)});
  GUI::set(
    document, STORE::IDS::ALL, GUI::Style{live ? STYLES::CALL : STYLES::STILL});
}

auto LAUNCHER::EVERYTHING::GET::count() -> Whole {
  return programs().size() + (islands() ? 1 : 0);
}

auto LAUNCHER::EVERYTHING::GET::restarts() -> Flag {
  return islands() || QUEUE::GET::underway(LINE::ITEM);
}
