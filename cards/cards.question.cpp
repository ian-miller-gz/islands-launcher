// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "cards.internal.hpp"

namespace LAUNCHER::CARDS {
namespace {
constexpr Float EDGE = 12;
constexpr Whole LETTERS = 40;

Question asked;

void act() {
  const Question done = asked;
  drop();
  if (done.taken) done.taken(done.subject);
}

constexpr Click CLICKS[] = {{IDS::KEEP, drop}, {IDS::ACT, act}};

void face(STRING::Hot button, const String &text) {
  const Float room = GUI::GET::extent(document, button).w - EDGE * 2;
  GUI::set(
    document, button,
    GUI::Text{LAUNCHER::GET::fitted(document, button, text, room)});
}
}  // namespace
}  // namespace LAUNCHER::CARDS

auto LAUNCHER::CARDS::titled(
  const String &key, const String &name, const Vector<String> &rest) -> String {
  Vector<String> parts = {String()};
  parts.insert(parts.end(), rest.begin(), rest.end());
  const Whole taken = TEXT::fill(key, parts).size();
  parts.front() =
    LAUNCHER::GET::shortened(name, LETTERS > taken ? LETTERS - taken : 1);
  return TEXT::fill(key, parts);
}

auto LAUNCHER::CARDS::ask(const Question &question) -> Status {
  if (show(IDS::QUESTION, true) != 0) return 1;
  asked = question;
  return 0;
}

auto LAUNCHER::CARDS::QUESTIONS::click(const String &id) -> Flag {
  return pressed(CLICKS, id);
}

void LAUNCHER::CARDS::QUESTIONS::refresh() {
  if (GET::card() != IDS::QUESTION) return;
  if (asked.stands && !asked.stands(asked.subject)) return drop();
  GUI::set(document, IDS::TITLE, GUI::Text{LAUNCHER::GET::plain(asked.title)});
  GUI::set(document, IDS::LINE, GUI::Text{LAUNCHER::GET::plain(asked.line)});
  face(IDS::ACT, asked.act);
  face(IDS::KEEP, asked.keep);
}
