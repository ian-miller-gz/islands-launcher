// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cctype>

#include "../cartridge.hpp"

using LAUNCHER::STORE::Offer;

namespace LAUNCHER::STORE {
namespace {
constexpr STRING::Hot NEEDS = "needs Islands ";
constexpr Char DOT = '.';
constexpr Whole PARTS = 3;

auto digits(const String &part) -> Flag {
  return !part.empty() && std::ranges::all_of(part, [](Char glyph) {
    return std::isdigit(LAUNCHER::GET::octet(glyph)) != 0;
  });
}

auto numbers(const String &text) -> Vector<Whole> {
  Vector<Whole> parts;
  for (const String &part : STRING::split(STRING::trim(text), DOT)) {
    if (!digits(part)) return {};
    parts.push_back(STRING::number<Whole>(part));
  }
  return parts.size() == PARTS ? parts : Vector<Whole>{};
}
}  // namespace
}  // namespace LAUNCHER::STORE

auto LAUNCHER::STORE::GET::stated(const Offer &offer) -> String {
  return offer.engine;
}

auto LAUNCHER::STORE::GET::above(const String &stated) -> Flag {
  return newer(stated, LINE::GET::held());
}

auto LAUNCHER::STORE::GET::beyond(Whole row) -> Flag {
  return above(offers[row].engine) && !LINE::GET::carried(offers[row].engine);
}

auto LAUNCHER::STORE::GET::newer(const String &one, const String &two) -> Flag {
  const Vector<Whole> first = numbers(one);
  const Vector<Whole> second = numbers(two);
  return !first.empty() && !second.empty() && first > second;
}

auto LAUNCHER::STORE::fitted(Offer &offer) -> Flag {
  if (!GET::above(GET::stated(offer))) return true;
  note(NEEDS + GET::stated(offer));
  return false;
}
