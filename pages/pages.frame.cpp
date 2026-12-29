// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <island/graphics/text/text.hpp>
#include <island/window/backend.hpp>

#include "../cartridge.hpp"

namespace LAUNCHER::PAGES {
namespace {
Frame now;

auto measured(GFX::Viewport viewport) -> Frame {
  const Float scale = GFX::TEXT::GET::scale();
  const Float unit = scale > 0 ? scale : 1.0f;
  const GUI::Extent window = {
    .w = std::floor(viewport.w / unit), .h = std::floor(viewport.h / unit)};
  return WIDE::GET::frame(window, WINDOW::GET::fullscreen());
}

void seat(const Page &page, const Place &place) {
  const GUI::Handle document = *page.document;
  GUI::set(document, PAGE, GUI::Position{.x = place.x, .y = place.y});
  GUI::set(document, PAGE, GUI::Extent{.w = place.w, .h = place.h});
}

void hear() {
  const GUI::Handle document = GET::listening();
  const Flag kept = GET::veiled() && document == GET::document();
  GUI::focus(document, !kept);
}
}  // namespace
}  // namespace LAUNCHER::PAGES

void LAUNCHER::PAGES::place(GFX::Viewport viewport) {
  now = measured(viewport);
  GUI::place(RAIL::document, viewport);
  for (const Page &page : GET::pages()) {
    GUI::place(*page.document, viewport);
    seat(page, page.document == &LOGS::document ? now.log : now.page);
  }
  GUI::place(CARDS::document, viewport);
  hear();
}

void LAUNCHER::PAGES::flush(GFX::Pass &pass) {
  for (const Page &page : GET::pages()) GUI::flush(*page.document, pass);
}

auto LAUNCHER::PAGES::GET::frame() -> const Frame & { return now; }
