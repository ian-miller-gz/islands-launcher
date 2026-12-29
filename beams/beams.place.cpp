// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "beams.internal.hpp"

namespace LAUNCHER::BEAMS {
namespace {
using MARK::Beams;

constexpr Float LEAST = 0.05f;

auto fitted(GUI::Extent whole, GUI::Extent window, Float foot) -> Float {
  const Float across = (window.w - EDGE * 2) / whole.w;
  const Float down = (window.h - EDGE * 2 - foot) / whole.h;
  return std::max(std::min({1.0f, across, down}), LEAST);
}

auto way(const Moment &moment, Whole at) -> Float {
  if (at >= moment.since.size() || moment.since[at] < 0) return 0;
  if (moment.still) return 1;
  const Float part = std::min(moment.since[at] / SLIDE, 1.0f);
  return part * part * (3 - 2 * part);
}

auto stood(const Beams &table, const Moment &moment, Whole at, Ground ground)
  -> Beam {
  const PAGES::Place beam = laid(table, at, way(moment, at));
  const PAGES::Place seat = snapped(
    {.x = ground.middle + beam.x * ground.scale,
     .y = ground.top + beam.y * ground.scale,
     .w = beam.w * ground.scale,
     .h = beam.h * ground.scale},
    ground.unit);
  const Float part = moment.share * static_cast<Float>(table.count);
  return {
    .x = seat.x,
    .y = seat.y,
    .w = seat.w,
    .h = seat.h,
    .filled = std::clamp(part - static_cast<Float>(at), 0.0f, 1.0f),
    .straight = at < GET::straight(moment.share, table.count)};
}
}  // namespace
}  // namespace LAUNCHER::BEAMS

auto LAUNCHER::BEAMS::GET::place(
  const Moment &moment, GUI::Extent window, Float unit) -> Place {
  const Beams &table = MARK::GET::table().beams;
  const Whole carrier = (table.count - 1) / 2;
  const GUI::Extent whole = extent(table);
  Place found = {.scale = fitted(whole, window, foot(false))};
  found.beneath = !carries(laid(table, carrier, 0), found.scale);
  if (found.beneath) found.scale = fitted(whole, window, foot(true));
  const Float tall = whole.h * found.scale;
  const Float low = window.h - EDGE - foot(found.beneath) - tall;
  const Ground ground = {
    .middle = window.w / 2,
    .top = std::min((window.h - tall) / 2, low),
    .scale = found.scale,
    .unit = unit};
  for (Whole at = 0; at < table.count; at += 1)
    found.beams.push_back(stood(table, moment, at, ground));
  seat(found, found.beams[carrier], moment, ground);
  return found;
}
