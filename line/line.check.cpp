// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>
#include <logger.hpp>

#include "../cartridge.hpp"
#include "line.internal.hpp"

namespace fs = std::filesystem;
namespace PROCESS = SHELL::OS::PROCESS;

namespace LAUNCHER::LINE {
namespace {
constexpr STRING::Hot CATEGORY = "~/launcher/line";
constexpr STRING::Hot CHECK = "check", ECHO = "echo ", CHECKED = "checked ";
constexpr Char SPACE = ' ';

struct Probe {
  SHELL::OS::Process shell;
  Vector<String> said;
  String line;
  Whole status = 1;
  Flag open = false;
};

Probe probe;

auto checking() -> String {
  return String(RUNNER) + SEATED + SPACE + CHECK + CHANNEL + followed + DEAF;
}

auto said(const String &wanted) -> String {
  for (const String &line : probe.said)
    if (line.starts_with(wanted + SPACE))
      return STRING::trim(line.substr(wanted.size()));
  return {};
}

void hear() {
  for (const String &line : PROCESS::harvest(probe.shell)) {
    probe.said.push_back(STRING::trim(line));
    if (!line.starts_with(CHECKED)) continue;
    const String answer = line.substr(String(CHECKED).size());
    probe.status = STRING::number<Whole>(STRING::trim(answer));
    PROCESS::stop(probe.shell);
  }
}

void reported() {
  const String version = said(followed);
  if (probe.status == 0) {
    wanted.clear();
    offer.fault.clear();
    return;
  }
  if (probe.status != AHEAD || version.empty())
    return LOGGER::get(CATEGORY).warn(
      "The check for a newer Islands failed with %d.", int(probe.status));
  recall(version);
}
}  // namespace
}  // namespace LAUNCHER::LINE

auto LAUNCHER::LINE::GET::installed() -> Flag {
  std::error_code slip;
  return fs::is_regular_file(RECORD, slip);
}

auto LAUNCHER::LINE::GET::checking() -> Flag { return probe.open; }

void LAUNCHER::LINE::recall(const String &version) {
  if (version.empty() || !GET::installed() || version == GET::held()) return;
  wanted = version;
  offer.fault.clear();
}

void LAUNCHER::LINE::check() {
  if (probe.open || !GET::installed() || !STORE::wanted.empty()) return;
  probe = {.line = followed, .open = true};
  PROCESS::spawn(probe.shell);
  PROCESS::feed(probe.shell, checking());
  PROCESS::feed(probe.shell, String(ECHO) + CHECKED + STATUS);
}

void LAUNCHER::LINE::desist() {
  PROCESS::stop(probe.shell);
  probe = {};
}

void LAUNCHER::LINE::poll() {
  INSTALLER::sweep();
  INSTALLER::count();
  if (!probe.open) return;
  hear();
  if (PROCESS::running(probe.shell)) return;
  if (STORE::GET::running() || !STORE::wanted.empty()) return;
  probe.open = false;
  if (probe.line != followed) return check();
  reported();
  KNOWN::keep();
}
