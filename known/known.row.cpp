// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "known.internal.hpp"

using LAUNCHER::STORE::Offer;

namespace LAUNCHER::KNOWN {
namespace {
void leave() {
  if (current) current->transfer->watch.stopped = true;
  current.reset();
}

void forget(Offer &offer) {
  offer.name.clear();
  offer.release.clear();
  offer.engine.clear();
  offer.tip.clear();
  offer.state = {STORE::UNREACHED};
  offer.line = STORE::GET::branch(offer);
}

auto parked(const Offer &offer) -> Flag {
  const QUEUE::Item *item = QUEUE::GET::item(offer.leaf);
  if (item == nullptr || item->state != QUEUE::State::PARKED) return false;
  if (offer.line == STORE::GET::branch(offer)) return true;
  QUEUE::cancel(offer.leaf);
  return false;
}
}  // namespace
}  // namespace LAUNCHER::KNOWN

void LAUNCHER::KNOWN::enlist(Offer &offer) {
  if (STORE::GET::working(offer) || parked(offer)) return;
  if (offer.line != STORE::GET::branch(offer)) forget(offer);
  if (offer.state.key == STORE::UNREACHED) offer.state = {STORE::REACHING};
  if (current && current->leaf == offer.leaf) leave();
  std::erase(waiting, offer.leaf);
  offer.reaching = STORE::GET::probed(offer);
  if (!offer.reaching) waiting.push_back(offer.leaf);
}

void LAUNCHER::KNOWN::drop(const String &leaf) {
  if (current && current->leaf == leaf) leave();
  std::erase(waiting, leaf);
}

void LAUNCHER::KNOWN::take(Offer &offer, Answer answer, const String &folder) {
  if (answer == Answer::SERVED)
    STORE::verify(offer, folder);
  else if (offer.state.key == STORE::REACHING)
    offer.state = {STORE::UNREACHED};
  STORE::claim();
}
