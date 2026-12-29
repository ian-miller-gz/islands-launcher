// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "queue.internal.hpp"

using LAUNCHER::STORE::Offer;

namespace LAUNCHER::QUEUE {
namespace {
constexpr STRING::Hot LEFT = "left.";

auto offered(const Item &item) -> Offer & {
  return STORE::offers[STORE::GET::listed(item.leaf)];
}

auto runs(const Item &item) -> Flag {
  return RUNS::GET::standing(STORE::GET::placed(offered(item)));
}

auto fault(const Item &item) -> String {
  return item.leaf == LINE::ITEM ? LINE::offer.fault : offered(item).fault;
}

auto first(State state, Flag (*ready)(const Item &)) -> Item * {
  for (Item &item : items)
    if (item.state == state && ready(item)) return &item;
  return nullptr;
}

void begin(Item &item, Flag placing) {
  item.state = State::WORKING;
  item.tries += 1;
  placed = placing;
  keep();
  KEPT::flush();
  if (item.leaf == LINE::ITEM) return LINE::renew();
  STORE::begin(
    STORE::GET::listed(item.leaf),
    placing ? STORE::GET::places() : STORE::GET::steps());
}

void park(Item &item) {
  item.version = STORE::GET::version(offered(item));
  item.state = State::PARKED;
  item.tries = 0;
}

void over(Item &item) {
  const Flag islands = item.leaf == LINE::ITEM;
  const String reason = fault(item);
  if (islands) LINE::settle();
  if (!reason.empty()) {
    item.state = State::FAILED;
    item.reason = reason;
  } else if (placed || islands) {
    KEPT::drop(LEFT + item.leaf);
    erase(item.leaf);
  } else {
    park(item);
  }
  placed = false;
  keep();
}
}  // namespace
}  // namespace LAUNCHER::QUEUE

void LAUNCHER::QUEUE::turn() {
  if (!owned || STORE::GET::running()) return;
  Item *next =
    first(State::PARKED, [](const Item &item) { return !runs(item); });
  if (next != nullptr) return begin(*next, true);
  if (STORE::WORK::GET::leaving()) return;
  next =
    first(State::WAITING, [](const Item &item) { return !hindered(item); });
  if (next != nullptr) begin(*next, false);
}

void LAUNCHER::QUEUE::poll() {
  if (!owned) own();
  if (!owned) return;
  Item *working = first(State::WORKING, [](const Item &) { return true; });
  if (working != nullptr && !STORE::GET::running()) over(*working);
  tidy();
  turn();
}

void LAUNCHER::QUEUE::close() {
  for (Item &item : items) {
    if (item.state != State::WORKING) continue;
    if (item.leaf == LINE::ITEM && LINE::GET::begun()) continue;
    item.state = State::WAITING;
    item.tries -= 1;
  }
  keep();
}
