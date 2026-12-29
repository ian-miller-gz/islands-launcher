// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <common.hpp>

#include "../cartridge.hpp"

namespace LAUNCHER::EDITION {
namespace {
using RAIL::document;

constexpr STRING::Hot CREST = "crestnote";
constexpr STRING::Hot BOARD = "crest";
constexpr STRING::Hot ISLANDS = "side.islands";

void crest(const String &text) {
  GUI::set(document, CREST, GUI::Text{text});
  const Float room = GUI::GET::extent(document, BOARD).w;
  const Float reach =
    LAUNCHER::GET::advance(document, CREST) * static_cast<Float>(text.size());
  slide(document, CREST, std::max((room - reach) / 2, 0.0f));
}
}  // namespace
}  // namespace LAUNCHER::EDITION

void LAUNCHER::EDITION::read() {
  name.clear();
  IO::STREAMS::Input in(COMMON::HOME + "/" + PATH);
  String line, key, value;
  while (std::getline(in, line))
    if (STRING::pair(line, key, value) && key == NAME) name = value;
}

auto LAUNCHER::EDITION::GET::limited() -> Flag { return !name.empty(); }

void LAUNCHER::EDITION::refresh() {
  show(document, CREST, GET::limited() || !MARK::GET::drawable());
  crest(GET::limited() ? name : TEXT::get(ISLANDS));
}
