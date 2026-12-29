// SPDX-License-Identifier: AGPL-3.0-or-later
#include <common/constants.hpp>
#include <common/platform/paths.hpp>

#include "../cartridge.hpp"
#include "line.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::LINE::INSTALLER {
namespace {
constexpr STRING::Hot BEGAN = "began ", READY = "ready ", ENDED = "ended ";
constexpr STRING::Hot HOLDER = "pid";
const String QUOTE = "\"";

auto after(const String &line, STRING::Hot head) -> String {
  return STRING::trim(line.substr(String(head).size()));
}

void take(Report &report, const String &line) {
  if (line.starts_with(BEGAN)) {
    report.group = STRING::number<Whole>(after(line, BEGAN));
  } else if (line.starts_with(READY)) {
    report.ready = after(line, READY);
  } else if (line.starts_with(ENDED)) {
    report.code = STRING::number<Whole>(after(line, ENDED));
    report.ended = true;
  } else if (!line.empty()) {
    report.last = line;
  }
}

auto assigned(const String &name, const String &value) -> String {
  return ASSIGN + name + VALUE + value + ASSIGNED;
}

auto surroundings() -> String {
  std::error_code slip;
  String text = assigned(FORMER, fs::temp_directory_path(slip).string());
  for (const STRING::Hot name : TEMPORARY)
    text += assigned(name, folder().string());
  return text;
}

auto errand() -> String {
  if (STORE::GET::walking(GET::returns())) return ROLLBACK;
  return UPDATE + (CHANNEL + followed);
}

auto ordered() -> String {
  const fs::path installer = fs::path(COMMON::HOME) / SEATED;
  return RUNNER + (QUOTE + installer.string() + QUOTE) + " " + errand() + WAIT +
         std::to_string(COMMON::PLATFORM::identity()) + RESTART;
}
}  // namespace
}  // namespace LAUNCHER::LINE::INSTALLER

auto LAUNCHER::LINE::INSTALLER::report() -> Report {
  Report report;
  IO::STREAMS::Input in(file().string());
  String line;
  while (std::getline(in, line)) take(report, STRING::trim(line));
  return report;
}

void LAUNCHER::LINE::INSTALLER::start() {
  std::error_code slip;
  fs::create_directories(file().parent_path(), slip);
  fs::remove(file(), slip);
  fs::remove_all(folder(), slip);
  fs::create_directories(folder(), slip);
  SHELL::OS::run(DETACHED + surroundings() + ordered() + REPORTED);
}

auto LAUNCHER::LINE::INSTALLER::holder() -> Whole {
  IO::STREAMS::Input in((beside(LOCK) / HOLDER).string());
  String line;
  std::getline(in, line);
  return STRING::number<Whole>(STRING::trim(line));
}
