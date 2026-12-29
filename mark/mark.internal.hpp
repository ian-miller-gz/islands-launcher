// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <variant>

#include <island/graphics/sprites/sprites.hpp>

namespace LAUNCHER::MARK {
constexpr STRING::Hot CATEGORY = "~/launcher/mark";

struct Box {
  Float x = 0, y = 0, w = 0, h = 0;
};

struct Picture {
  Whole side = 0;
  GFX::SPRITES::Handle batch = GFX::SPRITES::NONE;
  Box drawn;
};

struct Stand {
  const Picture *picture = nullptr;
  Float field = 0;
  GUI::Position corner;
};

struct Slider {
  STRING::Hot name;
  Float least, most;
  std::variant<Whole Beams::*, Float Beams::*> place;
};

constexpr Slider SLIDERS[] = {
  {"count", 3, 25, &Beams::count},      {"size", 6, 60, &Beams::size},
  {"middle", 1, 8, &Beams::middle},     {"space", 0, 20, &Beams::space},
  {"length", 260, 900, &Beams::length}, {"slant", -40, 40, &Beams::slant},
  {"stagger", 0, 140, &Beams::stagger}, {"uneven", 0, 1, &Beams::uneven},
  {"cut", -1.5f, 1.5f, &Beams::cut},    {"seed", 1, 40, &Beams::seed},
  {"align", 0, 1, &Beams::align}};

struct Tint {
  STRING::Hot name;
  GFX::Color Inks::*place;
};

constexpr Tint TINTS[] = {
  {"thread", &Inks::thread},
  {"beam", &Inks::beam},
  {"fill", &Inks::fill},
  {"rim", &Inks::rim}};

constexpr STRING::Hot BEAMS = "beams", LIGHT = "light", DARK = "dark";

inline Float asked = 0;

void seek(STRING::Hot assets);

auto sides() -> const Vector<Whole> &;

auto fitted(Float pixels) -> const Picture *;

auto crested() -> Stand;
}  // namespace LAUNCHER::MARK
