// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/window/backend.hpp>

namespace LAUNCHER::BEAMS {
inline GUI::Handle document = GUI::NONE;

constexpr Float PATIENCE = 1.0f;
constexpr Float SLIDE = 0.3f;
constexpr Float HOLD = 0.4f, LINGER = 0.8f;
constexpr Float NEAR = 8;

struct Moment {
  Float share = 0;
  Vector<Float> since;
  Flag still = false;
  Flag late = false;
};

struct Beam {
  Float x = 0, y = 0, w = 0, h = 0, filled = 0;
  Flag straight = false;
};

struct Place {
  Vector<Beam> beams;
  Float scale = 1, mark = 0;
  GUI::Position name, step, share;
  PAGES::Place cancel, hide, plate;
  Flag beneath = false;
};

auto mount(STRING::Hot assets) -> Status;

void poll();
void react();
void refresh();
void draw(GFX::Pass &pass);

auto click(const String &id) -> Flag;
void hide();

void keep();

auto areas(const Place &place, Float unit) -> Vector<WINDOW::Area>;

namespace GET {
auto open() -> Flag;
auto cut() -> Flag;
auto sliding() -> Flag;
auto straight(Float share, Whole count) -> Whole;
auto place(const Moment &moment, GUI::Extent window, Float unit) -> Place;
auto commands() -> const Vector<SHELL::Command> &;
}  // namespace GET
}  // namespace LAUNCHER::BEAMS
