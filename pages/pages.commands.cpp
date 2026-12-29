// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "pages.internal.hpp"

namespace LAUNCHER::PAGES {
namespace {
constexpr STRING::Hot ON = "on";
constexpr STRING::Hot USAGE =
  "usage: pages [open <page> [<subject>] | ring <page> on|off | veil on|off | "
  "ask]";
constexpr STRING::Hot KEPT = "kept", TAKEN = "taken";
constexpr Whole VERB = 1, FIRST = 2, SECOND = 3;

auto given(const SHELL::Session &session, Whole at) -> String {
  return at < session.arguments.size() ? session.arguments[at] : String();
}

void turn(SHELL::Session &session) {
  const String name = given(session, FIRST);
  if (open(name.c_str(), given(session, SECOND)) != 0)
    session.print("refused: " + name);
}

void round(SHELL::Session &session) {
  const Page *page = GET::page(given(session, FIRST));
  if (page == nullptr) return session.print("refused");
  ring(page->name, given(session, SECOND) == ON);
}

void cover(SHELL::Session &session) { veil(given(session, FIRST) == ON); }

void sample(SHELL::Session &session) {
  const CARDS::Question question = {
    .title = TEXT::get("card.sample"),
    .line = TEXT::get("card.sample.line"),
    .act = TEXT::get("card.sample.act"),
    .keep = TEXT::get("card.sample.keep"),
    .taken = [](const String &) { answered = TAKEN; }};
  if (CARDS::ask(question) != 0) return session.print("refused");
  answered = KEPT;
}

struct Verb {
  STRING::Hot name;
  void (*run)(SHELL::Session &session);
};

constexpr Verb VERBS[] = {
  {"", state},
  {"open", turn},
  {"ring", round},
  {"veil", cover},
  {"ask", sample}};

void answer(SHELL::Session &session) {
  const auto found =
    std::ranges::find(VERBS, given(session, VERB), &Verb::name);
  if (found == std::end(VERBS)) return session.print(USAGE);
  found->run(session);
}
}  // namespace
}  // namespace LAUNCHER::PAGES

auto LAUNCHER::PAGES::GET::commands() -> const Vector<SHELL::Command> & {
  static const Vector<SHELL::Command> table = {
    {"pages", "", answer}};
  return table;
}
