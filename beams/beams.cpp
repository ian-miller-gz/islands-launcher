// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <island/gui/dialog.hpp>
#include <limits>
#include <logger.hpp>

#include "../cartridge.hpp"
#include "beams.internal.hpp"

namespace LAUNCHER::BEAMS {
namespace {
constexpr STRING::Hot SHEET = "beams", SUFFIX = ".gui";
constexpr STRING::Hot CATEGORY = "~/launcher/beams";
constexpr Float NEVER = std::numeric_limits<Float>::infinity();
constexpr const Source *SOURCES[] = {&TRIAL, &RETURN, &WORK};

const Source *current = nullptr;
Float begun = 0;
Vector<Float> done;

auto stands() -> const Source * {
  for (const Source *source : SOURCES)
    if (source->stands()) return source;
  return nullptr;
}

auto share() -> Float {
  return current ? current->share(CLOCK::GET::elapsed() - begun) : 0;
}

void advance(Float when) {
  const Whole count = MARK::GET::table().beams.count;
  done.resize(count, NEVER);
  const Whole straight = GET::straight(share(), count);
  for (Whole at = 0; at < straight; at += 1)
    if (done[at] == NEVER) done[at] = when;
}

void begin(const Source *source) {
  current = source;
  begun = CLOCK::GET::elapsed();
  done.clear();
  advance(begun - SLIDE);
}
}  // namespace
}  // namespace LAUNCHER::BEAMS

auto LAUNCHER::BEAMS::mount(STRING::Hot assets) -> Status {
  if (MARK::GET::table().beams.cut != 0)
    LOGGER::get(CATEGORY).warn("the beams' ends are drawn square: cut is 0.");
  document = GUI::mount(assets, (String(SHEET) + SUFFIX).c_str());
  return document == GUI::NONE ? 1 : 0;
}

void LAUNCHER::BEAMS::poll() {
  if (const Source *source = stands(); source != current) begin(source);
  const Float now = CLOCK::GET::elapsed();
  if (current) advance(now);
  const Flag over = CARDS::GET::standing() || GUI::DIALOG::GET::active();
  turn(current && current->ready(now - begun) && (GET::open() || !over));
}

auto LAUNCHER::BEAMS::moment() -> Moment {
  Moment found = {.share = share(), .still = SETTINGS::GET::still()};
  found.late = !current || current->late(found.share);
  for (const Float when : done)
    found.since.push_back(CLOCK::GET::elapsed() - when);
  return found;
}

auto LAUNCHER::BEAMS::step(Float share) -> String {
  return current ? current->step(share) : String();
}

auto LAUNCHER::BEAMS::source() -> const Source * { return current; }

void LAUNCHER::BEAMS::hide() {
  if (current) current->hide();
}

auto LAUNCHER::BEAMS::GET::sliding() -> Flag {
  const Moment &last = drawn().moment;
  if (!open() || SETTINGS::GET::still()) return false;
  return last.share < share() ||
         std::ranges::any_of(
           last.since,
           [](Float seconds) { return seconds >= 0 && seconds < SLIDE; });
}
