// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::STORE::SEATS {
namespace {
constexpr Float SINGLE = 22, DOUBLE = 12;
constexpr Whole FOLDS = 2;

struct Door {
  Act act;
  STRING::Hot key, style;
};

constexpr Door DOORS[] = {
  {Act::INSTALL, "store.act.install", STYLES::CALL},
  {Act::UPDATE, "store.act.update", STYLES::CALL},
  {Act::CANCEL, "store.act.cancel", STYLES::PLACE},
  {Act::RETRY, "store.act.retry", STYLES::CALL},
  {Act::UNINSTALL, "store.act.uninstall", STYLES::PLACE}};

void stand(const Seats &seats, const String &id, const Verdict &verdict) {
  const Float step = LAUNCHER::GET::advance(document, id);
  const Whole columns = step > 0 ? static_cast<Whole>(seats.reach / step) : 0;
  const Vector<String> lines =
    LAUNCHER::GET::folded(verdict.text, columns, FOLDS);
  String text;
  for (const String &line : lines) text += (text.empty() ? "" : " ") + line;
  const Float y = lines.size() == FOLDS ? DOUBLE : SINGLE;
  GUI::set(document, id.c_str(), GUI::Style{verdict.style});
  GUI::set(document, id.c_str(), GUI::Wrap{columns});
  GUI::set(document, id.c_str(), GUI::Text{text});
  GUI::set(
    document, id.c_str(), GUI::Position{.x = seats.state, .y = y - seats.rise});
}

void measure(const String &id, Float share) {
  show(document, id, share >= 0);
  if (share >= 0) GUI::set(document, id.c_str(), GUI::Fraction{share});
}
}  // namespace
}  // namespace LAUNCHER::STORE::SEATS

auto LAUNCHER::STORE::GET::said(Act act) -> String {
  for (const SEATS::Door &door : SEATS::DOORS)
    if (door.act == act) return TEXT::get(door.key);
  return {};
}

void LAUNCHER::STORE::SEATS::tell(
  const Seats &seats, Whole at, const String &leaf) {
  const Verdict verdict = GET::verdict(leaf);
  watch(leaf, verdict.act);
  stand(seats, cell(IDS::STATE, at), verdict);
  measure(cell(IDS::GAUGE, at), QUEUE::GET::share(leaf));
  const String id = cell(IDS::ACT, at);
  show(document, id, verdict.act != Act::NONE);
  for (const Door &door : DOORS) {
    if (door.act != verdict.act) continue;
    const STRING::Hot style = verdict.live ? door.style : STYLES::STILL;
    GUI::set(document, id.c_str(), GUI::Text{TEXT::get(door.key)});
    GUI::set(document, id.c_str(), GUI::Style{style});
  }
}
