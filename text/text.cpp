// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <logger.hpp>
#include <set>

#include "../cartridge.hpp"
#include "text.internal.hpp"

namespace LAUNCHER::TEXT {
namespace {
constexpr Char COMMENT = '#';
constexpr Char RETURN = '\r';

std::set<String> logged;

void complain(const String &complaint) {
  if (logged.insert(complaint).second) LOGGER::get(CATEGORY).error(complaint);
}

auto read(IO::STREAMS::Input &in, String &line) -> Flag {
  if (!std::getline(in, line)) return false;
  if (line.ends_with(RETURN)) line.pop_back();
  return true;
}
}  // namespace
}  // namespace LAUNCHER::TEXT

auto LAUNCHER::TEXT::open(STRING::Hot assets) -> Status {
  catalogue = {};
  logged.clear();
  const String path = String(assets) + FILE;
  IO::STREAMS::Input in(path);
  if (!in) return complain(path + " cannot be read."), 1;
  String line;
  for (Whole number = 1; read(in, line); number += 1)
    if (!line.empty() && line.front() != COMMENT) enter(line, number);
  return 0;
}

auto LAUNCHER::TEXT::get(const String &key) -> String {
  const auto found = catalogue.entries.find(key);
  if (found != catalogue.entries.end()) return found->second.text;
  complain(std::format("{} has no text.", key));
  return key;
}

auto LAUNCHER::TEXT::fill(const String &key, const Vector<String> &parts)
  -> String {
  const String text = get(key);
  if (!GET::held(key)) return text;
  String filled;
  Whole from = 0, used = 0;
  for (auto at = text.find(BLANK); at != String::npos && used < parts.size();
       at = text.find(BLANK, from)) {
    filled += text.substr(from, at - from) + parts[used];
    from = at + String(BLANK).size();
    used += 1;
  }
  if (used < parts.size()) complain(std::format("{} has too few blanks.", key));
  if (text.find(BLANK, from) != String::npos)
    complain(std::format("{} has a blank that nothing fills.", key));
  return filled + text.substr(from);
}

auto LAUNCHER::TEXT::shown(const String &state) -> String {
  return GET::held(state) ? get(state) : state;
}

void LAUNCHER::TEXT::lay(GUI::Handle document, std::span<const Label> labels) {
  for (const Label &label : labels)
    GUI::set(document, label.node, GUI::Text{get(label.text)});
}

auto LAUNCHER::TEXT::GET::held(const String &key) -> Flag {
  return catalogue.entries.contains(key);
}

auto LAUNCHER::TEXT::GET::kind(const String &key) -> Kind {
  const auto found = catalogue.entries.find(key);
  return found == catalogue.entries.end() ? Kind::NONE : found->second.kind;
}

auto LAUNCHER::TEXT::GET::keys(Kind kind) -> Vector<String> {
  Vector<String> chosen;
  std::ranges::copy_if(
    catalogue.keys, std::back_inserter(chosen), [kind](const String &key) {
      return kind == Kind::NONE || GET::kind(key) == kind;
    });
  return chosen;
}
