// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::SETTINGS {
namespace {
constexpr STRING::Hot COLOR = "color";

auto filled(STRING::Hot style) -> GUI::Dye {
  GFX::Color color = GUI::GET::style(document, style).color;
  color.a = 1;
  return {style, COLOR, color};
}
}  // namespace
}  // namespace LAUNCHER::SETTINGS

void LAUNCHER::SETTINGS::dress() {
  Vector<GUI::Dye> laid;
  if (GET::solid())
    for (const STRING::Hot style : LOOK::THROUGH) laid.push_back(filled(style));
  GUI::dye(GUI::GET::theme(), laid);
}
