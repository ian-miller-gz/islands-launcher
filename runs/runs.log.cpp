// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>
#include <logger.hpp>

#include "../cartridge.hpp"
#include "runs.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::RUNS {
namespace {
constexpr STRING::Hot PREVIOUS = ".previous";
constexpr STRING::Hot NUMBERED = ".";
constexpr Whole SECOND = 2;

auto earlier(const String &path) -> String {
  return LOGGER::file(fs::path(path).stem().string() + PREVIOUS);
}

auto taken(const String &path) -> Flag {
  return std::ranges::any_of(
    runs, [&](const Run &run) { return !GET::over(run) && run.log == path; });
}

void yield(Run &other, const String &path) {
  if (other.log == earlier(path))
    other.log.clear();
  else if (other.log == path)
    other.log = GET::over(other) ? earlier(path) : String();
}
}  // namespace
}  // namespace LAUNCHER::RUNS

void LAUNCHER::RUNS::claim(Run &run, const String &path) {
  if (run.log == path) return;
  for (Run &other : runs)
    if (&other != &run) yield(other, path);
  run.log = path;
}

auto LAUNCHER::RUNS::GET::next(const String &directory) -> String {
  const String own = fs::path(directory).filename().string();
  String path = LOGGER::file(own);
  for (Whole at = SECOND; taken(path); at += 1)
    path = LOGGER::file(own + NUMBERED + std::to_string(at));
  return path;
}

auto LAUNCHER::RUNS::GET::log(const Run &run) -> String { return run.log; }

auto LAUNCHER::RUNS::GET::wrote(const Run &run) -> Flag {
  std::error_code slip;
  const auto changed = fs::last_write_time(run.log, slip);
  return !slip && changed >= run.since;
}

void LAUNCHER::RUNS::drop(Whole process) {
  std::erase_if(runs, [&](const Run &run) {
    return run.process == process && GET::over(run);
  });
}
