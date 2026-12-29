// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "line.internal.hpp"

namespace LAUNCHER::LINE::INSTALLER {
namespace {
constexpr Float PERIOD = 0.25f;
constexpr Float LOADED = FETCHED - FOUND;

struct Part {
  STRING::Hot step;
  Float from;
};

constexpr Part PARTS[] = {
  {STORE::FETCHING, FOUND}, {STORE::CHECKING, FETCHED}, {EXCHANGING, SWAP}};

auto done() -> Float {
  if (job.amount.expected == 0) return 0;
  return std::min(
    static_cast<Float>(job.amount.received) /
      static_cast<Float>(job.amount.expected),
    1.0f);
}
}  // namespace
}  // namespace LAUNCHER::LINE::INSTALLER

void LAUNCHER::LINE::INSTALLER::look() {
  const Float now = CLOCK::GET::elapsed();
  if (now - job.looked < PERIOD) return;
  job.looked = now;
  job.report = report();
  weigh();
}

void LAUNCHER::LINE::INSTALLER::count() {
  if (!GET::renewing()) return;
  const String step = STORE::GET::step();
  for (const Part &part : PARTS)
    if (step == part.step)
      job.share = std::max(
        job.share, part.from + (step == STORE::FETCHING ? LOADED * done() : 0));
}

auto LAUNCHER::LINE::GET::share() -> Float {
  const Flag over = LINE::resumed && QUEUE::GET::item(ITEM) == nullptr;
  return over ? 1 : INSTALLER::job.share;
}

auto LAUNCHER::LINE::GET::amount() -> STORE::ASSET::Amount {
  const Flag loads = renewing() && STORE::GET::step() == STORE::FETCHING;
  return loads ? INSTALLER::job.amount : STORE::ASSET::Amount{};
}
