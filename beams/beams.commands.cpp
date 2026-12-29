// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <charconv>
#include <cmath>
#include <format>

#include "../cartridge.hpp"
#include "beams.internal.hpp"

namespace LAUNCHER::BEAMS {
namespace {
constexpr STRING::Hot USAGE =
  "usage: beams [at <share> <seconds> [<w>x<h>] | hold <share> | "
  "play <seconds> | end]";
constexpr Char TIMES = 'x';
constexpr Whole VERB = 1, FIRST = 2, SECOND = 3, THIRD = 4;

struct Verb {
  STRING::Hot name;
  Whole least, most;
  auto (*run)(SHELL::Session &session) -> Flag;
};

auto read(const String &text, Float &value) -> Flag {
  const auto *const last = text.data() + text.size();
  const auto [stopped, slip] = std::from_chars(text.data(), last, value);
  return slip == std::errc() && stopped == last && std::isfinite(value) &&
         value >= 0;
}

auto read(const String &text, GUI::Extent &size) -> Flag {
  const auto parts = STRING::split(text, TIMES);
  return parts.size() == 2 && read(parts[0], size.w) &&
         read(parts[1], size.h) && size.w > 0 && size.h > 0;
}

auto at(SHELL::Session &session) -> Flag {
  const auto &given = session.arguments;
  Float seconds = 0;
  Moment asked = {.still = SETTINGS::GET::still()};
  GUI::Extent size = window();
  if (!read(given[FIRST], asked.share) || !read(given[SECOND], seconds))
    return false;
  if (given.size() > THIRD && !read(given[THIRD], size)) return false;
  const Whole count = MARK::GET::table().beams.count;
  asked.since.assign(GET::straight(asked.share, count), SLIDE);
  if (!asked.since.empty()) asked.since.back() = seconds;
  const Place place = GET::place(asked, size, unit());
  tell(session, asked.share, place);
  tell(session, areas(place, unit()));
  return true;
}

auto held(SHELL::Session &session) -> Flag {
  Float share = 0;
  const Flag good = read(session.arguments[FIRST], share) && share <= 1;
  if (good) hold(share);
  return good;
}

auto played(SHELL::Session &session) -> Flag {
  Float seconds = 0;
  const Flag good = read(session.arguments[FIRST], seconds) && seconds > 0;
  if (good) play(seconds);
  return good;
}

constexpr Verb VERBS[] = {
  {"", 1, 1, stand},
  {"at", 4, 5, at},
  {"hold", 3, 3, held},
  {"play", 3, 3, played},
  {"end", 2, 2, [](SHELL::Session &) { return end(), true; }}};

void answer(SHELL::Session &session) {
  const Whole count = session.arguments.size();
  const String asked = count > VERB ? session.arguments[VERB] : String();
  const auto found = std::ranges::find(VERBS, asked, &Verb::name);
  const Flag known =
    found != std::end(VERBS) && count >= found->least && count <= found->most;
  if (!known || !found->run(session)) session.print(USAGE);
}
}  // namespace
}  // namespace LAUNCHER::BEAMS

auto LAUNCHER::BEAMS::GET::commands() -> const Vector<SHELL::Command> & {
  static const Vector<SHELL::Command> table = {
    {"beams", "", answer}};
  return table;
}
