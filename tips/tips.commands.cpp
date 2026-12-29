// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <island/gui/roster.hpp>
#include <island/gui/tip.hpp>

#include "../cartridge.hpp"
#include "tips.internal.hpp"

namespace LAUNCHER::TIPS {
namespace {
constexpr STRING::Hot NONE = "none", ALL = "all", USAGE = "usage: tips [all]";
constexpr STRING::Hot SMALL = "cards", WINDOW = "window";
constexpr STRING::Hot BUTTON = "button", LABEL = "label", APART = " ";
constexpr STRING::Hot GROUNDS[] = {STYLES::CARD, STYLES::UNFOLDED, "clear"};

struct Sheet {
  String name;
  GUI::Handle document;
};

auto sheets() -> Vector<Sheet> {
  Vector<Sheet> all = {{SIDE, RAIL::document}};
  for (const PAGES::Page &page : PAGES::GET::pages())
    all.push_back({page.name, *page.document});
  all.push_back({SMALL, CARDS::document});
  all.push_back({WINDOW, WINDOWS::document()});
  return all;
}

auto raised(const Sheet &sheet) -> String {
  const GUI::Handle document = sheet.document;
  if (!GUI::GET::entry(document, GUI::TIP::PLATE).shown) return {};
  const String line(GUI::GET::text(document, GUI::TIP::LABEL));
  for (const String &control :
       {String(GUI::GET::hover(document)), String(GUI::GET::editing(document))})
    if (GUI::TIP::GET::note(document, control.c_str()) == line)
      return std::format("{}\t{}\t{}", sheet.name, control, line);
  return std::format("{}\t{}\t{}", sheet.name, NONE, line);
}

auto pressed(const GUI::Entry &entry) -> Flag {
  return entry.shown && entry.kind == BUTTON &&
         std::ranges::find(GROUNDS, entry.style) == std::end(GROUNDS);
}

auto labelled(
  GUI::Handle document, const Vector<GUI::Entry> &roster, const String &id)
  -> String {
  String label(GUI::GET::text(document, id.c_str()));
  for (const GUI::Entry &entry : roster) {
    if (entry.parent != id || entry.kind != LABEL || !entry.shown) continue;
    if (!label.empty()) label += APART;
    label += GUI::GET::text(document, entry.id.c_str());
  }
  return label;
}

void list(SHELL::Session &session, const Sheet &sheet) {
  const auto roster = GUI::GET::roster(sheet.document);
  for (const GUI::Entry &entry : roster) {
    const String said =
      GUI::TIP::GET::note(sheet.document, String(entry.id).c_str());
    if (!pressed(entry) && (said.empty() || !entry.shown)) continue;
    session.print(
      std::format(
        "{}\t{}\t{}\t{}", sheet.name, entry.id,
        labelled(sheet.document, roster, entry.id),
        said.empty() ? String(NONE) : said));
  }
}

void answer(SHELL::Session &session) {
  const Flag bare = session.arguments.size() < 2;
  if (!bare && session.arguments[1] != ALL) return session.print(USAGE);
  Flag none = true;
  for (const Sheet &sheet : sheets()) {
    if (!bare) {
      list(session, sheet);
      continue;
    }
    const String told = raised(sheet);
    if (told.empty()) continue;
    session.print(told);
    none = false;
  }
  if (bare && none) session.print(NONE);
}
}  // namespace
}  // namespace LAUNCHER::TIPS

auto LAUNCHER::TIPS::GET::commands() -> const Vector<SHELL::Command> & {
  static const Vector<SHELL::Command> table = {
    {"tips", "", answer}};
  return table;
}
