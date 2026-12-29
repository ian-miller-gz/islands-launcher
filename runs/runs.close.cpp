// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>

#include <common.hpp>

#include <cartridge/instances.hpp>

#include "../cartridge.hpp"
#include "runs.internal.hpp"

namespace LAUNCHER::RUNS {
namespace {
auto there(const Run &run) -> Flag {
  if (run.stage == Stage::STARTING) return INSTANCES::alive(run.process);
  return INSTANCES::standing(run.process);
}
}  // namespace
}  // namespace LAUNCHER::RUNS

auto LAUNCHER::stop(Whole process) -> Flag {
  if (!INSTANCES::ask(process)) return false;
  Run *run = RUNS::known(process);
  if (run != nullptr && run->asked == 0) run->asked = CLOCK::GET::elapsed();
  return true;
}

auto LAUNCHER::RUNS::end(Whole process) -> Flag {
  Run *run = known(process);
  if (run == nullptr || GET::over(*run) || !there(*run)) return false;
  run->cut = PROCESS::end(process);
  return run->cut;
}

auto LAUNCHER::RUNS::GET::closing(const Run &run) -> Flag {
  return run.asked > 0 && !over(run);
}

auto LAUNCHER::RUNS::GET::stuck(const Run &run) -> Flag {
  return closing(run) && CLOCK::GET::elapsed() - run.asked >= PATIENCE;
}

auto LAUNCHER::RUNS::GET::stalled(const Run &run) -> Flag {
  if (run.stage != Stage::STARTING) return false;
  const std::chrono::duration<Float> waited =
    Run::Moment::clock::now() - run.since;
  return waited.count() >= PATIENCE;
}
