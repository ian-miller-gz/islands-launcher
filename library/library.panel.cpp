// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

namespace LAUNCHER::LIBRARY {
namespace {
constexpr STRING::Hot RELEASED = "library.version";
constexpr STRING::Hot FIRST = "library.launch";
constexpr STRING::Hot ANOTHER = "library.another";

struct Seat {
  STRING::Hot id;
  Float Place::*top;
  Float drop = 0;
};

constexpr Seat SEATS[] = {
  {IDS::LOGO, &Place::logo},           {IDS::PREVIEW, &Place::picture},
  {IDS::VERSION, &Place::version, 6},  {IDS::BACK, &Place::version},
  {IDS::SUMMARY, &Place::summary},     {IDS::PSTATE, &Place::state},
  {IDS::PPROGRESS, &Place::state, 20}, {IDS::REASON, &Place::reason},
  {IDS::LAUNCH, &Place::acts},         {IDS::PUPDATE, &Place::acts},
  {IDS::UNINSTALL, &Place::leave}};

void write(STRING::Hot id, const String &text) {
  const Float room = GET::room().width - SIDE * 2;
  GUI::set(
    document, id, GUI::Text{LAUNCHER::GET::fitted(document, id, text, room)});
}

void draw(STRING::Hot id, const PICTURES::Picture &picture, GUI::Extent size) {
  const Flag on = size.h > 0;
  show(document, id, on);
  if (!on) return;
  GUI::set(document, id, GUI::Image{.atlas = picture.atlas});
  GUI::set(document, id, size);
}

void launcher(const Entry &entry) {
  const Flag standing = RUNS::GET::count(entry.directory) > 0;
  const STRING::Hot dress = !GET::barred(entry).empty() ? STYLES::STILL
                            : standing                  ? STYLES::PLACE
                                                        : STYLES::CALL;
  GUI::set(document, IDS::LAUNCH, GUI::Style{dress});
  GUI::set(
    document, IDS::LAUNCH, GUI::Text{TEXT::get(standing ? ANOTHER : FIRST)});
}

void stand(const Place &place) {
  for (const Seat &seat : SEATS)
    lower(document, seat.id, place.*seat.top + seat.drop);
  span(document, IDS::CHOSEN, 0, place.foot);
}
}  // namespace
}  // namespace LAUNCHER::LIBRARY

void LAUNCHER::LIBRARY::PANEL::refresh() {
  const Whole at = LAUNCHER::GET::picked();
  show(document, IDS::CHOSEN, at < entries.size());
  if (at >= entries.size()) return;
  const Entry &entry = entries[at];
  const auto &logo = PICTURES::get(entry, PICTURES::LOGO);
  const auto &preview = PICTURES::get(entry, PICTURES::PREVIEW);
  const STRIP::Shape shape = STRIP::shape(entry);
  const Place place = GET::place(
    GET::room(), logo.own, preview.own, SUMMARY::write(entry), shape.rows);
  write(IDS::NAMED, entry.name);
  write(
    IDS::VERSION,
    entry.release.empty() ? String() : TEXT::fill(RELEASED, entry.release));
  draw(IDS::LOGO, logo, place.logo > 0 ? GET::logo(logo.own) : GUI::Extent{});
  draw(IDS::PREVIEW, preview, place.view);
  launcher(entry);
  stand(place);
  RETURN::refresh(entry);
  REMOVAL::refresh(entry, place);
  UPDATE::refresh(entry);
  STRIP::refresh(shape, place);
}
