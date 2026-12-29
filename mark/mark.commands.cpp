// SPDX-License-Identifier: AGPL-3.0-or-later
#include <charconv>
#include <cmath>
#include <format>

#include "../cartridge.hpp"
#include "mark.internal.hpp"

namespace LAUNCHER::MARK {
namespace {
constexpr STRING::Hot USAGE = "usage: mark [<pixels>|rest|table]";
constexpr STRING::Hot REST = "rest", TABLE = "table";
constexpr Float MOST = 255;

auto told(const Beams &beams) -> String {
  String line = String(BEAMS) + ":";
  for (const Slider &slider : SLIDERS)
    line += std::visit(
      [&](auto place) {
        return std::format(" {}={}", slider.name, beams.*place);
      },
      slider.place);
  return line;
}

auto digits(Float part) -> Whole {
  return static_cast<Whole>(std::lround(part * MOST));
}

auto told(STRING::Hot theme, const Inks &inks) -> String {
  String line = String(theme) + ":";
  for (const Tint &tint : TINTS) {
    const GFX::Color color = inks.*tint.place;
    line += std::format(
      " {}={:02x}{:02x}{:02x}", tint.name, digits(color.r), digits(color.g),
      digits(color.b));
  }
  return line;
}

void table(SHELL::Session &session) {
  const Table &read = GET::table();
  session.print(told(read.beams));
  session.print(told(LIGHT, read.light));
  session.print(told(DARK, read.dark));
  String line = "sides:";
  for (const Whole side : sides()) line += std::format(" {}", side);
  session.print(line);
}

void stood(SHELL::Session &session) {
  const Stand stand = crested();
  if (stand.picture == nullptr) return session.print("mark none");
  const Box &drawn = stand.picture->drawn;
  session.print(
    std::format(
      "mark {} field {} corner {},{} drawn {},{} {}x{}", stand.picture->side,
      stand.field, stand.corner.x, stand.corner.y, stand.corner.x + drawn.x,
      stand.corner.y + drawn.y, drawn.w, drawn.h));
}

void answer(SHELL::Session &session) {
  const auto &given = session.arguments;
  if (given.size() == 1) return stood(session);
  if (given.size() != 2) return session.print(USAGE);
  if (given[1] == TABLE) return table(session);
  Float pixels = 0;
  const auto *const end = given[1].data() + given[1].size();
  const auto [stopped, slip] = std::from_chars(given[1].data(), end, pixels);
  const Flag whole = slip == std::errc() && stopped == end;
  if (given[1] != REST && !(whole && std::isfinite(pixels) && pixels > 0))
    return session.print(USAGE);
  asked = pixels;
  stood(session);
}
}  // namespace
}  // namespace LAUNCHER::MARK

auto LAUNCHER::MARK::GET::commands() -> const Vector<SHELL::Command> & {
  static const Vector<SHELL::Command> commands = {
    {"mark", "",
     answer}};
  return commands;
}
