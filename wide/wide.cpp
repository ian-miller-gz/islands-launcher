// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <island/graphics/text/text.hpp>
#include <island/window/backend.hpp>

#include "../cartridge.hpp"

namespace LAUNCHER::WIDE {
namespace {
using PAGES::AIR, PAGES::BAR, PAGES::SIDE;

struct Asked {
  Float scale = 0;
  Flag whole = false;
  auto operator==(const Asked &) const -> bool = default;
};

Asked asked;

auto pixels(Float units, Float scale) -> Whole {
  return static_cast<Whole>(std::ceil(units * scale));
}
}  // namespace
}  // namespace LAUNCHER::WIDE

void LAUNCHER::WIDE::poll() {
  const Asked now = {
    .scale = GFX::TEXT::GET::scale(), .whole = WINDOW::GET::fullscreen()};
  if (now == asked || now.scale <= 0) return;
  asked = now;
  if (!now.whole)
    WINDOW::least(pixels(LEAST.w, now.scale), pixels(LEAST.h, now.scale));
}

auto LAUNCHER::WIDE::GET::frame(GUI::Extent window, Flag whole)
  -> PAGES::Frame {
  const Float group = std::clamp(window.w - AIR * 2, SLIM + AIR + PAGE.w, MOST);
  const Float west = std::max(std::floor((window.w - group) / 2), AIR);
  const Float side = std::clamp(group - AIR - PAGE.w, SLIM, SIDE);
  const Float top = whole ? AIR : BAR;
  const Float tall = std::max(window.h - top - AIR, PAGE.h);
  const Float left = west + side + AIR;
  const PAGES::Place page = {
    .x = left, .y = top, .w = west + group - left, .h = tall};
  PAGES::Place log = page;
  log.w = std::max(window.w - AIR - left, page.w);
  return {
    .side = {.x = west, .y = top, .w = side, .h = tall},
    .page = page,
    .log = log};
}
