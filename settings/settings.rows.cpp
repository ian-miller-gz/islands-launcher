// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "../cartridge.hpp"

namespace LAUNCHER::SETTINGS {
namespace {
constexpr STRING::Hot FOLLOWS = "settings.follows";
constexpr STRING::Hot BOTH = "settings.islands.note";
constexpr STRING::Hot MADE = "settings.islands.edition";

constexpr STRING::Hot WORN = "settings.theme.note";
constexpr STRING::Hot OPENED = "settings.check.note";
constexpr STRING::Hot RETURN = "settings.previous.note";

auto followed(STRING::Hot key) -> String {
  return KEPT::GET::absent(key) ? TEXT::get(FOLLOWS) : String();
}

auto versions() -> String {
  if (EDITION::GET::limited())
    return TEXT::fill(MADE, EDITION::name, ENGINE::VERSION);
  static const String own = LINE::GET::own();
  return TEXT::fill(BOTH, ENGINE::VERSION, own);
}

auto theme() -> String { return SHADE::choice; }
auto ground() -> String { return GET::still() ? STILL : MOVING; }
auto solid() -> String { return GET::solid() ? KEPT::ON : KEPT::OFF; }
auto release() -> String { return LINE::followed; }
auto barred() -> Flag { return !LINE::GET::barred().empty(); }

const Vector<Row> ALL = {
  {.id = IDS::THEME,
   .key = SHADE::CHOICE,
   .values = {SHADE::SYSTEM, SHADE::LIGHT, SHADE::DARK},
   .edition = true,
   .held = theme,
   .take = SHADE::choose,
   .told = [] { return TEXT::get(WORN); }},
  {.id = IDS::GROUND,
   .key = GROUND,
   .values = {MOVING, STILL},
   .edition = true,
   .held = ground,
   .told = [] { return followed(GROUND); }},
  {.id = IDS::SOLID,
   .key = SOLID,
   .values = {KEPT::ON, KEPT::OFF},
   .edition = true,
   .held = solid,
   .told = [] { return followed(SOLID); }},
  {.id = IDS::RELEASE,
   .key = LINE::KEY,
   .values = {LINE::STABLE, LINE::LATEST},
   .held = release,
   .take = LINE::pick,
   .told = LINE::GET::note,
   .barred = barred},
  {.id = IDS::CHECK,
   .key = CHECK,
   .values = {KEPT::ON, KEPT::OFF},
   .told = [] { return TEXT::get(OPENED); }},
  {.id = IDS::PREVIOUS,
   .key = PREVIOUS,
   .values = {KEPT::ON, KEPT::OFF},
   .take = keep,
   .told = [] { return TEXT::get(RETURN); }},
  {.id = IDS::ISLANDS, .key = "", .edition = true, .told = versions}};

auto had() -> Vector<Row> {
  Vector<Row> found;
  std::ranges::copy_if(ALL, std::back_inserter(found), [](const Row &row) {
    return row.edition || !EDITION::GET::limited();
  });
  return found;
}
}  // namespace
}  // namespace LAUNCHER::SETTINGS

auto LAUNCHER::SETTINGS::GET::rows() -> const Vector<Row> & {
  static const Vector<Row> table = had();
  return table;
}

auto LAUNCHER::SETTINGS::GET::held(const Row &row) -> String {
  return row.held ? row.held() : KEPT::GET::held(row.key);
}

auto LAUNCHER::SETTINGS::GET::still() -> Flag {
  if (KEPT::GET::absent(GROUND)) return DESKTOP::GET::answer().still;
  return KEPT::GET::value(GROUND) == STILL;
}

auto LAUNCHER::SETTINGS::GET::solid() -> Flag {
  if (KEPT::GET::absent(SOLID)) return DESKTOP::GET::answer().solid;
  return KEPT::GET::on(SOLID);
}
