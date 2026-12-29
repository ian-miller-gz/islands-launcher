// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cartridge/relations.hpp>

#include "../cartridge.hpp"

auto LAUNCHER::launch(const Entry &entry, Whole leader) -> Whole {
  RUNS::watch();
  LOGS::poll();
  const auto since = Run::Moment::clock::now();
  const Whole process = RELATIONS::launch(ISLAND_NAME, entry.directory);
  if (process == 0) return 0;
  const String log = RUNS::GET::next(entry.directory);
  runs.push_back(
    {.process = process,
     .name = entry.name,
     .directory = entry.directory,
     .leader = leader,
     .since = since});
  RUNS::claim(runs.back(), log);
  return process;
}
