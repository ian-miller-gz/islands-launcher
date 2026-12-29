// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

namespace LAUNCHER::SETTINGS {
namespace {
constexpr TEXT::Label LABELS[] = {
  {IDS::THEME, "settings.theme"},    {IDS::GROUND, "settings.ground"},
  {IDS::SOLID, "settings.solid"},    {IDS::RELEASE, "settings.release"},
  {IDS::CHECK, "settings.check"},    {IDS::PREVIOUS, "settings.previous"},
  {IDS::ISLANDS, "settings.islands"}};

struct Called {
  STRING::Hot value, key;
};

constexpr Called CALLED[] = {
  {SHADE::SYSTEM, "settings.system"}, {SHADE::LIGHT, "settings.light"},
  {SHADE::DARK, "settings.dark"},     {MOVING, "settings.moving"},
  {STILL, "settings.still"},          {KEPT::ON, "settings.on"},
  {KEPT::OFF, "settings.off"}};

constexpr Float FIRST = -232, STEP = 104;

auto called(const String &value) -> String {
  const auto found = std::ranges::find(CALLED, value, &Called::value);
  return found == std::end(CALLED) ? LINE::GET::called(value)
                                   : TEXT::get(found->key);
}

auto dressed(Flag holds, Flag barred) -> GUI::Style {
  if (barred) return {STYLES::STILL};
  return {holds ? STYLES::SELECTED : STYLES::PLACE};
}

void choices(const Row &row) {
  const String held = GET::held(row), mark = String(row.id) + IDS::MARK;
  const Flag barred = row.barred && row.barred();
  Flag marked = false;
  for (Whole at = 0; at < row.values.size(); at += 1) {
    const String id = cell(row.id, at);
    const Flag holds = held == row.values[at];
    GUI::set(document, id.c_str(), GUI::Text{called(row.values[at])});
    GUI::set(document, id.c_str(), dressed(holds, barred));
    if (holds)
      slide(document, mark.c_str(), FIRST + STEP * static_cast<Float>(at));
    marked = marked || holds;
  }
  show(document, mark, marked);
}

void note(const Row &row) {
  if (row.told == nullptr) return;
  const String id = String(row.id) + IDS::NOTE;
  GUI::set(
    document, id.c_str(),
    GUI::Text{
      LAUNCHER::GET::fitted(document, id, row.told(), GET::reach(row))});
}
}  // namespace
}  // namespace LAUNCHER::SETTINGS

void LAUNCHER::SETTINGS::write() {
  TEXT::lay(document, LABELS);
  for (const Row &row : GET::rows()) {
    if (!row.values.empty()) choices(row);
    note(row);
  }
}
