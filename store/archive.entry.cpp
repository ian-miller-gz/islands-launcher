// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "archive.internal.hpp"

namespace LAUNCHER::STORE::ARCHIVE {
namespace {
constexpr Whole LOCAL = 0x04034b50, CENTRAL = 0x02014b50;
constexpr Whole SIGNED = 4, HEADER = 30;
constexpr Whole MARKS = 6, METHOD = 8, PACKED = 18, SIZE = 22;
constexpr Whole NAMED = 26, EXTRA = 28;
constexpr Whole STORED = 0, STREAMED = 1 << 3;
constexpr Whole EIGHT = 8, HALF = 16, PAIR = 2;
constexpr STRING::Hot FOREIGN = ":\\";
constexpr STRING::Hot PARENT = "..";

auto half(const String &bytes, Whole at) -> Whole {
  return LAUNCHER::GET::octet(bytes[at]) | LAUNCHER::GET::octet(bytes[at + 1])
                                             << EIGHT;
}

auto quad(const String &bytes, Whole at) -> Whole {
  return half(bytes, at) | half(bytes, at + PAIR) << HALF;
}

auto contained(const String &name) -> Flag {
  if (name.empty() || name.front() == SLASH) return false;
  if (name.find_first_of(FOREIGN) != String::npos) return false;
  return std::ranges::none_of(
    STRING::split(name, SLASH),
    [](const String &part) { return part == PARENT; });
}
}  // namespace
}  // namespace LAUNCHER::STORE::ARCHIVE

auto LAUNCHER::STORE::ARCHIVE::begins(const String &bytes, Whole at) -> Flag {
  return at + SIGNED <= bytes.size() && quad(bytes, at) != CENTRAL;
}

auto LAUNCHER::STORE::ARCHIVE::read(const String &bytes, Whole at, Entry &found)
  -> String {
  if (quad(bytes, at) != LOCAL || at + HEADER > bytes.size())
    return "malformed zip archive";
  const Whole named = half(bytes, at + NAMED),
              packed = quad(bytes, at + PACKED);
  found.size = quad(bytes, at + SIZE);
  found.data = at + HEADER + named + half(bytes, at + EXTRA);
  if (found.data + packed > bytes.size()) return "truncated zip archive";
  found.name = bytes.substr(at + HEADER, named);
  if (!contained(found.name)) return "zip entry outside seat: " + found.name;
  const Flag streamed = (half(bytes, at + MARKS) & STREAMED) != 0;
  if (half(bytes, at + METHOD) != STORED || streamed || packed != found.size)
    return "zip entry not stored: " + found.name;
  return {};
}
