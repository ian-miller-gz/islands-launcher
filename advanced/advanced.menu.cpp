// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "advanced.internal.hpp"

namespace LAUNCHER::ADVANCED::MENU {
namespace {
namespace IDS = LAUNCHER::SETTINGS::IDS;
using LAUNCHER::SETTINGS::document;

constexpr STRING::Hot OWN = "advanced.line", FOLLOWS = "advanced.follow";
constexpr Float PITCH = 34, RIM = 4, EDGE = 12;

auto called(const String &line) -> String {
  return line.empty() ? TEXT::get(FOLLOWS) : LINE::GET::called(line);
}

void write(const String &id, const String &text) {
  const Float room = GUI::GET::extent(document, id.c_str()).w - EDGE;
  GUI::set(
    document, id.c_str(),
    GUI::Text{LAUNCHER::GET::fitted(document, id, text, room)});
}

}  // namespace
}  // namespace LAUNCHER::ADVANCED::MENU

auto LAUNCHER::ADVANCED::MENU::offered(const Row &row) -> Vector<String> {
  Vector<String> lines = LINE::GET::lines(row.leaf);
  if (!row.core) lines.insert(lines.begin(), String());
  return lines;
}

auto LAUNCHER::ADVANCED::MENU::present(const Row &row) -> Whole {
  const Vector<String> lines = offered(row);
  const auto found = std::ranges::find(lines, LINE::GET::chosen(row.leaf));
  return found == lines.end() ? 0 : static_cast<Whole>(found - lines.begin());
}

void LAUNCHER::ADVANCED::MENU::name(const Row &row) {
  write(IDS::LINE, TEXT::fill(OWN, called(LINE::GET::chosen(row.leaf))));
}

void LAUNCHER::ADVANCED::MENU::entries(const Row &row) {
  const Vector<String> lines = offered(row);
  const Whole now = present(row);
  for (Whole at = 0; at < ENTRIES; at += 1) {
    const String id = cell(IDS::LINE, at);
    show(document, id, at < lines.size());
    if (at >= lines.size()) continue;
    write(id, called(lines[at]));
    GUI::set(
      document, id.c_str(),
      GUI::Style{at == now ? STYLES::SELECTED : STYLES::ENTRY});
  }
  auto extent = GUI::GET::extent(document, IDS::LINES);
  extent.h = RIM + PITCH * static_cast<Float>(lines.size());
  GUI::set(document, IDS::LINES, extent);
}
