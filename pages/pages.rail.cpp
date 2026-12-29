// SPDX-License-Identifier: AGPL-3.0-or-later

#include "../cartridge.hpp"

namespace LAUNCHER::RAIL {
namespace {
constexpr STRING::Hot SHELL = "shell";
constexpr STRING::Hot PANEL = "rail";
constexpr STRING::Hot MARK = "railmark";
constexpr STRING::Hot RING = "ring";
constexpr STRING::Hot NAMED = "side.";
constexpr STRING::Hot CREST = "crest";
constexpr Float TOP = 192, PITCH = 40, DROP = 11;
constexpr Float EAST = 10;

struct Told {
  String text;
  Flag ring = false;
};

Map<String, Told> told;

void slide(const String &id, Float y) {
  auto position = GUI::GET::position(document, id.c_str());
  position.y = y;
  GUI::set(document, id.c_str(), position);
}

void widen(const String &id, Float width) {
  auto extent = GUI::GET::extent(document, id.c_str());
  extent.w = width;
  GUI::set(document, id.c_str(), extent);
}

void widen(Float inner) {
  widen(CREST, inner);
  for (const PAGES::Page &page : PAGES::GET::pages()) {
    widen(page.name, inner);
    const String ring = String(page.name) + RING;
    const Float own = GUI::GET::extent(document, ring.c_str()).w;
    LAUNCHER::slide(document, ring.c_str(), PAGES::AIR + inner - EAST - own);
  }
}

void dress(const PAGES::Page &page, Flag shown, Float y) {
  const Told &said = told[page.name];
  const String ring = String(page.name) + RING;
  GUI::set(document, page.name, GUI::Visibility{shown});
  GUI::set(document, ring.c_str(), GUI::Visibility{shown && said.ring});
  if (!shown) return;
  slide(page.name, y);
  slide(ring, y + DROP);
  GUI::set(
    document, page.name,
    GUI::Text{
      said.text.empty() ? TEXT::get(String(NAMED) + page.name) : said.text});
  const Flag open =
    page.document != nullptr && *page.document == PAGES::GET::document();
  GUI::set(
    document, page.name, GUI::Style{open ? STYLES::SELECTED : STYLES::PLACE});
  if (open) slide(MARK, y);
}
}  // namespace
}  // namespace LAUNCHER::RAIL

void LAUNCHER::RAIL::refresh() {
  const PAGES::Place &side = PAGES::GET::frame().side;
  GUI::set(document, SHELL, GUI::Visibility{!PAGES::GET::veiled()});
  GUI::set(document, PANEL, GUI::Position{.x = side.x, .y = side.y});
  GUI::set(document, PANEL, GUI::Extent{.w = side.w, .h = side.h});
  widen(side.w - PAGES::AIR * 2);
  Float y = TOP;
  for (const PAGES::Page &page : PAGES::GET::pages()) {
    const Flag shown = PAGES::GET::page(page.name) != nullptr;
    dress(page, shown, y);
    if (shown) y += PITCH;
  }
  EDITION::refresh();
}

void LAUNCHER::RAIL::flush(GFX::Pass &pass) { GUI::flush(document, pass); }

auto LAUNCHER::RAIL::click(const String &id) -> Flag {
  const PAGES::Page *page = PAGES::GET::page(id);
  return page != nullptr && PAGES::open(page->name) == 0;
}

void LAUNCHER::PAGES::name(STRING::Hot page, const String &text) {
  RAIL::told[page].text = text;
}

void LAUNCHER::PAGES::ring(STRING::Hot page, Flag on) {
  RAIL::told[page].ring = on;
}
