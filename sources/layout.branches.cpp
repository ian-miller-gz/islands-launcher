// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

namespace LAUNCHER::SOURCES::CARD {
namespace {
namespace IDS = LAUNCHER::SETTINGS::IDS;
using LAUNCHER::SETTINGS::document;

constexpr STRING::Hot HELD = "source.held";
constexpr Float ROOM = 540;

void name(const Vector<String> &names) {
  const Whole first = GUI::GET::first(document, IDS::SOURCE::LIST);
  const Whole window = GUI::GET::window(document, IDS::SOURCE::LIST);
  for (Whole row = 0; row < window && first + row < names.size(); row += 1) {
    const String base = item(IDS::SOURCE::LIST, row);
    const String &name = names[first + row];
    const Flag held = SOURCES::GET::source(leaf, name) != nullptr;
    const String label = base + IDS::NAMED;
    GUI::set(
      document, label.c_str(),
      GUI::Text{LAUNCHER::GET::fitted(document, label, name, ROOM)});
    lean(document, base + IDS::NOTED, held ? TEXT::get(HELD) : String());
  }
}
}  // namespace
}  // namespace LAUNCHER::SOURCES::CARD

void LAUNCHER::SOURCES::CARD::list() {
  const Vector<String> names = GET::branches();
  const auto at = std::ranges::find(names, SOURCES::marked);
  GUI::set(document, IDS::SOURCE::LIST, GUI::Rows{names.size()});
  GUI::set(
    document, IDS::SOURCE::LIST,
    GUI::Cursor{
      at == names.end() ? GUI::Cursor::NONE
                        : static_cast<Whole>(at - names.begin())});
  name(names);
}
