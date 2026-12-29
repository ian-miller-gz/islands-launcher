// SPDX-License-Identifier: AGPL-3.0-or-later
#include <logger.hpp>
#include <utility>

#include "../cartridge.hpp"
#include "queue.internal.hpp"

using LAUNCHER::STORE::Offer;

namespace LAUNCHER::QUEUE {
namespace {
Flag begun = false;

auto whole(const Item &item) -> Flag {
  const Whole row = STORE::GET::listed(item.leaf);
  if (row >= STORE::offers.size()) return false;
  Offer &offer = STORE::offers[row];
  if (!STORE::GET::whole(offer, item.version)) return false;
  if (offer.tip.empty() && STORE::GET::named(offer)) offer.tip = item.version;
  return true;
}

void resume(Item &item) {
  if (item.leaf == LINE::ITEM) return;
  if (item.state == State::WORKING && item.tries >= TRIES) {
    item.state = State::FAILED;
    item.reason = STORE::FAULT::TWICE;
  }
  if (item.state == State::WORKING) item.state = State::WAITING;
  if (item.state == State::PARKED && !whole(item)) item.state = State::WAITING;
}

auto idle(const Item &item) -> Flag {
  if (item.state != State::WAITING && item.state != State::FAILED) return false;
  if (item.leaf == LINE::ITEM) return !LINE::GET::update();
  const Offer &offer = STORE::offers[STORE::GET::listed(item.leaf)];
  return offer.installed && !STORE::GET::version(offer).empty() &&
         !STORE::GET::update(item.leaf);
}

auto dead(const Item &item) -> Flag {
  const Flag listed = STORE::GET::listed(item.leaf) < STORE::offers.size();
  if (listed || item.leaf == LINE::ITEM) return idle(item);
  LOGGER::get(CATEGORY).info(
    "%s: no longer in the store, not installed", item.leaf.c_str());
  return true;
}
}  // namespace
}  // namespace LAUNCHER::QUEUE

void LAUNCHER::QUEUE::read() {
  items = kept();
  begun = true;
  LINE::resume();
}

void LAUNCHER::QUEUE::own() {
  if (!begun || !RUNS::GET::alone()) return;
  KEPT::read();
  STORE::ASSET::sweep();
  items = kept();
  for (Item &item : items) resume(item);
  owned = true;
  LINE::rejoin();
  keep();
  tidy();
  for (const String &leaf : std::exchange(pressed, {})) add(leaf);
}

void LAUNCHER::QUEUE::tidy() {
  if (std::erase_if(items, dead) != 0) keep();
}
