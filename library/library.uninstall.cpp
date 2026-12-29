// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::LIBRARY::REMOVAL {
namespace {
constexpr Float BUTTON = 120, GAP = 12;
constexpr Float SLIM = 96, NEAR = 8;

auto width(const String &text) -> Float {
  return LAUNCHER::GET::advance(document, IDS::REASON) *
         static_cast<Float>(text.size());
}

void seat(Flag tight) {
  auto extent = GUI::GET::extent(document, IDS::UNINSTALL);
  extent.w = tight ? SLIM : BUTTON;
  GUI::set(document, IDS::UNINSTALL, extent);
}

void write(const String &reason, const Place &place) {
  const Float beside = place.tight ? SLIM + NEAR : 0;
  const Float room = GET::room().width - SIDE * 2 - beside;
  const String text =
    LAUNCHER::GET::fitted(document, IDS::REASON, reason, room);
  const Float high = GUI::GET::size(document, IDS::REASON);
  show(document, IDS::REASON, !reason.empty());
  slide(document, IDS::REASON, -(SIDE + beside));
  GUI::set(document, IDS::REASON, GUI::Text{text});
  GUI::set(document, IDS::REASON, GUI::Extent{.w = width(text), .h = high});
}
}  // namespace
}  // namespace LAUNCHER::LIBRARY::REMOVAL

auto LAUNCHER::LIBRARY::REMOVAL::told(const Entry &entry) -> String {
  return UNINSTALL::GET::told(entry.directory);
}

void LAUNCHER::LIBRARY::REMOVAL::refresh(
  const Entry &entry, const Place &place) {
  const String reason = told(entry);
  const STRING::Hot dress = reason.empty() ? STYLES::PLACE : STYLES::STILL;
  show(document, IDS::UNINSTALL, UNINSTALL::GET::offered(entry.directory));
  GUI::set(document, IDS::UNINSTALL, GUI::Style{dress});
  seat(place.tight);
  write(reason, place);
}

void LAUNCHER::LIBRARY::REMOVAL::run() { UNINSTALL::ask(chosen); }

auto LAUNCHER::LIBRARY::REMOVAL::reach(const Entry &entry) -> Float {
  const String reason = told(entry);
  if (reason.empty() || GET::tight(GET::room())) return 0;
  return width(reason) + GAP;
}
