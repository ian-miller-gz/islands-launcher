// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::MARK {
constexpr Float AIR = 18;

constexpr Float WIDE = 0.8f, HIGH = 0.62f;

constexpr Float LINED = 64;

struct Beams {
  Whole count = 7;
  Float size = 27, middle = 3.1f, space = 5, length = 600;
  Float slant = -40, stagger = 61, uneven = 0, cut = 0;
  Whole seed = 40;
  Float align = 1;
};

constexpr auto ink(Whole digits) -> GFX::Color {
  constexpr Whole RED = 16, GREEN = 8, MOST = 0xff;
  const auto part = [digits](Whole shift) {
    return static_cast<Float>(digits >> shift & MOST) / MOST;
  };
  return {.r = part(RED), .g = part(GREEN), .b = part(0), .a = 1};
}

struct Inks {
  GFX::Color thread, beam, fill, rim;
};

struct Table {
  Beams beams;
  Inks light = {ink(0x000000), ink(0xf6f5f4), ink(0x99c1f1), ink(0x4b7da8)};
  Inks dark = {ink(0xffffff), ink(0x1e242c), ink(0x2f6f9f), ink(0x6fb3e6)};
};

void read(STRING::Hot assets);

void draw(GFX::Pass &pass, INK::Point middle, Float side);

void crest(GFX::Pass &pass);

namespace GET {
auto table() -> const Table &;
auto inks() -> const Inks &;
auto fitting(const Vector<Whole> &sides, Float pixels) -> Whole;
auto side(GUI::Extent place) -> Float;
auto drawable() -> Flag;
auto commands() -> const Vector<SHELL::Command> &;
}  // namespace GET
}  // namespace LAUNCHER::MARK
