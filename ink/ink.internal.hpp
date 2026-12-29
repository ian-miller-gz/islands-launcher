// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::INK {
struct Vertex {
  Float x = 0, y = 0;
  GFX::Color color;
};

using Outline = Vector<Point>;

void lay(const Vector<Vertex> &shape);

auto tidy(const Outline &outline) -> Outline;

auto depth(const Outline &outline, Float limit) -> Float;

auto share(Float deep) -> Float;

void shade(
  const Outline &outline, Float deep, GFX::Color color, Vector<Vertex> &into);

namespace GET {
auto finite(Point point) -> Flag;
}  // namespace GET
}  // namespace LAUNCHER::INK

namespace LAUNCHER::INK::PLANE {
inline auto sum(Point one, Point two) -> Point {
  return {one.x + two.x, one.y + two.y};
}
inline auto gap(Point from, Point to) -> Point {
  return {to.x - from.x, to.y - from.y};
}
inline auto times(Point one, Float by) -> Point {
  return {one.x * by, one.y * by};
}
inline auto dot(Point one, Point two) -> Float {
  return one.x * two.x + one.y * two.y;
}
inline auto cross(Point one, Point two) -> Float {
  return one.x * two.y - one.y * two.x;
}
inline auto turned(Point one) -> Point { return {one.y, -one.x}; }
auto unit(Point one) -> Point;
}  // namespace LAUNCHER::INK::PLANE
