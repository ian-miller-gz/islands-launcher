// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <logger.hpp>

#include "../cartridge.hpp"
#include "kept.internal.hpp"

namespace LAUNCHER::KEPT {
namespace {
constexpr STRING::Hot LETTERS =
  "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789.-_";
constexpr STRING::Hot BREAKS = "\r\n";
constexpr Char UNKNOWN = '?';

auto setting(const String &key) -> const Setting * {
  const auto found = std::ranges::find(GET::settings(), key, &Setting::key);
  return found == GET::settings().end() ? nullptr : &*found;
}

auto known(const String &key, const String &value) -> Flag {
  const Setting *own = setting(key);
  return own == nullptr || own->values.empty() ||
         std::ranges::find(own->values, value) != own->values.end();
}

auto refuse(String key) -> Status {
  for (Char &letter : key)
    if (!String(LETTERS).contains(letter)) letter = UNKNOWN;
  LOGGER::get(CATEGORY).error("Refused as it was set: \"%s\".", key.c_str());
  return 1;
}

void change(const Change &change) {
  const auto found = std::ranges::find(changes, change.key, &Change::key);
  if (found == changes.end())
    changes.push_back(change);
  else
    *found = change;
  lay(lines, change);
  refused = false;
}
}  // namespace
}  // namespace LAUNCHER::KEPT

auto LAUNCHER::KEPT::set(const String &key, const String &value) -> Status {
  const String text = STRING::trim(value);
  if (key.empty() || key.find_first_not_of(LETTERS) != String::npos)
    return refuse(key);
  if (text.find_first_of(BREAKS) != String::npos) return refuse(key);
  if (!text.empty() && !known(key, text)) return refuse(key);
  if (text.empty())
    drop(key);
  else
    change({.key = key, .value = text});
  return 0;
}

void LAUNCHER::KEPT::drop(const String &key) {
  if (placed(lines, key) != ISLANDS::SELECT::NONE) change({.key = key});
}

void LAUNCHER::KEPT::clear(const String &beginning) {
  if (beginning.empty()) return;
  for (const String &key : GET::keys(beginning)) drop(key);
}

auto LAUNCHER::KEPT::GET::value(const String &key) -> String {
  const Whole at = placed(lines, key);
  String own, value;
  if (at != ISLANDS::SELECT::NONE) pair(lines[at], own, value);
  return value;
}

auto LAUNCHER::KEPT::GET::absent(const String &key) -> Flag {
  const String found = value(key);
  return found.empty() || !known(key, found);
}

auto LAUNCHER::KEPT::GET::held(const String &key) -> String {
  if (!absent(key)) return value(key);
  const Setting *own = setting(key);
  return own == nullptr ? String() : String(own->standard);
}

auto LAUNCHER::KEPT::GET::on(const String &key) -> Flag {
  return held(key) == ON;
}

auto LAUNCHER::KEPT::GET::keys(const String &beginning) -> Vector<String> {
  Vector<String> found;
  String key, value;
  for (Whole at = 0; at < lines.size(); at += 1)
    if (pair(lines[at], key, value) && key.starts_with(beginning))
      if (placed(lines, key) == at) found.push_back(key);
  return found;
}
