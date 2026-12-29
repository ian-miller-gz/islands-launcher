// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "queue.internal.hpp"

namespace LAUNCHER::QUEUE {
namespace {
auto known(const String &leaf) -> Flag {
  return leaf == LINE::ITEM || STORE::GET::listed(leaf) < STORE::offers.size();
}

auto wanted(const String &leaf) -> Flag {
  if (leaf == LINE::ITEM) return LINE::GET::update();
  const Whole row = STORE::GET::listed(leaf);
  const STORE::Offer &offer = STORE::offers[row];
  if (offer.state.key == STORE::ELSEWHERE || STORE::GET::beyond(row))
    return false;
  return !offer.installed || STORE::GET::update(row);
}

auto version(const String &leaf) -> String {
  if (leaf == LINE::ITEM) return LINE::GET::wanted();
  return STORE::GET::version(STORE::offers[STORE::GET::listed(leaf)]);
}

void seat(const String &leaf) {
  erase(leaf);
  const auto at = leaf == LINE::ITEM
                    ? std::ranges::find(items, State::WAITING, &Item::state)
                    : items.end();
  items.insert(at, {.leaf = leaf, .version = version(leaf)});
  if (!owned) pressed.push_back(leaf);
}

auto needs(const String &leaf) -> Flag {
  if (leaf == LINE::ITEM || GET::underway(LINE::ITEM)) return false;
  const STORE::Offer &offer = STORE::offers[STORE::GET::listed(leaf)];
  return STORE::GET::above(offer.engine) && LINE::GET::update();
}
}  // namespace
}  // namespace LAUNCHER::QUEUE

auto LAUNCHER::QUEUE::hindered(const Item &item) -> Flag {
  if (item.leaf == LINE::ITEM) return RUNS::GET::standing() != 0;
  const Item *islands = find(LINE::ITEM);
  if (islands != nullptr && islands->state == State::WORKING) return false;
  return STORE::GET::above(STORE::offers[STORE::GET::listed(item.leaf)].engine);
}

void LAUNCHER::QUEUE::add(const String &leaf) {
  if (!known(leaf) || GET::underway(leaf)) return;
  if (find(leaf) == nullptr && !wanted(leaf)) return;
  if (needs(leaf)) seat(LINE::ITEM);
  seat(leaf);
  keep();
  turn();
}

void LAUNCHER::QUEUE::bring(const String &leaf, const String &version) {
  if (Item *item = find(leaf)) item->version = version;
  keep();
  KEPT::flush();
}

void LAUNCHER::QUEUE::finish(const String &leaf) {
  erase(leaf);
  keep();
}
