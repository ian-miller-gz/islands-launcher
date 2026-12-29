// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cctype>

#include "../cartridge.hpp"

namespace LAUNCHER::STORE {
namespace {
constexpr STRING::Hot JOINTS = "-_.", PIECE = ".part.";
constexpr Char DOT = '.';
constexpr STRING::Hot OWN[] = {BACK::SWAP, BACK::KEEPS, KNOWN::SCRATCH};

auto folded(const String &leaf) -> String {
  String low = leaf;
  for (Char &letter : low)
    letter = static_cast<Char>(std::tolower(LAUNCHER::GET::octet(letter)));
  return low;
}

auto plain(Char letter) -> Flag {
  return std::isalnum(LAUNCHER::GET::octet(letter)) != 0 ||
         String(JOINTS).contains(letter);
}
}  // namespace
}  // namespace LAUNCHER::STORE

auto LAUNCHER::STORE::GET::alike(const String &one, const String &other)
  -> Flag {
  return folded(one) == folded(other);
}

auto LAUNCHER::STORE::GET::seatable(const String &leaf) -> Flag {
  if (leaf.empty() || leaf.front() == DOT || leaf.back() == DOT) return false;
  if (!std::ranges::all_of(leaf, plain) || folded(leaf).contains(PIECE))
    return false;
  return std::ranges::none_of(
    OWN, [&](STRING::Hot name) { return alike(leaf, name); });
}
