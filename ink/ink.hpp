// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <span>

namespace LAUNCHER::INK {
struct Point {
  Float x = 0, y = 0;
};

constexpr Whole FRAMES = 3;

constexpr Whole MOST = 16384;

void create();

void begin();

void plate(std::span<const Point> corners, GFX::Color color);

void flush(GFX::Pass &pass);

namespace GET {
auto left() -> Whole;
auto pixel() -> Float;
}  // namespace GET
}  // namespace LAUNCHER::INK
