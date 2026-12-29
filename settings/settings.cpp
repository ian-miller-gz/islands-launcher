// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::SETTINGS {
namespace {
void press(const Row &row, const String &value) {
  if (row.barred && row.barred()) return;
  if (row.take) return row.take(value);
  KEPT::set(row.key, value);
}

auto chose(const String &id) -> Flag {
  for (const Row &row : GET::rows())
    for (Whole at = 0; at < row.values.size(); at += 1)
      if (id == cell(row.id, at)) return press(row, row.values[at]), true;
  return false;
}

auto followed() -> Flag {
  return SHADE::choice == SHADE::SYSTEM || KEPT::GET::absent(GROUND) ||
         KEPT::GET::absent(SOLID);
}
}  // namespace
}  // namespace LAUNCHER::SETTINGS

void LAUNCHER::SETTINGS::settle() { ADVANCED::settle(); }

void LAUNCHER::SETTINGS::refresh() {
  dress();
  LINE::RETURN::refresh();
  stand();
  write();
  ADVANCED::refresh();
  SOURCES::CARD::refresh();
}

void LAUNCHER::SETTINGS::leave() {
  ADVANCED::leave();
  SOURCES::CARD::leave();
}

auto LAUNCHER::SETTINGS::click(const String &id) -> Flag {
  return ADVANCED::click(id) || SOURCES::CARD::click(id) ||
         LINE::RETURN::click(id) || chose(id);
}

void LAUNCHER::SETTINGS::land(const String &id) {
  ADVANCED::land(id);
  SOURCES::CARD::land(id);
}

void LAUNCHER::SETTINGS::take(const String &id) { ADVANCED::take(id); }

void LAUNCHER::SETTINGS::commit(const String &id) {
  if (id == IDS::SOURCE::ORIGIN) SOURCES::CARD::find();
}

auto LAUNCHER::SETTINGS::key(const INPUT::KEYS::Event &event) -> Flag {
  return SOURCES::CARD::key(event) || ADVANCED::key(event);
}

void LAUNCHER::SETTINGS::poll() {
  DESKTOP::poll(followed());
  SHADE::poll();
  dress();
}
