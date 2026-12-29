// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <cartridge/instances.hpp>
#include <common/constants.hpp>

#include "../cartridge.hpp"
#include "runs.internal.hpp"

namespace LAUNCHER::RUNS {
namespace {
constexpr Float GLANCE = 0.1f, PERIOD = 1.0f;

Float glanced = -GLANCE, looked = -PERIOD;

auto due(Float &last, Float period) -> Flag {
  const Float now = CLOCK::GET::elapsed();
  if (now - last < period) return false;
  last = now;
  return true;
}

void follow(Run &run) {
  if (GET::over(run)) return;
  if (INSTANCES::standing(run.process)) {
    run.stage = Stage::RUNNING;
    return;
  }
  const Flag starting = run.stage == Stage::STARTING;
  if (starting && INSTANCES::alive(run.process)) return;
  const Flag fell = starting || INSTANCES::fell(run.process);
  run.stage = fell && !run.cut ? Stage::FELL : Stage::CLOSED;
}

void find() {
  for (const INSTANCES::Instance &found : INSTANCES::list()) {
    if (!GET::own(found) || GET::launcher(found)) continue;
    Run *run = known(found.process);
    if (run == nullptr) {
      runs.push_back({.process = found.process, .directory = found.bundle});
      run = &runs.back();
    }
    run->name = found.name;
    claim(*run, found.log);
    run->stage = Stage::RUNNING;
  }
  survey();
}

void trail() {
  for (Run &run : runs) {
    if (run.leader == 0 || GET::over(run)) continue;
    const Run *leader = known(run.leader);
    if (leader != nullptr && !GET::over(*leader)) continue;
    if (stop(run.process)) run.leader = 0;
  }
}

void cut() {
  for (Run &run : runs)
    if (run.cut) follow(run);
}
}  // namespace
}  // namespace LAUNCHER::RUNS

void LAUNCHER::RUNS::poll() {
  if (!due(glanced, GLANCE)) return cut();
  watch();
  if (due(looked, PERIOD)) find();
  trail();
}

void LAUNCHER::RUNS::watch() {
  for (Run &run : runs) follow(run);
}

auto LAUNCHER::RUNS::known(Whole process) -> Run * {
  const auto at = std::ranges::find(runs, process, &Run::process);
  return at == runs.end() ? nullptr : &*at;
}

auto LAUNCHER::RUNS::GET::run(Whole process) -> const Run * {
  return known(process);
}

auto LAUNCHER::RUNS::GET::over(const Run &run) -> Flag {
  return run.stage == Stage::CLOSED || run.stage == Stage::FELL;
}

auto LAUNCHER::RUNS::GET::standing() -> Whole {
  return static_cast<Whole>(
    std::ranges::count_if(runs, [](const Run &run) { return !over(run); }));
}

auto LAUNCHER::RUNS::GET::called() -> String {
  for (const Run &run : runs)
    if (!over(run)) return run.name;
  return {};
}
