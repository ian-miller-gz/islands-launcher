// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER {
namespace {
constexpr Char SPACE = ' ';
}  // namespace
}  // namespace LAUNCHER

auto LAUNCHER::GET::columns(
  GUI::Handle document, const String &label, Float room) -> Whole {
  const Float step = advance(document, label);
  if (step <= 0) return String::npos;
  return room > 0 ? static_cast<Whole>(room / step) : 0;
}

auto LAUNCHER::GET::folded(const String &text, Whole columns, Whole most)
  -> Vector<String> {
  if (!columns || most == 0) return {plain(text)};
  Vector<String> lines;
  for (const String &part : STRING::split(plain(text), SPACE)) {
    if (part.empty()) continue;
    const Flag fits =
      !lines.empty() && lines.back().size() + 1 + part.size() <= columns;
    if (fits || lines.size() == most)
      lines.back() += SPACE + part;
    else
      lines.push_back(part);
  }
  for (String &line : lines) line = shortened(line, columns);
  return lines;
}
