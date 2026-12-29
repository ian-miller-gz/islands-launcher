// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "beams.internal.hpp"

namespace LAUNCHER::BEAMS {
namespace {
using INPUT::KEYS::Event;

constexpr Click CLICKS[] = {
  {IDS::CANCEL, [] { source()->cancel(); }}, {IDS::HIDE, hide}};

void reach() {
  const Flag cancels = GUI::GET::visibility(document, IDS::CANCEL);
  GUI::edit(document, cancels ? IDS::CANCEL : IDS::HIDE, false);
}

void take(const Event &event) {
  const Flag enters = event.action == INPUT::KEYS::ENTER && source()->brief;
  if (enters || LAUNCHER::GET::struck(event, INPUT::KEYS::ESCAPE)) hide();
  if (LAUNCHER::GET::struck(event, INPUT::KEYS::TAB)) reach();
}
}  // namespace
}  // namespace LAUNCHER::BEAMS

auto LAUNCHER::BEAMS::click(const String &id) -> Flag {
  return source() != nullptr && pressed(CLICKS, id);
}

void LAUNCHER::BEAMS::react() {
  if (!GET::open()) return;
  Vector<String> ids;
  for (const GUI::Event &event : GUI::GET::events(document))
    if (event.kind == GUI::Event::CLICKED) ids.push_back(String(event.id));
  if (source()->brief && GUI::GET::pressed(document)) hide();
  for (const Event &event :
       {GUI::GET::keyed(document), GUI::GET::passed(document)})
    take(event);
  for (const String &id : ids) click(id);
  poll();
}
