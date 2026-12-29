// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <charconv>
#include <cmath>
#include <format>

#include "../cartridge.hpp"

namespace LAUNCHER::COMMANDS {
namespace {
constexpr STRING::Hot USAGE = "usage: ground light|dark|rest|<seconds>";

struct Named {
  STRING::Hot name;
  IDLE::Moment moment;
};

constexpr Named NAMED[] = {
  {"light", IDLE::Moment::LIGHTEST},
  {"dark", IDLE::Moment::DARKEST},
  {"rest", IDLE::Moment::RUNNING}};

auto read(const String &text, Float &seconds) -> Flag {
  const auto *const end = text.data() + text.size();
  const auto [stopped, slip] = std::from_chars(text.data(), end, seconds);
  return slip == std::errc() && stopped == end && std::isfinite(seconds);
}

void ground(SHELL::Session &session) {
  if (session.arguments.size() != 2) return session.print(USAGE);
  const String &asked = session.arguments[1];
  const auto found = std::ranges::find(NAMED, asked, &Named::name);
  Float seconds = 0;
  if (found != std::end(NAMED))
    IDLE::hold(found->moment);
  else if (read(asked, seconds))
    IDLE::hold(IDLE::Moment::HELD, seconds);
  else
    return session.print(USAGE);
  session.print(std::format("ground {} {}", asked, IDLE::GET::moment()));
}
}  // namespace
}  // namespace LAUNCHER::COMMANDS

auto LAUNCHER::COMMANDS::GET::ground() -> const Vector<SHELL::Command> & {
  static const Vector<SHELL::Command> table = {
    {"ground", "",
     COMMANDS::ground}};
  return table;
}
