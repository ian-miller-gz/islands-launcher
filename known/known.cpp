// SPDX-License-Identifier: AGPL-3.0-or-later
#include <logger.hpp>

#include "../cartridge.hpp"
#include "known.internal.hpp"

using LAUNCHER::STORE::Offer;

namespace LAUNCHER::KNOWN {
namespace {
Flag begun = false, whole = false, broken = false;
Flag met = false, foreign = false;
Flag due = false, owed = false;
Float ended = -FRESH;

void quit(const String &error) {
  LOGGER::get(CATEGORY).warn("The store did not answer: %s", error.c_str());
  waiting.clear();
  broken = broken || whole;
  whole = false;
  ended = -FRESH;
  for (Offer &offer : STORE::offers)
    if (offer.state.key == STORE::REACHING && !offer.reaching)
      offer.state = {STORE::UNREACHED};
  STORE::claim();
}

void hear() {
  const Whole row = STORE::GET::listed(current->leaf);
  Offer &offer = STORE::offers[row];
  Answer answer = Answer::NONE;
  if (!heard(*current, offer, false, answer)) return;
  const String error = current->transfer->answer.error;
  current.reset();
  met = met || (answer == Answer::SERVED && !offer.linked);
  foreign = foreign || answer == Answer::FOREIGN;
  take(offer, answer, STORE::GET::scratch(offer));
  if (answer == Answer::NONE && !offer.linked) quit(error);
}

void next() {
  const Whole row = STORE::GET::listed(waiting.front());
  waiting.erase(waiting.begin());
  if (!STORE::GET::working(STORE::offers[row]))
    current = begin(STORE::offers[row], false);
}

void finish() {
  const Flag strange = foreign && !met;
  if (whole && !strange) {
    checked = written(now());
    ended = CLOCK::GET::elapsed();
  }
  if (whole) broken = strange;
  begun = whole = met = foreign = false;
  keep();
}
}  // namespace
}  // namespace LAUNCHER::KNOWN

void LAUNCHER::KNOWN::refresh(Flag forced) {
  const Flag all = forced || owed;
  const Flag fresh = CLOCK::GET::elapsed() - ended < FRESH;
  if (!all && (GET::asking() || fresh)) return;
  due = STORE::GET::fetching();
  owed = due && all;
  if (due) return;
  begun = whole = true;
  LINE::check();
  for (Offer &offer : STORE::offers)
    if (all || !STORE::GET::probed(offer)) enlist(offer);
}

void LAUNCHER::KNOWN::ask(const String &leaf) {
  const Whole row = STORE::GET::listed(leaf);
  if (row >= STORE::offers.size()) return;
  begun = true;
  enlist(STORE::offers[row]);
}

void LAUNCHER::KNOWN::poll() {
  if (due) refresh(false);
  if (current) hear();
  if (!current && !waiting.empty() && !STORE::GET::fetching()) next();
  if (begun && !GET::asking()) finish();
}

auto LAUNCHER::KNOWN::GET::asking() -> Flag {
  return current.has_value() || !waiting.empty();
}

auto LAUNCHER::KNOWN::GET::offline() -> Flag { return broken; }

auto LAUNCHER::KNOWN::GET::checked() -> const String & {
  return KNOWN::checked;
}
