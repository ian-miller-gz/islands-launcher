// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "queue.internal.hpp"

namespace LAUNCHER::QUEUE {
namespace {
constexpr STRING::Hot ORDER = "queue", BASE = "queue.";
constexpr STRING::Hot NONE = "-";
constexpr Char SPACE = ' ';
enum Field : Whole { STATE, TRIED, VERSION, REASON, FIELDS };

struct Named {
  STRING::Hot name;
  State state;
};

constexpr Named STATES[] = {
  {"waiting", State::WAITING},
  {"working", State::WORKING},
  {"parked", State::PARKED},
  {"failed", State::FAILED}};

auto lasting(const Item &item) -> State {
  const Flag fresh = item.leaf == LINE::ITEM && !LINE::GET::begun();
  return fresh && item.state == State::WORKING ? State::WAITING : item.state;
}

auto spelled(const Item &item) -> String {
  String text;
  for (const Named &named : STATES)
    if (named.state == lasting(item)) text = named.name;
  text += SPACE + std::to_string(item.tries) + SPACE;
  text += item.version.empty() ? NONE : item.version;
  return item.reason.empty() ? text : text + SPACE + item.reason;
}

auto stated(const String &leaf) -> Flag {
  const String line = KEPT::GET::value(BASE + leaf);
  const String state = line.substr(0, line.find(SPACE));
  return std::ranges::any_of(
    STATES, [&](const Named &named) { return state == named.name; });
}

auto parsed(const String &leaf) -> Item {
  Item item = {.leaf = leaf};
  Vector<String> fields = STRING::split(KEPT::GET::value(BASE + leaf), SPACE);
  fields.resize(FIELDS);
  for (const Named &named : STATES)
    if (fields[STATE] == named.name) item.state = named.state;
  item.tries = STRING::number<Whole>(fields[TRIED]);
  if (fields[VERSION] != NONE) item.version = fields[VERSION];
  item.reason = fields[REASON];
  return item;
}
}  // namespace
}  // namespace LAUNCHER::QUEUE

auto LAUNCHER::QUEUE::kept() -> Vector<Item> {
  Vector<Item> found;
  for (const String &leaf : STRING::split(KEPT::GET::value(ORDER), SPACE))
    if (!leaf.empty() && stated(leaf)) found.push_back(parsed(leaf));
  return found;
}

void LAUNCHER::QUEUE::keep() {
  if (!owned) return;
  String order;
  for (const String &key : KEPT::GET::keys(BASE))
    if (find(key.substr(String(BASE).size())) == nullptr) KEPT::drop(key);
  for (const Item &item : items) {
    order += (order.empty() ? String() : String(1, SPACE)) + item.leaf;
    KEPT::set(BASE + item.leaf, spelled(item));
  }
  KEPT::set(ORDER, order);
}
