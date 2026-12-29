// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/tip.hpp>

#include "../cartridge.hpp"
#include "tips.internal.hpp"

namespace LAUNCHER::TIPS {
namespace {
constexpr STRING::Hot PANEL = "panel", LABEL = "label";
constexpr GUI::Position PAD = {.x = 10, .y = 7};
constexpr Float SIZE = 14, ABOVE = 20;
}  // namespace
}  // namespace LAUNCHER::TIPS

void LAUNCHER::TIPS::hang(GUI::Handle document) {
  constexpr STRING::Hot PLATE = GUI::TIP::PLATE, LINE = GUI::TIP::LABEL;
  GUI::NODES::create(document, GUI::NODES::ROOT, PANEL, PLATE);
  GUI::set(document, PLATE, GUI::Style{STYLES::UNFOLDED});
  GUI::set(document, PLATE, GUI::Depth{ABOVE});
  show(document, PLATE, false);
  GUI::NODES::create(document, PLATE, LABEL, LINE);
  GUI::set(document, LINE, GUI::Style{STYLES::INK});
  GUI::set(document, LINE, GUI::Size{SIZE});
  GUI::set(document, LINE, GUI::Wrap{WRAP});
  GUI::set(document, LINE, PAD);
  GUI::TIP::follow(document, true);
  if (document == RAIL::document) GUI::TIP::beside(document, GUI::EAST);
}
