// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cctype>

#include "../cartridge.hpp"
#include "copied.internal.hpp"

namespace LAUNCHER::COPIED {
namespace {
constexpr STRING::Hot HOME = "~", USER = "user";

auto marks(const Sought &sought) -> String {
  if (sought.inner) return PARTING;
  const Whole first = LAUNCHER::GET::octet(sought.run.front());
  if (!sought.folded) return String(1, sought.run.front());
  return {
    static_cast<Char>(std::tolower(first)),
    static_cast<Char>(std::toupper(first))};
}

auto swapped(const String &text, const Sought &sought) -> String {
  const String first = marks(sought);
  String clean;
  Whole from = 0, at = text.find_first_of(first);
  while (at != String::npos) {
    const Whole start = sought.inner ? at + 1 : at;
    const Flag inside = !sought.inner && joined(text, start);
    const Whole past = inside ? 0 : reached(text, start, sought);
    if (past > 0) {
      clean.append(text, from, start - from) += sought.shown;
      from = past;
    }
    at = text.find_first_of(first, past > 0 ? past : at + 1);
  }
  return clean.append(text, from);
}
}  // namespace
}  // namespace LAUNCHER::COPIED

auto LAUNCHER::COPIED::GET::hidden(const String &text, const String &home)
  -> String {
  const Whole last = home.find_last_not_of(PARTING);
  const String run = home.substr(0, last + 1);
  const Whole part = run.find_last_of(PARTING);
  if (part == String::npos) return text;
  const Flag folded = driven(home);
  return hidden(
    swapped(text, {.run = run, .shown = HOME, .folded = folded}),
    run.substr(part + 1), folded);
}

auto LAUNCHER::COPIED::GET::hidden(
  const String &text, const String &account, Flag folded) -> String {
  if (account.empty()) return text;
  return swapped(
    text, {.run = account, .shown = USER, .folded = folded, .inner = true});
}
