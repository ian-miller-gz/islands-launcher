// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>
#include <logger.hpp>

#include <common/constants.hpp>
#include <common/platform/paths.hpp>

#include "../cartridge.hpp"
#include "runs.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::RUNS {
namespace {
constexpr STRING::Hot CATEGORY = "~/launcher/runs";

Vector<Whole> elders;
}  // namespace
}  // namespace LAUNCHER::RUNS

auto LAUNCHER::RUNS::same(const fs::path &one, const fs::path &two) -> Flag {
  std::error_code slip;
  return fs::weakly_canonical(one, slip) == fs::weakly_canonical(two, slip);
}

auto LAUNCHER::RUNS::GET::own(const INSTANCES::Instance &found) -> Flag {
  return same(found.home, COMMON::HOME);
}

auto LAUNCHER::RUNS::GET::launcher(const INSTANCES::Instance &found) -> Flag {
  const fs::path home = COMMON::HOME;
  return same(home / found.bundle, home / LINE::SEAT);
}

void LAUNCHER::RUNS::succeed() {
  KEPT::flush();
  const Whole self = COMMON::PLATFORM::identity();
  for (const INSTANCES::Instance &found : INSTANCES::list()) {
    if (found.process == self) return;
    if (!GET::own(found) || !GET::launcher(found)) continue;
    LOGGER::get(CATEGORY).info("An earlier launcher is asked to close.");
    INSTANCES::ask(found.process);
    elders.push_back(found.process);
  }
}

auto LAUNCHER::RUNS::GET::alone() -> Flag {
  std::erase_if(
    elders, [](Whole process) { return !INSTANCES::standing(process); });
  return elders.empty();
}
