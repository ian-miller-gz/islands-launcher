// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../cartridge.hpp"
#include "queue.internal.hpp"

namespace LAUNCHER::QUEUE {
namespace {
constexpr STRING::Hot PLACED = "queue.waiting";
constexpr STRING::Hot SIZED = "queue.fetching", UNSIZED = "queue.fetched";
constexpr STRING::Hot HELD = "queue.parked", ELDER = "queue.elder";
constexpr STRING::Hot BEHIND = "everything.behind";
constexpr Float MILLION = 1'000'000;
constexpr Float UNKNOWN = -1;

auto megabytes(Whole bytes) -> String {
  return std::format("{:.1f}", static_cast<Float>(bytes) / MILLION);
}

auto amount(const Item &item) -> STORE::ASSET::Amount {
  if (item.leaf == LINE::ITEM) return LINE::GET::amount();
  if (STORE::GET::step() != STORE::FETCHING) return {};
  return STORE::ASSET::amount();
}

auto working(const Item &item) -> String {
  const auto [received, expected] = amount(item);
  if (received == 0 && item.leaf == LINE::ITEM) return LINE::GET::told();
  if (received == 0) return TEXT::shown(STORE::GET::step());
  if (expected == 0) return TEXT::fill(UNSIZED, megabytes(received));
  return TEXT::fill(SIZED, megabytes(received), megabytes(expected));
}

auto waiting(const Item &item) -> String {
  if (hindered(item))
    return item.leaf == LINE::ITEM ? LINE::GET::awaited() : TEXT::get(BEHIND);
  return TEXT::fill(PLACED, GET::place(item.leaf));
}

auto parked(const Item &item) -> String {
  return TEXT::fill(HELD, STORE::GET::called(STORE::GET::listed(item.leaf)));
}

auto failed(const Item &item) -> String { return TEXT::shown(item.reason); }

struct Telling {
  State state;
  auto (*text)(const Item &item) -> String;
};

constexpr Telling TELLINGS[] = {
  {State::WAITING, waiting},
  {State::WORKING, working},
  {State::PARKED, parked},
  {State::FAILED, failed}};
}  // namespace
}  // namespace LAUNCHER::QUEUE

auto LAUNCHER::QUEUE::GET::told(const String &leaf) -> String {
  const Item *item = find(leaf);
  if (item == nullptr) return {};
  if (!owned && item->state != State::FAILED) return TEXT::get(ELDER);
  for (const Telling &telling : TELLINGS)
    if (telling.state == item->state) return telling.text(*item);
  return {};
}

auto LAUNCHER::QUEUE::GET::share(const String &leaf) -> Float {
  const Item *item = find(leaf);
  if (item == nullptr || !owned || item->state != State::WORKING)
    return UNKNOWN;
  const auto [received, expected] = amount(*item);
  if (expected == 0) return UNKNOWN;
  return std::min(
    static_cast<Float>(received) / static_cast<Float>(expected), 1.0f);
}
