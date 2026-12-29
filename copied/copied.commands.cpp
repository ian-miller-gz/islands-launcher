// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::COPIED {
namespace {
constexpr STRING::Hot USAGE =
  "usage: copied [keep | refuse | hide <home> <text>]";
constexpr STRING::Hot KEEP = "keep", REFUSE = "refuse", HIDE = "hide";
constexpr STRING::Hot BLANK = " ";
constexpr Whole VERB = 1, HOME = 2, TEXT = 3;

String kept;

void keep(const String &text) { kept = text; }

void refuse(const String &) {}

auto held() -> String { return kept; }

void turn(void (*to)(const String &)) {
  into = to;
  from = held;
}

auto rest(const Vector<String> &parts, Whole at) -> String {
  String text;
  for (; at < parts.size(); at += 1)
    text += (text.empty() ? "" : BLANK) + parts[at];
  return text;
}

void answer(SHELL::Session &session) {
  const Vector<String> &asked = session.arguments;
  if (asked.size() <= VERB) return session.print(kept);
  if (asked[VERB] == KEEP)
    turn(keep);
  else if (asked[VERB] == REFUSE)
    turn(refuse);
  else if (asked[VERB] == HIDE && asked.size() > TEXT)
    session.print(GET::hidden(rest(asked, TEXT), asked[HOME]));
  else
    session.print(USAGE);
}
}  // namespace
}  // namespace LAUNCHER::COPIED

auto LAUNCHER::COPIED::GET::commands() -> const Vector<SHELL::Command> & {
  static const Vector<SHELL::Command> table = {
    {"copied",
     "the log copied last, once it stays here (copied [keep | refuse | hide "
     "<home> <text>])",
     answer}};
  return table;
}
