// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/graphics/backend/passes.hpp>
#include <island/graphics/windows.hpp>

#include "../cartridge.hpp"

void LAUNCHER::update() {
  poll();
  const GFX::Viewport viewport = GFX::WINDOWS::MAIN::viewport();
  PAGES::place(viewport);
  if (!prompt(viewport)) {
    GUI::poll();
    react();
  }
  PAGES::refresh();
  BEAMS::refresh();
  INK::begin();
  GFX::Pass pass = {
    .clear = GUI::GET::style(RAIL::document, STYLES::CARD).color,
    .viewport = viewport};
  layers(pass);
  GFX::PASSES::submit(std::move(pass));
  KEPT::poll();
}
