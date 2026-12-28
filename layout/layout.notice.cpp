// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER {
namespace {
constexpr STRING::Hot NOTICED = "Islands Beta ";
constexpr STRING::Hot MADE = ", made with ";
}  // namespace
}  // namespace LAUNCHER

void LAUNCHER::notice() {
  const String made = String(NOTICED) + ENGINE::VERSION;
  GUI::set(
    document, IDS::NOTICELINE,
    GUI::Text{EDITION::GET::limited() ? EDITION::name + MADE + made : made});
}

void LAUNCHER::about() {
  notice();
  GUI::set(document, IDS::NOTICE, GUI::Visibility{!GET::noticing()});
}
