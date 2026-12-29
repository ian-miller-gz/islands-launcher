// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../cartridge.hpp"
#include "ink.internal.hpp"

namespace LAUNCHER::INK {
namespace {
using namespace PLANE;

constexpr Float NEAR = 1.0f / 64;

auto area(const Outline &outline) -> Float {
  Float twice = 0;
  for (Whole at = 1; at + 1 < outline.size(); at += 1)
    twice +=
      cross(gap(outline[0], outline[at]), gap(outline[0], outline[at + 1]));
  return twice / 2;
}
}  // namespace
}  // namespace LAUNCHER::INK

auto LAUNCHER::INK::PLANE::unit(Point one) -> Point {
  const Float length = std::hypot(one.x, one.y);
  return length > 0 ? times(one, 1 / length) : Point{};
}

auto LAUNCHER::INK::GET::finite(Point point) -> Flag {
  return std::isfinite(point.x) && std::isfinite(point.y);
}

auto LAUNCHER::INK::tidy(const Outline &outline) -> Outline {
  const Float least = NEAR * GET::pixel();
  Outline kept;
  for (Whole at = outline.size(); at-- > 0;) {
    const Point next = kept.empty() ? outline[0] : kept.back();
    const Point side = gap(outline[at], next);
    if (dot(side, side) > least * least) kept.push_back(outline[at]);
  }
  std::ranges::reverse(kept);
  const Float held = area(kept);
  if (kept.size() < 3 || held == 0) return {};
  if (held < 0) std::ranges::reverse(kept);
  return kept;
}
