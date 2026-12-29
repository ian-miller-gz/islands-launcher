// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include "../cartridge.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::RUNS {
namespace {
auto settled(const String &directory) -> const fs::path & {
  static Map<String, fs::path> known;
  const auto [at, fresh] = known.try_emplace(directory);
  std::error_code slip;
  if (fresh) at->second = fs::weakly_canonical(directory, slip);
  return at->second;
}
}  // namespace
}  // namespace LAUNCHER::RUNS

auto LAUNCHER::RUNS::GET::copy(const Run &run, const String &directory)
  -> Flag {
  return settled(run.directory) == settled(directory);
}

auto LAUNCHER::RUNS::GET::within(const Run &run, const String &directory)
  -> Flag {
  const fs::path &outer = settled(directory), &inner = settled(run.directory);
  return std::ranges::mismatch(outer, inner).in1 == outer.end();
}

auto LAUNCHER::RUNS::GET::count(const String &directory) -> Whole {
  return static_cast<Whole>(std::ranges::count_if(
    runs, [&](const Run &run) { return !over(run) && copy(run, directory); }));
}

auto LAUNCHER::RUNS::GET::standing(const String &directory) -> Flag {
  return count(directory) > 0;
}

void LAUNCHER::RUNS::clear(Whole process) {
  for (Run &run : runs)
    if (run.process == process && GET::over(run)) run.cleared = true;
}
