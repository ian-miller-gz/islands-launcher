// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::SETUP {
namespace {
namespace IDS = LAUNCHER::SETTINGS::IDS;
using LAUNCHER::SETTINGS::document;

constexpr Float EDGE = 24, GAP = 8;

void mark(Whole box, Flag on) {
  GUI::set(
    document, cell(IDS::BOXMARK, box).c_str(),
    GUI::Style{on ? STYLES::BAR : STYLES::RIM});
}

void name(Whole box, const Control &control) {
  const String name = cell(IDS::BOXNAME, box), note = cell(IDS::BOXNOTE, box);
  const Float room = GUI::GET::position(document, note.c_str()).x -
                     GUI::GET::position(document, name.c_str()).x - GAP;
  GUI::set(
    document, name.c_str(),
    GUI::Text{LAUNCHER::GET::fitted(document, name, control.label, room)});
  GUI::set(
    document, name.c_str(),
    GUI::Style{control.ready ? STYLES::INK : STYLES::MUTED});
}

void note(Whole box, const Control &control) {
  const String id = cell(IDS::BOXNOTE, box);
  const Float room = SETTINGS::GET::room().width - EDGE -
                     GUI::GET::position(document, IDS::PART).x -
                     GUI::GET::position(document, id.c_str()).x;
  const String text =
    control.ready ? control.summary : TEXT::get(TEXT::BARRED::UNBUILT);
  show(document, id, !control.ready || !SETTINGS::GET::narrow());
  GUI::set(
    document, id.c_str(),
    GUI::Text{LAUNCHER::GET::fitted(document, id, text, room)});
}
}  // namespace
}  // namespace LAUNCHER::SETUP

void LAUNCHER::SETUP::refresh() {
  const Vector<Control> &own = controls(ADVANCED::chosen);
  for (Whole box = 0; box < BOXES; box += 1) {
    show(document, cell(IDS::BOX, box), box < own.size());
    if (box >= own.size()) continue;
    mark(box, own[box].on);
    name(box, own[box]);
    note(box, own[box]);
  }
}
