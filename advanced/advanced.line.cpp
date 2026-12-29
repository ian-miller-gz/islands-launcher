// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "advanced.internal.hpp"

namespace LAUNCHER::ADVANCED::MENU {
namespace {
namespace IDS = LAUNCHER::SETTINGS::IDS;
using LAUNCHER::SETTINGS::document;

auto part(const String &id) -> Flag { return id.starts_with(IDS::LINE); }

auto elsewhere() -> Flag {
  if (!GUI::GET::pressed(document)) return false;
  for (const GUI::Event &event : GUI::GET::events(document))
    if (event.kind == GUI::Event::PRESSED && part(String(event.id)))
      return false;
  return true;
}

void reach(const Row &row) {
  GUI::edit(document, cell(IDS::LINE, present(row)).c_str(), false);
}
}  // namespace
}  // namespace LAUNCHER::ADVANCED::MENU

auto LAUNCHER::ADVANCED::MENU::stands() -> Flag {
  return GUI::GET::visibility(document, IDS::LINES);
}

void LAUNCHER::ADVANCED::MENU::fold() {
  if (!stands()) return;
  const Flag held = part(String(GUI::GET::editing(document)));
  show(document, IDS::LINES, false);
  if (held) GUI::edit(document, IDS::LINE, false);
}

void LAUNCHER::ADVANCED::MENU::turn() {
  const Row row = GET::picked();
  if (stands()) return fold();
  if (row.leaf.empty() || !GET::barred(row).empty()) return;
  entries(row);
  show(document, IDS::LINES, true);
  reach(row);
}

void LAUNCHER::ADVANCED::MENU::choose(Whole at) {
  const Row row = GET::picked();
  const Vector<String> lines = offered(row);
  fold();
  if (at < lines.size() && at != present(row)) LINE::take(row.leaf, lines[at]);
}

void LAUNCHER::ADVANCED::MENU::refresh(const Row &row) {
  const Flag barred = !GET::barred(row).empty();
  show(document, IDS::LINE, !row.leaf.empty());
  GUI::set(
    document, IDS::LINE, GUI::Style{barred ? STYLES::STILL : STYLES::PLACE});
  name(row);
  if (!stands()) return;
  if (barred || row.leaf.empty() || elsewhere()) return fold();
  entries(row);
  if (!String(GUI::GET::editing(document)).starts_with(IDS::LINE)) reach(row);
}
