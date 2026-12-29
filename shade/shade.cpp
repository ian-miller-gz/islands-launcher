// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::SHADE {
namespace {
auto named() -> String { return GUI::GET::theme() == GUI::DARK ? DARK : LIGHT; }

auto kept() -> String {
  if (!KEPT::GET::absent(CHOICE)) return KEPT::GET::value(CHOICE);
  return KEPT::GET::absent(THEME) ? String(SYSTEM) : KEPT::GET::value(THEME);
}

void follow() {
  const DESKTOP::Answer &answer = DESKTOP::GET::answer();
  if (answer.heard) wear(answer.dark ? DARK : LIGHT);
}
}  // namespace
}  // namespace LAUNCHER::SHADE

void LAUNCHER::SHADE::read(STRING::Hot assets) {
  choice = kept();
  worn = choice == SYSTEM ? KEPT::GET::held(THEME) : choice;
  GUI::theme(worn == DARK ? GUI::DARK : GUI::LIGHT);
  DESKTOP::seat(assets);
  DESKTOP::poll(choice == SYSTEM);
}

void LAUNCHER::SHADE::write() {
  KEPT::set(THEME, worn);
  KEPT::set(CHOICE, choice);
}

void LAUNCHER::SHADE::wear(const String &shade) {
  if (shade != LIGHT && shade != DARK) return;
  if (shade != named()) GUI::theme(shade == DARK ? GUI::DARK : GUI::LIGHT);
  if (shade == worn) return;
  worn = shade;
  write();
}

void LAUNCHER::SHADE::choose(const String &value) {
  choice = value;
  write();
  if (choice == SYSTEM) return follow();
  wear(choice);
}

void LAUNCHER::SHADE::poll() {
  if (const String now = named(); now != worn) {
    choice = worn = now;
    write();
  }
  if (choice == SYSTEM) follow();
}
