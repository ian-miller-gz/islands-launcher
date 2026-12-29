// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include "../cartridge.hpp"
#include "runs.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::RUNS {
namespace {
auto listed(const Run &run) {
  return std::ranges::find_if(entries, [&](const Entry &entry) {
    return entry.bundle && GET::copy(run, entry.directory);
  });
}

auto beside(const Run &fallen) -> Flag {
  const Entry part = GET::source(fallen);
  if (!part.bundle || !LIBRARY::GET::barred(part).empty()) return false;
  const Run *leader = known(fallen.leader);
  const Flag led = leader != nullptr && !GET::over(*leader);
  return launch(part, led ? fallen.leader : 0) != 0;
}
}  // namespace
}  // namespace LAUNCHER::RUNS

void LAUNCHER::RUNS::again(Whole process) {
  survey();
  const Run *found = known(process);
  if (!found || found->stage != Stage::FELL || found->cleared) return;
  const Run fallen = *found;
  const auto at = listed(fallen);
  if (at == entries.end() ? beside(fallen) : LIBRARY::start(*at))
    clear(process);
}

void LAUNCHER::RUNS::survey() {
  std::error_code slip;
  for (Run &run : runs)
    run.gone = run.stage == Stage::FELL &&
               !fs::exists(fs::path(run.directory) / MANIFEST, slip);
}

auto LAUNCHER::RUNS::GET::source(const Run &run) -> Entry {
  if (run.gone) return {};
  const auto at = listed(run);
  if (at != entries.end()) return *at;
  return {
    .name = run.name,
    .directory = run.directory,
    .bundle = true,
    .built = true};
}
