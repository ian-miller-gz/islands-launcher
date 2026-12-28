// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <common.hpp>

#include "../cartridge.hpp"

namespace LAUNCHER::EDITION {
namespace {
constexpr STRING::Hot HIDDEN[] = {
  IDS::STORE, IDS::GENERAL, IDS::CORE, IDS::LINEBOX, IDS::GEAR, IDS::PUPDATE};

void crest() {
  GUI::set(document, IDS::CREST, GUI::Text{name});
  const Float room = GUI::GET::extent(document, IDS::BOARD).w;
  const Float reach =
    LAUNCHER::GET::advance(IDS::CREST) * static_cast<Float>(name.size());
  slide(IDS::CREST, std::max((room - reach) / 2, 0.0f));
}
}  // namespace
}  // namespace LAUNCHER::EDITION

void LAUNCHER::EDITION::read() {
  name.clear();
  IO::STREAMS::Input in(COMMON::HOME + "/" + PATH);
  String line, key, value;
  while (std::getline(in, line))
    if (STRING::pair(line, key, value) && key == NAME) name = value;
  if (GET::limited()) showing = IDS::MAIN;
}

auto LAUNCHER::EDITION::GET::limited() -> Flag { return !name.empty(); }

void LAUNCHER::EDITION::refresh() {
  if (!GET::limited()) return;
  for (STRING::Hot id : HIDDEN)
    GUI::set(document, id, GUI::Visibility{false});
  crest();
  auto seat = GUI::GET::position(document, IDS::BROWSER);
  seat.y = 0;
  GUI::set(document, IDS::BROWSER, seat);
}
