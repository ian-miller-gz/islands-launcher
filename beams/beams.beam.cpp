// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../cartridge.hpp"
#include "beams.internal.hpp"

namespace LAUNCHER::BEAMS {
namespace {
using MARK::Beams;

constexpr Float OWN = 0.25f;
constexpr Whole LATER = 50;
constexpr double TURN = 127.1, SEEDED = 311.7, SPREAD = 43758.5453;

auto chance(const Beams &table, Whole at) -> Float {
  const double angle =
    TURN * static_cast<double>(at) + SEEDED * static_cast<double>(table.seed);
  const double turned = std::sin(angle) * SPREAD;
  return static_cast<Float>(turned - std::floor(turned));
}

auto offset(const Beams &table, Whole at) -> Float {
  return static_cast<Float>(at) - static_cast<Float>(table.count - 1) / 2;
}

auto own(const Beams &table, Whole at) -> Float {
  return offset(table, at) == 0 ? OWN : 1;
}

auto high(const Beams &table, Whole at) -> Float {
  return table.size * (offset(table, at) == 0 ? table.middle : 1);
}

auto away(const Beams &table, Whole at) -> Float {
  const Float out =
    own(table, at) * (chance(table, at) - 0.5f) * 2 * table.stagger;
  return std::copysign(std::max(std::abs(out), NEAR), out);
}
}  // namespace
}  // namespace LAUNCHER::BEAMS

auto LAUNCHER::BEAMS::GET::straight(Float share, Whole count) -> Whole {
  constexpr Float SLIP = 1e-4f;
  const Float whole = std::floor(share * static_cast<Float>(count) + SLIP);
  return std::min(static_cast<Whole>(std::max(whole, 0.0f)), count);
}

auto LAUNCHER::BEAMS::laid(const Beams &table, Whole at, Float way)
  -> PAGES::Place {
  const Float loose = 1 - table.align * way;
  const Float less = own(table, at) * table.uneven * chance(table, at + LATER);
  const Float wide = table.length * (1 - loose * less);
  const Float middle =
    loose * away(table, at) - offset(table, at) * table.slant;
  Float top = 0;
  for (Whole above = 0; above < at; above += 1)
    top += high(table, above) + table.space;
  return {.x = middle - wide / 2, .y = top, .w = wide, .h = high(table, at)};
}

auto LAUNCHER::BEAMS::extent(const Beams &table) -> GUI::Extent {
  Float reach = 0;
  for (Whole at = 0; at < table.count; at += 1)
    for (const Float way : {0.0f, 1.0f}) {
      const PAGES::Place beam = laid(table, at, way);
      reach = std::max({reach, -beam.x, beam.x + beam.w});
    }
  const PAGES::Place last = laid(table, table.count - 1, 1);
  return {.w = reach * 2, .h = last.y + last.h};
}
