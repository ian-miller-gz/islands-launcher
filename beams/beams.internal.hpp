// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::BEAMS {
struct Source {
  auto (*stands)() -> Flag;
  auto (*ready)(Float seconds) -> Flag;
  auto (*share)(Float seconds) -> Float;
  auto (*step)(Float share) -> String;
  auto (*late)(Float share) -> Flag;
  void (*cancel)();
  void (*hide)();
  Flag brief = false;
};

extern const Source TRIAL, RETURN, WORK;

void hold(Float share);
void play(Float seconds);
void end();

auto source() -> const Source *;
auto moment() -> Moment;
auto step(Float share) -> String;

auto window() -> GUI::Extent;
auto unit() -> Float;

void turn(Flag on);

constexpr Float EDGE = 16;

struct Ground {
  Float middle = 0, top = 0, scale = 1, unit = 1;
};

auto laid(const MARK::Beams &table, Whole at, Float way) -> PAGES::Place;
auto extent(const MARK::Beams &table) -> GUI::Extent;
auto foot(Flag beneath) -> Float;
auto carries(const PAGES::Place &beam, Float scale) -> Flag;
auto snapped(const PAGES::Place &place, Float unit) -> PAGES::Place;
void seat(
  Place &found, const Beam &carrier, const Moment &moment, const Ground &on);

auto rim(Float unit) -> Float;
auto plates(const Place &place) -> Vector<PAGES::Place>;
struct Stand {
  Moment moment;
  Place place;
};
auto drawn() -> const Stand &;
void write(const Stand &stand);
void shape(const Vector<WINDOW::Area> &areas);

void tell(SHELL::Session &session, Float share, const Place &place);
void tell(SHELL::Session &session, const Vector<WINDOW::Area> &areas);
auto stand(SHELL::Session &session) -> Flag;
}  // namespace LAUNCHER::BEAMS
