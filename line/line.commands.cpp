// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../cartridge.hpp"

namespace LAUNCHER::LINE {
namespace {
void answer(SHELL::Session &session) {
  session.print(
    std::format(
      "held {} wanted {} share {:.3f}{}{}", GET::held(),
      GET::wanted().empty() ? "none" : GET::wanted(), GET::share(),
      GET::resumed() ? " resumed" : "", GET::stoppable() ? " stoppable" : ""));
}
}  // namespace
}  // namespace LAUNCHER::LINE

auto LAUNCHER::LINE::GET::commands() -> const Vector<SHELL::Command> & {
  static const Vector<SHELL::Command> table = {
    {"renewal", "", answer}};
  return table;
}
