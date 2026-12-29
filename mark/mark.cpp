// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <island/graphics/text/text.hpp>

#include "../cartridge.hpp"
#include "mark.internal.hpp"

namespace LAUNCHER::MARK {
namespace {
constexpr STRING::Hot CREST = "crest";

auto scale() -> Float {
  const Float now = GFX::TEXT::GET::scale();
  return now > 0 ? now : 1.0f;
}

auto stood(INK::Point middle, Float pixels) -> Stand {
  const Picture *picture = fitted(pixels);
  if (picture == nullptr) return {.field = pixels};
  const Box &drawn = picture->drawn;
  const Float west = middle.x * scale() - drawn.w / 2 - drawn.x;
  const Float north = middle.y * scale() - drawn.h / 2 - drawn.y;
  return {
    .picture = picture,
    .field = pixels,
    .corner = {.x = std::round(west), .y = std::round(north)}};
}

void lay(GFX::Pass &pass, const Stand &stand) {
  if (stand.picture == nullptr) return;
  const auto batch = stand.picture->batch;
  const auto side = static_cast<Float>(stand.picture->side);
  GFX::SPRITES::write(batch, GFX::SPRITES::screen());
  GFX::SPRITES::push(
    batch, {.x = stand.corner.x, .y = stand.corner.y, .w = side, .h = side});
  GFX::SPRITES::flush(batch, pass);
}

auto stand() -> Stand {
  const auto at = GUI::GET::origin(RAIL::document, CREST);
  const auto place = GUI::GET::extent(RAIL::document, CREST);
  return stood(
    {.x = at.x + place.w / 2, .y = at.y + place.h / 2},
    asked > 0 ? asked : MARK::GET::side(place) * scale());
}
}  // namespace
}  // namespace LAUNCHER::MARK

void LAUNCHER::MARK::draw(GFX::Pass &pass, INK::Point middle, Float side) {
  lay(pass, stood(middle, side * scale()));
}

auto LAUNCHER::MARK::crested() -> Stand {
  if (PAGES::GET::veiled() || EDITION::GET::limited()) return {};
  return stand();
}

void LAUNCHER::MARK::crest(GFX::Pass &pass) { lay(pass, crested()); }

auto LAUNCHER::MARK::GET::side(GUI::Extent place) -> Float {
  const Float room = AIR * 2;
  const Float side = std::min((place.w - room) / WIDE, (place.h - room) / HIGH);
  return std::max(side, 0.0f);
}

auto LAUNCHER::MARK::GET::fitting(const Vector<Whole> &sides, Float pixels)
  -> Whole {
  const auto over = std::ranges::find_if(
    sides, [pixels](Whole side) { return static_cast<Float>(side) > pixels; });
  return over == sides.begin() ? 0 : *std::prev(over);
}

auto LAUNCHER::MARK::GET::drawable() -> Flag {
  return stand().picture != nullptr;
}
