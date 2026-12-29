// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

namespace LAUNCHER::PAGES {
namespace {
constexpr STRING::Hot SHELL = "launcher.gui";
constexpr STRING::Hot SMALL = "cards.gui";
constexpr STRING::Hot SUFFIX = ".gui";

constexpr Page ROWS[] = {
  {.name = LIBRARY,
   .document = &LIBRARY::document,
   .edition = true,
   .settle = LIBRARY::settle,
   .refresh = LIBRARY::refresh,
   .click = LIBRARY::click,
   .land = LIBRARY::land,
   .take = LIBRARY::take},
  {.name = STORE,
   .document = &STORE::document,
   .settle = STORE::visit,
   .refresh = STORE::refresh,
   .click = STORE::click},
  {.name = LOGS,
   .document = &LOGS::document,
   .settle = LOGS::settle,
   .refresh = LOGS::refresh,
   .click = LOGS::click,
   .key = LOGS::key},
  {.name = SETTINGS,
   .document = &SETTINGS::document,
   .edition = true,
   .settle = SETTINGS::settle,
   .refresh = SETTINGS::refresh,
   .leave = SETTINGS::leave,
   .click = SETTINGS::click,
   .land = SETTINGS::land,
   .take = SETTINGS::take,
   .commit = SETTINGS::commit,
   .key = SETTINGS::key}};
}  // namespace
}  // namespace LAUNCHER::PAGES

auto LAUNCHER::PAGES::mount(STRING::Hot assets) -> Status {
  RAIL::document = GUI::mount(assets, SHELL);
  CARDS::document = GUI::mount(assets, SMALL);
  Flag whole = RAIL::document != GUI::NONE && CARDS::document != GUI::NONE;
  for (const Page &page : GET::pages()) {
    *page.document = GUI::mount(assets, (String(page.name) + SUFFIX).c_str());
    whole = whole && *page.document != GUI::NONE;
  }
  return whole ? 0 : 1;
}

auto LAUNCHER::PAGES::GET::pages() -> const Vector<Page> & {
  static const Vector<Page> table(std::begin(ROWS), std::end(ROWS));
  return table;
}

auto LAUNCHER::PAGES::GET::page(const String &name) -> const Page * {
  const auto found = std::ranges::find_if(pages(), [&](const Page &page) {
    return name == page.name && (page.edition || !EDITION::GET::limited());
  });
  return found == pages().end() ? nullptr : &*found;
}
