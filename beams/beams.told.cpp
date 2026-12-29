// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../cartridge.hpp"
#include "beams.internal.hpp"

namespace LAUNCHER::BEAMS {
namespace {
constexpr STRING::Hot TEXTS[] = {IDS::NAME, IDS::STEP, IDS::SHARE};
}  // namespace
}  // namespace LAUNCHER::BEAMS

void LAUNCHER::BEAMS::tell(
  SHELL::Session &session, Float share, const Place &place) {
  const Whole count = place.beams.size();
  session.print(
    std::format(
      "share {:.4f} line {} of {} scale {:.3f}{}", share,
      GET::straight(share, count), count, place.scale,
      place.beneath ? " beneath" : ""));
  for (Whole at = 0; at < count; at += 1) {
    const Beam &beam = place.beams[at];
    session.print(
      std::format(
        "beam {} {:.2f},{:.2f} {:.2f}x{:.2f} filled {:.4f}{}", at, beam.x,
        beam.y, beam.w, beam.h, beam.filled, beam.straight ? " line" : ""));
  }
}

void LAUNCHER::BEAMS::tell(
  SHELL::Session &session, const Vector<WINDOW::Area> &areas) {
  session.print(std::format("areas {}", areas.size()));
  for (const WINDOW::Area &area : areas)
    session.print(
      std::format("area {},{} {}x{}", area.x, area.y, area.w, area.h));
}

auto LAUNCHER::BEAMS::stand(SHELL::Session &session) -> Flag {
  session.print(GET::open() ? "beams open" : "beams closed");
  if (GET::open()) {
    for (const STRING::Hot id : TEXTS)
      session.print(String(id) + " " + String(GUI::GET::text(document, id)));
    tell(session, drawn().moment.share, drawn().place);
  }
  if (GET::open() && !GET::cut())
    session.print("areas refused");
  else
    tell(session, WINDOW::GET::outline());
  return true;
}
