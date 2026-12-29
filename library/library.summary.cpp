// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <sstream>

#include "../cartridge.hpp"

namespace LAUNCHER::LIBRARY::SUMMARY {
namespace {
constexpr Whole COLUMNS = 60, LINES = 2;
constexpr Char SPACE = ' ';

auto columns() -> Whole {
  const Float step = LAUNCHER::GET::advance(document, IDS::SUMMARY);
  const Float room = GET::room().width - SIDE * 2;
  if (step <= 0 || room <= 0) return COLUMNS;
  return std::min(static_cast<Whole>(room / step), COLUMNS);
}

auto folded(const String &text, Whole wide) -> Vector<String> {
  Vector<String> lines;
  std::istringstream from(LAUNCHER::GET::plain(text));
  for (String part; from >> part;) {
    const Flag fits =
      !lines.empty() && lines.back().size() + 1 + part.size() <= wide;
    if (fits || lines.size() == LINES)
      lines.back() += SPACE + part;
    else
      lines.push_back(part);
  }
  for (String &line : lines) line = LAUNCHER::GET::shortened(line, wide);
  return lines;
}
}  // namespace
}  // namespace LAUNCHER::LIBRARY::SUMMARY

auto LAUNCHER::LIBRARY::SUMMARY::write(const Entry &entry) -> Whole {
  const Whole wide = columns();
  String text;
  const Vector<String> lines = folded(entry.summary, wide);
  for (const String &line : lines)
    text += (text.empty() ? String() : String(1, SPACE)) + line;
  GUI::set(document, IDS::SUMMARY, GUI::Wrap{wide});
  GUI::set(document, IDS::SUMMARY, GUI::Text{text});
  return lines.size();
}
