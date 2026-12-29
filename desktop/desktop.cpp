// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "desktop.internal.hpp"

namespace LAUNCHER::DESKTOP {
namespace {
struct Sign {
  STRING::Hot head, asked;
  Flag Answer::*field;
};

constexpr Sign SIGNS[] = {
  {"scheme ", "dark", &Answer::dark},
  {"motion ", "still", &Answer::still},
  {"panels ", "solid", &Answer::solid}};
constexpr Float NEVER = -1;

SHELL::OS::Process shell;
String folder;
Answer held = {.still = true};
Answer coming;
Float asked = NEVER;
Flag underway = false, stale = false;

auto taken(const String &line) -> Flag {
  const auto *const sign = std::ranges::find_if(
    SIGNS, [&](const Sign &one) { return line.starts_with(one.head); });
  if (sign == std::end(SIGNS)) return false;
  coming.*sign->field = line == String(sign->head) + sign->asked;
  if (sign != std::end(SIGNS) - 1) return true;
  held = std::exchange(coming, {});
  held.heard = true;
  underway = false;
  return true;
}

void hear() {
  Vector<String> said;
  if (SHELL::OS::PROCESS::running(shell))
    for (const String &line : SHELL::OS::PROCESS::harvest(shell))
      if (!taken(STRING::trim(line))) said.push_back(line);
  stale = SYSTEM::changed(said) || stale;
  underway = underway && SHELL::OS::PROCESS::running(shell);
}

void ask(Float now) {
  const Flag open = SHELL::OS::PROCESS::running(shell);
  if (!open) SHELL::OS::PROCESS::spawn(shell);
  asked = now;
  stale = false;
  underway = SHELL::OS::PROCESS::running(shell);
  if (underway)
    SHELL::OS::PROCESS::feed(
      shell, open ? SYSTEM::next(folder) : SYSTEM::first(folder));
}
}  // namespace
}  // namespace LAUNCHER::DESKTOP

void LAUNCHER::DESKTOP::seat(STRING::Hot assets) { folder = assets; }

void LAUNCHER::DESKTOP::poll(Flag followed) {
  if (!followed) return close();
  hear();
  const Float now = CLOCK::GET::elapsed();
  const Flag late = asked < 0 || now - asked >= PERIOD;
  if (late && asked >= 0 && !held.heard) held.still = false;
  const Flag due = SHELL::OS::PROCESS::running(shell) ? stale : late;
  if (due && !underway) ask(now);
}

void LAUNCHER::DESKTOP::close() {
  if (asked < 0) return;
  SHELL::OS::PROCESS::stop(shell);
  SYSTEM::close();
  asked = NEVER;
  underway = stale = false;
}

auto LAUNCHER::DESKTOP::GET::answer() -> const Answer & { return held; }
