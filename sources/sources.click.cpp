// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::SOURCES::CARD {
namespace {
namespace IDS = LAUNCHER::SETTINGS::IDS;
using LAUNCHER::SETTINGS::document;

constexpr Click CLICKS[] = {
  {IDS::SOURCE::SIDE, flip},
  {IDS::SOURCE::FIND, find},
  {IDS::SOURCE::ADD, add},
  {IDS::SOURCE::DROP, remove},
  {IDS::SOURCE::CLOSE, drop}};
}  // namespace
}  // namespace LAUNCHER::SOURCES::CARD

auto LAUNCHER::SOURCES::CARD::click(const String &id) -> Flag {
  return pressed(CLICKS, id);
}

void LAUNCHER::SOURCES::CARD::land(const String &id) {
  if (id != IDS::SOURCE::LIST) return;
  const Vector<String> names = GET::branches();
  const Whole at = GUI::GET::cursor(document, IDS::SOURCE::LIST);
  if (at >= names.size()) return;
  marked = marked == names[at] ? String() : names[at];
}

auto LAUNCHER::SOURCES::CARD::key(const INPUT::KEYS::Event &event) -> Flag {
  if (!GET::standing()) return false;
  if (LAUNCHER::GET::struck(event, INPUT::KEYS::ESCAPE)) drop();
  return true;
}
