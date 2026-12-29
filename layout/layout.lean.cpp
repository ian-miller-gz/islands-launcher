// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

void LAUNCHER::lean(
  GUI::Handle document, const String &id, const String &text) {
  auto extent = GUI::GET::extent(document, id.c_str());
  extent.w = GET::advance(document, id) * static_cast<Float>(text.size());
  GUI::set(document, id.c_str(), extent);
  GUI::set(document, id.c_str(), GUI::Text{text});
}
