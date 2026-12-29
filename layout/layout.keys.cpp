// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

auto LAUNCHER::GET::struck(const INPUT::KEYS::Event &event, Whole letter)
  -> Flag {
  return event.action == INPUT::KEYS::TEXT && event.codepoint == letter;
}
