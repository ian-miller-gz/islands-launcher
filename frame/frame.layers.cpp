// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/dialog.hpp>

#include "../cartridge.hpp"

namespace LAUNCHER {
namespace {
using Layer = void (*)(GFX::Pass &pass);

void ground(GFX::Pass &pass) {
  if (!BEAMS::GET::cut()) IDLE::paint(pass);
}

constexpr Layer LAYERS[] = {
  ground,
  PAGES::flush,
  RAIL::flush,
  MARK::crest,
  CARDS::flush,
  BEAMS::draw,
  [](GFX::Pass &pass) { GUI::DIALOG::flush(pass); },
};
}  // namespace
}  // namespace LAUNCHER

void LAUNCHER::layers(GFX::Pass &pass) {
  for (const Layer layer : LAYERS) layer(pass);
}
