// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "known.internal.hpp"

using LAUNCHER::STORE::Offer;

namespace LAUNCHER::KNOWN {
namespace {
constexpr STRING::Hot BASE = "known.";
constexpr STRING::Hot CHECKED = "checked", ISLANDS = "islands";
constexpr STRING::Hot CALLED = ".name", RELEASED = ".release";
constexpr STRING::Hot NEEDED = ".islands", STATED = ".state";
constexpr STRING::Hot OURS[] = {CALLED, RELEASED, NEEDED, STATED};

struct Named {
  STRING::Hot value, key;
};

constexpr Named STATES[] = {
  {"elsewhere", STORE::ELSEWHERE}, {"refused", STORE::REFUSED}};

struct Line {
  String key, value;
};

auto kept(const String &key) -> String { return KEPT::GET::value(BASE + key); }

auto stated(const Offer &offer) -> String {
  for (const Named &named : STATES)
    if (offer.state.key == named.key) return named.value;
  return {};
}

void recall(Offer &offer) {
  const String state = kept(offer.leaf + STATED);
  offer.name = kept(offer.leaf + CALLED);
  if (offer.name.empty() && state.empty()) return;
  offer.release = kept(offer.leaf + RELEASED);
  offer.engine = kept(offer.leaf + NEEDED);
  offer.line = STORE::GET::branch(offer);
  offer.state = {};
  for (const Named &named : STATES)
    if (state == named.value) offer.state = {named.key};
}

void add(const Offer &offer, Vector<Line> &lines) {
  const String base = BASE + offer.leaf, state = stated(offer);
  if (offer.name.empty() && state.empty()) return;
  lines.push_back({base + CALLED, offer.name});
  lines.push_back({base + RELEASED, offer.release});
  lines.push_back({base + NEEDED, offer.engine});
  lines.push_back({base + STATED, state});
}

auto stale(const Vector<Line> &lines, const String &key) -> Flag {
  const auto ours = [&](STRING::Hot tail) { return key.ends_with(tail); };
  return std::ranges::any_of(OURS, ours) &&
         !std::ranges::contains(lines, key, &Line::key);
}
}  // namespace
}  // namespace LAUNCHER::KNOWN

void LAUNCHER::KNOWN::read() {
  STORE::load();
  for (Offer &offer : STORE::offers) recall(offer);
  Moment moment;
  checked = kept(CHECKED);
  if (!parsed(checked, moment)) checked.clear();
  LINE::recall(kept(ISLANDS));
  STORE::settle();
}

void LAUNCHER::KNOWN::keep() {
  if (GET::asking()) return;
  Vector<Line> lines = {
    {String(BASE) + CHECKED, checked},
    {String(BASE) + ISLANDS, LINE::GET::wanted()}};
  for (const Offer &offer : STORE::offers) add(offer, lines);
  for (const String &key : KEPT::GET::keys(BASE))
    if (stale(lines, key)) KEPT::drop(key);
  for (const Line &line : lines) KEPT::set(line.key, line.value);
}
