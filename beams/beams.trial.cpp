// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../cartridge.hpp"
#include "beams.internal.hpp"

namespace LAUNCHER::BEAMS {
namespace {
constexpr STRING::Hot SIZED = "queue.fetching";
constexpr Float SIZE = 80;

Flag on = false;
Float held = 0, length = 0;

struct Step {
  Float from;
  STRING::Hot key;
};

constexpr Step STEPS[] = {
  {1, LINE::FINISHED},
  {LINE::SWAP, LINE::EXCHANGING},
  {LINE::FETCHED, STORE::CHECKING},
  {LINE::FOUND, SIZED},
  {0, STORE::ASKING}};

auto shared(Float seconds) -> Float {
  return length > 0 ? std::min(seconds / length, 1.0f) : held;
}

auto stepped(Float share) -> String {
  const Step &step = *std::ranges::find_if(
    STEPS, [&](const Step &each) { return share >= each.from; });
  if (step.key != SIZED) return TEXT::get(step.key);
  const Float part = (share - LINE::FOUND) / (LINE::FETCHED - LINE::FOUND);
  return TEXT::fill(
    SIZED, std::format("{:.1f}", part * SIZE), std::format("{:.1f}", SIZE));
}
}  // namespace
}  // namespace LAUNCHER::BEAMS

constexpr LAUNCHER::BEAMS::Source LAUNCHER::BEAMS::TRIAL = {
  .stands = [] { return on; },
  .ready =
    [](Float seconds) {
      const Flag over = length > 0 && seconds > length + SLIDE + LINGER;
      on = on && !over;
      return on;
    },
  .share = shared,
  .step = stepped,
  .late = [](Float share) { return share >= LINE::SWAP; },
  .cancel = end,
  .hide = end};

void LAUNCHER::BEAMS::hold(Float share) {
  on = true;
  held = std::clamp(share, 0.0f, 1.0f);
  length = 0;
}

void LAUNCHER::BEAMS::play(Float seconds) {
  on = true;
  length = seconds;
}

void LAUNCHER::BEAMS::end() { on = false; }
