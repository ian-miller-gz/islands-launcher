// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::KEPT {
namespace {
constexpr STRING::Hot OWNER = "";
}  // namespace
}  // namespace LAUNCHER::KEPT

auto LAUNCHER::KEPT::GET::settings() -> const Vector<Setting>& {
  static const Vector<Setting> table = {
    {SHADE::THEME, {SHADE::LIGHT, SHADE::DARK}, SHADE::LIGHT},
    {SHADE::CHOICE, {SHADE::SYSTEM, SHADE::LIGHT, SHADE::DARK}, OWNER},
    {PAGES::KEY,
     {PAGES::LIBRARY, PAGES::STORE, PAGES::LOGS, PAGES::SETTINGS},
     PAGES::LIBRARY},
    {SETTINGS::GROUND, {SETTINGS::MOVING, SETTINGS::STILL}, OWNER},
    {SETTINGS::SOLID, {ON, OFF}, OWNER},
    {LINE::KEY, {}, OWNER},
    {SETTINGS::CHECK, {ON, OFF}, ON},
    {SETTINGS::PREVIOUS, {ON, OFF}, ON},
    {"beams", {ON, OFF}, OFF},
    {"queue", {}, OWNER},
    {"known.checked", {}, OWNER},
    {"known.islands", {}, OWNER}};
  return table;
}
