// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

auto LAUNCHER::LIBRARY::start(const Entry &entry) -> Flag {
  if (!entry.bundle || !GET::barred(entry).empty()) return false;
  const Whole leader = launch(entry, 0);
  if (leader == 0) return false;
  for (const Control &control : SETUP::controls(entry.directory))
    if (control.on && control.ready && !control.runs.empty())
      launch(
        {.name = entry.name + "/" + control.id,
         .directory = entry.directory + "/" + control.runs,
         .built = true},
        leader);
  return true;
}

auto LAUNCHER::LIBRARY::GET::barred(const Entry &entry) -> String {
  constexpr STRING::Hot FULL = "library.full";
  if (LINE::GET::renewing()) return TEXT::BARRED::ISLANDS;
  if (!entry.built) return TEXT::BARRED::UNBUILT;
  if (QUEUE::GET::placing(LAUNCHER::GET::leaf(entry.directory)))
    return TEXT::BARRED::BUSY;
  return RUNS::GET::count(entry.directory) >= ROWS ? FULL : String();
}

auto LAUNCHER::LIBRARY::GET::runs(const String &directory) -> Vector<Whole> {
  Vector<Whole> found;
  for (Whole at = LAUNCHER::runs.size(); at > 0; at -= 1) {
    const Run &run = LAUNCHER::runs[at - 1];
    if (ENDINGS::GET::standing(run) == nullptr) continue;
    if (RUNS::GET::within(run, directory)) found.push_back(at - 1);
  }
  std::ranges::stable_partition(
    found, [](Whole at) { return LAUNCHER::runs[at].stage == Stage::FELL; });
  return found;
}
