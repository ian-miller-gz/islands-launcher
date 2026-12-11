// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::SHADE {
namespace {
constexpr Float PERIOD = 2.0f;
Float asked = 0;

void follow() {
  if (const String said = SYSTEMS::answer(); !said.empty()) wear(said);
  const Float now = CLOCK::GET::elapsed();
  if (now - asked < PERIOD) return;
  asked = now;
  SYSTEMS::ask();
}
}  // namespace
}  // namespace LAUNCHER::SHADE

void LAUNCHER::SHADE::refresh() {
  const String now = GUI::GET::theme() == GUI::DARK ? DARK : LIGHT;
  if (now != worn) {
    choice = worn = now;
    write();
  }
  if (choice == SYSTEM) follow();
  if (showing != IDS::LINES) return;
  for (STRING::Hot each : CHOICES)
    GUI::set(
      document, IDS::SHADE::door(each).c_str(),
      GUI::Style{choice == each ? STYLES::CALL : STYLES::PLACE});
}
