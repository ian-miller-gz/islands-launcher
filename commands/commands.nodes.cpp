// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <island/gui/roster.hpp>

#include "../cartridge.hpp"

namespace LAUNCHER::COMMANDS {
namespace {
constexpr STRING::Hot SIDE = "launcher", SMALL = "cards", BARS = "beams";
constexpr STRING::Hot BREAKS = "\t\r\n";
constexpr Char BLANK = ' ';

struct Sheet {
  STRING::Hot name;
  GUI::Handle document;
};

auto sheets() -> Vector<Sheet> {
  Vector<Sheet> all = {{SIDE, RAIL::document}};
  for (const PAGES::Page &page : PAGES::GET::pages())
    all.push_back({page.name, *page.document});
  all.push_back({SMALL, CARDS::document});
  all.push_back({BARS, BEAMS::document});
  return all;
}

auto lined(String text) -> String {
  const String breaks = BREAKS;
  std::ranges::replace_if(
    text, [&](Char letter) { return breaks.contains(letter); }, BLANK);
  return text;
}

auto told(const Sheet &sheet, const GUI::Entry &entry) -> String {
  return std::format(
    "{}\t{}\t{}\t{}\t{:.1f},{:.1f}\t{:.1f} x {:.1f}\t{}\t{}", sheet.name,
    entry.id, entry.kind, entry.parent, entry.origin.x, entry.origin.y,
    entry.measured.w, entry.measured.h, entry.style,
    lined(GUI::GET::text(sheet.document, entry.id.c_str())));
}

void nodes(SHELL::Session &session) {
  const String asked =
    session.arguments.size() > 1 ? session.arguments[1] : String();
  Flag known = asked.empty();
  for (const Sheet &sheet : sheets()) {
    if (!asked.empty() && asked != sheet.name) continue;
    known = true;
    for (const GUI::Entry &entry : GUI::GET::roster(sheet.document))
      if (entry.shown) session.print(told(sheet, entry));
  }
  if (!known) session.print("refused: " + asked);
}
}  // namespace
}  // namespace LAUNCHER::COMMANDS

auto LAUNCHER::COMMANDS::GET::nodes() -> const Vector<SHELL::Command> & {
  static const Vector<SHELL::Command> table = {
    {"nodes", "",
     COMMANDS::nodes}};
  return table;
}
