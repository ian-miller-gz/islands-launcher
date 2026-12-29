// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

namespace LAUNCHER::ENDINGS {
namespace {
struct Case {
  auto (*holds)(const Run &run) -> Flag;
  Standing standing;
};

template <Stage STAGE>
auto in(const Run &run) -> Flag {
  return run.stage == STAGE;
}

constexpr Case CASES[] = {
  {in<Stage::FELL>,
   {.text = TEXT::RUNS::FELL,
    .mark = STYLES::RING,
    .logged = true,
    .act = TEXT::RUNS::AGAIN,
    .run = RUNS::again,
    .clears = true}},
  {RUNS::GET::stuck,
   {.text = TEXT::RUNS::STUCK,
    .mark = STYLES::MARK,
    .logged = true,
    .act = TEXT::RUNS::END,
    .run = end}},
  {RUNS::GET::closing,
   {.text = TEXT::RUNS::CLOSING, .mark = STYLES::MARK, .logged = true}},
  {RUNS::GET::stalled,
   {.text = TEXT::RUNS::STARTING,
    .mark = STYLES::MARK,
    .logged = true,
    .act = TEXT::RUNS::END,
    .run = end}},
  {in<Stage::STARTING>, {.text = TEXT::RUNS::STARTING, .mark = STYLES::MARK}},
  {in<Stage::RUNNING>,
   {.text = TEXT::RUNS::RUNNING,
    .mark = STYLES::MARK,
    .logged = true,
    .act = TEXT::RUNS::STOP,
    .run = stop}}};

auto told(const Run &run) -> Flag { return !run.cleared && !run.cut; }
}  // namespace
}  // namespace LAUNCHER::ENDINGS

auto LAUNCHER::ENDINGS::GET::standing(const Run &run) -> const Standing * {
  const auto found = std::ranges::find_if(
    CASES, [&](const Case &each) { return told(run) && each.holds(run); });
  return found == std::end(CASES) ? nullptr : &found->standing;
}

auto LAUNCHER::ENDINGS::GET::standing(const String &directory)
  -> const Standing * {
  for (const Case &each : CASES)
    if (std::ranges::any_of(runs, [&](const Run &run) {
          return told(run) && each.holds(run) &&
                 RUNS::GET::copy(run, directory);
        }))
      return &each.standing;
  return nullptr;
}

auto LAUNCHER::ENDINGS::GET::offered(const Run &run) -> Flag {
  const Standing *found = standing(run);
  if (found == nullptr || found->act == nullptr) return false;
  return run.stage != Stage::FELL || RUNS::GET::source(run).bundle;
}

auto LAUNCHER::ENDINGS::GET::barred(const Run &run) -> Flag {
  return run.stage == Stage::FELL &&
         !LIBRARY::GET::barred(RUNS::GET::source(run)).empty();
}
