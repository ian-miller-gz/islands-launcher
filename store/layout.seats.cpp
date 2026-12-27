// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

namespace LAUNCHER::STORE::SEATS {
namespace {
constexpr Float MARGIN = 16;
constexpr Float GAP = 8;
constexpr Float TOP = 59;
constexpr Float DOOR = 96;
constexpr Float LINE = 120;
constexpr Float DOORS = DOOR + GAP + DOOR + GAP + LINE;
constexpr Float RIM = 4;

// One line: the seats of a wide page, and how far the texts may close up.
constexpr Seats WIDE = {
  .release = 260, .detail = 380, .state = 620, .install = 756, .pitch = 44};
constexpr Float WHOLE = WIDE.install + DOORS + MARGIN;
constexpr Float SLACK = 156;
constexpr Float NAMED = 0.75f;  // the name's share of it, not the release's
constexpr Float TEXT = 5;
constexpr Float BAR = 31;

// Two lines: eight rows stand in a window 600 high.
constexpr Float FOLDED = 60;
constexpr Float RELEASE = 80;
constexpr Float BENEATH = 31;
constexpr Float FOOT = 52;

void put(STRING::Hot column, Whole at, Float x, Float y) {
  GUI::set(
    document, IDS::cell(column, at).c_str(), GUI::Position{.x = x, .y = y});
}

auto width(const String &id, const String &text) -> Float {
  return LAUNCHER::GET::advance(id) *
         static_cast<Float>(LAUNCHER::GET::plain(text).size());
}

void cut(STRING::Hot column, Whole at, const String &text, Float room) {
  const String id = IDS::cell(column, at);
  GUI::set(
    document, id.c_str(), GUI::Text{LAUNCHER::GET::fitted(id, text, room)});
}

void gauge(const Seats &seats, Whole at, Float top) {
  const Float from = seats.folded ? MARGIN : seats.state;
  const Float until = seats.folded ? seats.edge : seats.install + DOOR;
  put(IDS::PROGRESS, at, from, top + (seats.folded ? FOOT : BAR));
  GUI::set(
    document, IDS::cell(IDS::PROGRESS, at).c_str(),
    GUI::Extent{.w = until - from, .h = RIM});
}
}  // namespace
}  // namespace LAUNCHER::STORE::SEATS

auto LAUNCHER::STORE::SEATS::measure() -> Seats {
  const Float page = GUI::GET::measured(document, IDS::SHELL).w -
                     GUI::GET::position(document, IDS::OFFERS).x -
                     GUI::GET::extent(document, IDS::OFFERS).w;
  const Float slack = std::max(WHOLE - page, 0.0f);
  Seats seats = WIDE;
  if (slack > SLACK) {
    seats = {
      .release = MARGIN,
      .detail = MARGIN + RELEASE,
      .pitch = FOLDED,
      .folded = true};
    seats.install = page - MARGIN - DOORS;
    seats.edge = page - MARGIN;
    return seats;
  }
  seats.release -= slack * NAMED;
  seats.detail -= slack;
  seats.state -= slack;
  seats.install -= slack;
  seats.edge = seats.install - GAP;
  return seats;
}

void LAUNCHER::STORE::SEATS::write(
  const Seats &seats, Whole at, const Offer &offer, const String &state) {
  const Float top = TOP + seats.pitch * static_cast<Float>(at);
  const Float text = top + (seats.folded ? BENEATH : TEXT);
  const Float ends = seats.edge - width(IDS::cell(IDS::STANDING, at), state);
  const Float told =
    seats.detail + width(IDS::cell(IDS::DETAIL, at), offer.description) + GAP;
  const Float stands =
    seats.folded ? ends : std::min(std::max(seats.state, told), ends);
  const Float named = (seats.folded ? seats.install : seats.release) - GAP;
  cut(IDS::CALLED, at, offer.name, named - MARGIN);
  cut(IDS::VERSION, at, offer.release, seats.detail - GAP - seats.release);
  cut(
    IDS::DETAIL, at, offer.description,
    (state.empty() ? seats.edge : stands - GAP) - seats.detail);
  GUI::set(document, IDS::cell(IDS::STANDING, at).c_str(), GUI::Text{state});
  put(IDS::CALLED, at, MARGIN, top + TEXT);
  put(IDS::VERSION, at, seats.release, text);
  put(IDS::DETAIL, at, seats.detail, text);
  put(IDS::STANDING, at, stands, text);
  put(IDS::INSTALL, at, seats.install, top);
  put(IDS::UPDATE, at, seats.install + DOOR + GAP, top);
  put(IDS::RLINE, at, seats.install + (DOOR + GAP) * 2, top);
  gauge(seats, at, top);
}
