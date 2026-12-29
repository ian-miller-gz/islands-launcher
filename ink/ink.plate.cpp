// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "ink.internal.hpp"

void LAUNCHER::INK::plate(std::span<const Point> corners, GFX::Color color) {
  if (!std::ranges::all_of(corners, GET::finite)) return;
  const Outline outline = tidy({corners.begin(), corners.end()});
  if (outline.empty()) return;
  const Float deep = depth(outline, GET::pixel() / 2);
  color.a *= share(deep);
  Vector<Vertex> shape;
  shade(outline, deep, color, shape);
  lay(shape);
}
