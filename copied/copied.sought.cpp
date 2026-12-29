// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cctype>

#include "../cartridge.hpp"
#include "copied.internal.hpp"

namespace LAUNCHER::COPIED {
namespace {
constexpr STRING::Hot JOINING = "._-";
constexpr STRING::Hot QUOTES = "\xe2\x80";
constexpr Whole PLAIN = 0x80, SIGNS = 0xc2;

auto parts(Char letter) -> Flag { return String(PARTING).contains(letter); }

auto same(Char one, Char other, Flag folded) -> Flag {
  if (one == other) return true;
  return folded && std::tolower(LAUNCHER::GET::octet(one)) ==
                     std::tolower(LAUNCHER::GET::octet(other));
}

auto lettered(const String &text, Whole at) -> Flag {
  const Whole letter = LAUNCHER::GET::octet(text[at]);
  if (letter < PLAIN) return std::isalnum(letter) != 0;
  return letter != SIGNS && !text.substr(at, 2).starts_with(QUOTES);
}

auto goes(const String &text, Whole at) -> Flag {
  at = text.find_first_not_of(JOINING, at);
  return at != String::npos && lettered(text, at);
}

auto passed(const String &text, Whole at) -> Whole {
  return std::min(text.find_first_not_of(PARTING, at), text.size());
}
}  // namespace
}  // namespace LAUNCHER::COPIED

auto LAUNCHER::COPIED::joined(const String &text, Whole at) -> Flag {
  if (at == 0) return false;
  Whole last = text.find_last_not_of(PARTING, at - 1);
  if (last == String::npos) return false;
  while (last > 0 && (text[last] & MARKED) == TAILED) last -= 1;
  return String(JOINING).contains(text[last]) || lettered(text, last);
}

auto LAUNCHER::COPIED::reached(
  const String &text, Whole at, const Sought &sought) -> Whole {
  const String &run = sought.run;
  for (Whole of = 0; of < run.size();) {
    const Flag part = parts(run[of]);
    if (at == text.size()) return 0;
    if (part ? !parts(text[at]) : !same(text[at], run[of], sought.folded))
      return 0;
    at = part && of > 0 ? passed(text, at) : at + 1;
    of = part ? passed(run, of) : of + 1;
  }
  return goes(text, at) ? 0 : at;
}
