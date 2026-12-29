// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <logger.hpp>

#include "../cartridge.hpp"
#include "text.internal.hpp"

namespace LAUNCHER::TEXT {
namespace {
constexpr STRING::Hot LETTERS = "abcdefghijklmnopqrstuvwxyz0123456789.";
constexpr Char SPACE = ' ';

struct Named {
  STRING::Hot name;
  Kind kind;
};

constexpr Named KINDS[] = {
  {"name", Kind::NAME},     {"tooltip", Kind::TOOLTIP},
  {"notice", Kind::NOTICE}, {"question", Kind::QUESTION},
  {"row", Kind::ROW},       {"key", Kind::KEY}};

struct Field {
  String first, rest;
};

auto cut(const String &text) -> Field {
  const auto at = text.find(SPACE);
  if (at == String::npos) return {.first = text};
  return {.first = text.substr(0, at), .rest = text.substr(at + 1)};
}

auto kinded(const String &name) -> Kind {
  for (const Named &named : KINDS)
    if (name == named.name) return named.kind;
  return Kind::NONE;
}

auto formed(const String &key, const Entry &entry) -> Flag {
  return !key.empty() && key.find_first_not_of(LETTERS) == String::npos &&
         entry.kind != Kind::NONE && !entry.text.empty() &&
         entry.text.front() != SPACE;
}

void refuse(STRING::Hot complaint, Whole number) {
  LOGGER::get(CATEGORY).error(
    std::format("{}: line {} {}", FILE, number, complaint));
}
}  // namespace
}  // namespace LAUNCHER::TEXT

void LAUNCHER::TEXT::enter(const String &line, Whole number) {
  const Field key = cut(line), kind = cut(key.rest);
  const Entry entry = {.kind = kinded(kind.first), .text = kind.rest};
  if (!formed(key.first, entry))
    return refuse("is not of the form <key> <kind> <text>.", number);
  if (!catalogue.entries.emplace(key.first, entry).second)
    return refuse("has a key that stands above.", number);
  catalogue.keys.push_back(key.first);
}
