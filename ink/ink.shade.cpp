// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "ink.internal.hpp"

namespace LAUNCHER::INK {
namespace {
using namespace PLANE;

constexpr Float FLAT = 1e-4f;
constexpr Float SPIKE = 4;
constexpr Whole HALVINGS = 10;

auto direction(const Outline &outline, Whole side) -> Point {
  return unit(gap(outline[side], outline[(side + 1) % outline.size()]));
}

auto met(Point one, Point two, Float by) -> Point {
  const Float turn = cross(one, two);
  if (turn < FLAT && turn > -FLAT) return times(two, by);
  return {by * (two.y - one.y) / turn, by * (one.x - two.x) / turn};
}

auto held(Point away, Float limit) -> Point {
  const Float far = dot(away, away);
  return far > limit * limit ? times(unit(away), limit) : away;
}

auto moved(const Outline &outline, Float by) -> Vector<Point> {
  Vector<Point> corners;
  const Whole count = outline.size();
  const Float most = SPIKE * GET::pixel();
  for (Whole at = 0; at < count; at += 1) {
    const Whole before = (at + count - 1) % count;
    const Point away = met(
      turned(direction(outline, before)), turned(direction(outline, at)), by);
    corners.push_back(sum(outline[at], held(away, most)));
  }
  return corners;
}

auto stands(const Outline &outline, Float deep) -> Flag {
  const Vector<Point> inner = moved(outline, -deep);
  for (Whole at = 0; at < inner.size(); at += 1) {
    const Point side = gap(inner[at], inner[(at + 1) % inner.size()]);
    if (dot(side, direction(outline, at)) < 0) return false;
  }
  return true;
}
}  // namespace
}  // namespace LAUNCHER::INK

auto LAUNCHER::INK::depth(const Outline &outline, Float limit) -> Float {
  if (stands(outline, limit)) return limit;
  Float least = 0, most = limit;
  for (Whole step = 0; step < HALVINGS; step += 1) {
    const Float middle = (least + most) / 2;
    (stands(outline, middle) ? least : most) = middle;
  }
  return least;
}

auto LAUNCHER::INK::share(Float deep) -> Float {
  const Float half = GET::pixel() / 2;
  return deep < half ? 2 * deep / (deep + half) : 1.0f;
}

void LAUNCHER::INK::shade(
  const Outline &outline, Float deep, GFX::Color color, Vector<Vertex> &into) {
  const Vector<Point> inner = moved(outline, -deep);
  const Vector<Point> outer = moved(outline, GET::pixel() / 2);
  const GFX::Color none = {color.r, color.g, color.b, 0};
  const auto place = [&](Point point, GFX::Color ink) {
    into.push_back({point.x, point.y, ink});
  };
  for (Whole at = 1; at + 1 < inner.size(); at += 1)
    for (const Whole corner : {Whole{0}, at, at + 1})
      place(inner[corner], color);
  for (Whole at = 0; at < outline.size(); at += 1) {
    const Whole next = (at + 1) % outline.size();
    place(inner[at], color), place(outer[at], none), place(outer[next], none);
    place(inner[at], color), place(outer[next], none),
      place(inner[next], color);
  }
}
