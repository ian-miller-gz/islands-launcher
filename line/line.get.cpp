// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

using LAUNCHER::LINE::Choice;

namespace LAUNCHER::LINE {
namespace {
struct Called {
  STRING::Hot line, key;
};

constexpr STRING::Hot VERSION = "version";

constexpr Called CALLED[] = {
  {STABLE, "settings.stable"}, {LATEST, "settings.latest"}};

auto found(const String &leaf) -> const Choice * {
  for (const Choice &choice : LAUNCHER::LINE::choices)
    if (choice.leaf == leaf) return &choice;
  return nullptr;
}
}  // namespace
}  // namespace LAUNCHER::LINE

auto LAUNCHER::LINE::GET::line(const String &leaf) -> String {
  if (const String own = chosen(leaf); !own.empty()) return own;
  if (SOURCES::GET::taken(leaf, followed)) return followed;
  return STABLE;
}

auto LAUNCHER::LINE::GET::chosen(const String &leaf) -> String {
  if (itself(leaf)) return followed;
  const Choice *choice = found(leaf);
  const Flag stands =
    choice != nullptr && SOURCES::GET::taken(leaf, choice->line);
  return stands ? choice->line : String();
}

auto LAUNCHER::LINE::GET::itself(const String &leaf) -> Flag {
  return leaf == LAUNCHER && cloned();
}

void LAUNCHER::LINE::reckon() {
  held = ENGINE::VERSION;
  stands = GET::installed();
  IO::STREAMS::Input in(RECORD);
  String line, key, value;
  while (std::getline(in, line))
    if (STRING::pair(line, key, value) && key == VERSION && !value.empty())
      held = value;
}

auto LAUNCHER::LINE::GET::held() -> String { return LINE::held; }

auto LAUNCHER::LINE::GET::wanted() -> String { return LINE::wanted; }

auto LAUNCHER::LINE::GET::tip(const String &leaf) -> String {
  const Choice *choice = found(leaf);
  return choice == nullptr ? String() : choice->tip;
}

auto LAUNCHER::LINE::GET::lines(const String &leaf) -> Vector<String> {
  Vector<String> names(std::begin(LINES), std::end(LINES));
  for (const SOURCES::Source *source : SOURCES::GET::named(leaf))
    names.push_back(source->branch);
  return names;
}

auto LAUNCHER::LINE::GET::called(const String &line) -> String {
  for (const Called &called : CALLED)
    if (line == called.line) return TEXT::get(called.key);
  return line;
}
