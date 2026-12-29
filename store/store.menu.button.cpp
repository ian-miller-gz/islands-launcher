// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "store.menu.internal.hpp"

namespace LAUNCHER::STORE::OFFER {
namespace {
template <Act ACT>
void deal(const String &leaf) {
  press(leaf, ACT);
}

struct Deal {
  Act act;
  void (*run)(const String &leaf);
};

constexpr Deal DEALS[] = {
  {Act::INSTALL, deal<Act::INSTALL>},
  {Act::UPDATE, deal<Act::UPDATE>},
  {Act::CANCEL, deal<Act::CANCEL>},
  {Act::RETRY, deal<Act::RETRY>}};
}  // namespace
}  // namespace LAUNCHER::STORE::OFFER

void LAUNCHER::STORE::OFFER::dealing(
  const String &leaf, Vector<MENU::Act> &acts) {
  const Verdict verdict = GET::verdict(leaf);
  const Act usual = leaf == LINE::ITEM ? Act::UPDATE : Act::INSTALL;
  const Act act = verdict.act == Act::NONE ? usual : verdict.act;
  for (const Deal &each : DEALS) {
    if (each.act != act) continue;
    acts.push_back(
      {.text = GET::said(act),
       .bar = verdict.live ? String() : verdict.text,
       .run = each.run});
  }
}
