// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include "../cartridge.hpp"
#include "queue.internal.hpp"

namespace LAUNCHER::QUEUE {
namespace {
auto works(const Item &item) -> Flag { return item.state == State::WORKING; }

auto counted(const Item &item) -> Flag {
  return item.state == State::WAITING && !hindered(item);
}

void clear(const String &leaf) {
  const Whole row = STORE::GET::listed(leaf);
  if (row >= STORE::offers.size()) return;
  std::error_code slip;
  std::filesystem::remove_all(STORE::GET::staging(STORE::offers[row]), slip);
}
}  // namespace
}  // namespace LAUNCHER::QUEUE

auto LAUNCHER::QUEUE::find(const String &leaf) -> Item * {
  const auto found = std::ranges::find(items, leaf, &Item::leaf);
  return found == items.end() ? nullptr : &*found;
}

void LAUNCHER::QUEUE::erase(const String &leaf) {
  std::erase_if(items, [&](const Item &item) { return item.leaf == leaf; });
}

void LAUNCHER::QUEUE::cancel(const String &leaf) {
  const Item *item = find(leaf);
  if (item == nullptr || !owned || GET::placing(leaf)) return;
  const State state = item->state;
  const Flag bound = state == State::WORKING && leaf == LINE::ITEM;
  if (bound && !LINE::stop()) return;
  erase(leaf);
  if (state == State::WORKING) STORE::leave();
  if (state == State::PARKED) clear(leaf);
  keep();
}

auto LAUNCHER::QUEUE::GET::item(const String &leaf) -> const Item * {
  return find(leaf);
}

auto LAUNCHER::QUEUE::GET::place(const String &leaf) -> Whole {
  Whole place = std::ranges::count_if(items, works);
  for (const Item &item : items) {
    if (counted(item)) place += 1;
    if (item.leaf == leaf) break;
  }
  return place;
}

auto LAUNCHER::QUEUE::GET::underway(const String &leaf) -> Flag {
  const Item *item = find(leaf);
  return item != nullptr && item->state != State::FAILED;
}

auto LAUNCHER::QUEUE::GET::stoppable(const String &leaf) -> Flag {
  if (leaf == LINE::ITEM && !LINE::GET::stoppable()) return false;
  return owned && underway(leaf) && !placing(leaf);
}

auto LAUNCHER::QUEUE::GET::placing(const String &leaf) -> Flag {
  const Item *item = find(leaf);
  return placed && item != nullptr && item->state == State::WORKING;
}
