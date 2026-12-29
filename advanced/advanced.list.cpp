// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "advanced.internal.hpp"

namespace LAUNCHER::ADVANCED {
namespace {
namespace IDS = LAUNCHER::SETTINGS::IDS;
using LAUNCHER::SETTINGS::document;

constexpr STRING::Hot BUILTIN = "advanced.core", JOINED = "advanced.added";
constexpr Breadth WIDE = {248, 288}, SLIM = {200, 232};
constexpr Float RIM = 28, NOTE = 56;

Whole generation = 0;

void keep() {
  const Whole now = GUI::GET::generation(document);
  if (generation != now) mark();
  generation = now;
}

auto noted(const Row &row) -> String {
  if (row.core) return TEXT::get(BUILTIN);
  return row.added ? TEXT::get(JOINED) : String();
}

void name(Whole at, const Row &row) {
  const String base = item(IDS::PROGRAMS, at), note = noted(row);
  const Float room = GET::breadth().list - RIM - (note.empty() ? 0 : NOTE);
  const String label = base + IDS::NAMED;
  GUI::set(
    document, label.c_str(),
    GUI::Text{LAUNCHER::GET::fitted(document, label, row.name, room)});
  lean(document, base + IDS::NOTED, note);
}
}  // namespace
}  // namespace LAUNCHER::ADVANCED

auto LAUNCHER::ADVANCED::GET::breadth() -> const Breadth & {
  return SETTINGS::GET::narrow() ? SLIM : WIDE;
}

void LAUNCHER::ADVANCED::list() {
  GUI::set(document, IDS::PROGRAMS, GUI::Rows{rows.size()});
  keep();
  const Whole first = GUI::GET::first(document, IDS::PROGRAMS);
  const Whole window = GUI::GET::window(document, IDS::PROGRAMS);
  for (Whole at = 0; at < window && first + at < rows.size(); at += 1)
    name(at, rows[first + at]);
}
