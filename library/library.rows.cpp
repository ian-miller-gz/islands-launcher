// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::LIBRARY {
namespace {
constexpr STRING::Hot SEVERAL = "library.several";
constexpr STRING::Hot RELEASED = "library.version";
constexpr Float GUTTER = 26;
constexpr Float DOT = 12, NAME = 32, EAST = 4;
constexpr Float HIGH = 6, MIDDLE = 14;

Whole generation = 0;

void keep() {
  const Whole now = GUI::GET::generation(document);
  if (generation == now) return;
  generation = now;
  GUI::set(document, IDS::TREE, GUI::Cursor{LAUNCHER::GET::picked()});
}

auto told(const Entry &entry, const ENDINGS::Standing *standing) -> String {
  const Whole copies = RUNS::GET::count(entry.directory);
  const String key = standing == nullptr ? String() : standing->text;
  if (key == TEXT::RUNS::RUNNING && copies > 1)
    return TEXT::fill(SEVERAL, copies);
  if (!key.empty()) return TEXT::get(key);
  const String update = UPDATE::told(entry);
  if (!update.empty()) return update;
  if (!entry.built) return TEXT::get(TEXT::BARRED::UNBUILT);
  return entry.release.empty() ? String() : TEXT::fill(RELEASED, entry.release);
}

auto folded(const Entry &entry) -> GUI::Fold {
  if (entry.bundle) return {GUI::Fold::NONE};
  return {entry.open ? GUI::Fold::OPEN : GUI::Fold::CLOSED};
}

void write(const String &id, const String &text, Float x, Float y) {
  const Float room = GUI::GET::measured(document, IDS::TREE).w - x - EAST;
  GUI::set(document, id.c_str(), GUI::Position{.x = x, .y = y});
  GUI::set(
    document, id.c_str(),
    GUI::Text{LAUNCHER::GET::fitted(document, id, text, room)});
}

void write(Whole at, const Entry &entry) {
  const String id = item(IDS::TREE, at);
  const String name = id + IDS::CELL::NAME, note = id + IDS::CELL::NOTE;
  const String dot = id + IDS::CELL::MARK;
  const Float indent = static_cast<Float>(entry.depth) * INDENT;
  const auto *standing =
    entry.bundle ? ENDINGS::GET::standing(entry.directory) : nullptr;
  const Flag lit = GUI::GET::first(document, IDS::TREE) + at ==
                     GUI::GET::cursor(document, IDS::TREE) ||
                   GUI::GET::hover(document) == id;
  GUI::set(document, id.c_str(), GUI::Pad{GUTTER + indent});
  GUI::set(document, id.c_str(), folded(entry));
  GUI::set(document, name.c_str(), GUI::Style{STYLES::INK});
  write(name, entry.name, NAME + indent, entry.bundle ? HIGH : MIDDLE);
  STRIP::mark(dot, standing ? standing->mark : nullptr);
  slide(document, dot.c_str(), DOT + indent);
  show(document, note, entry.bundle);
  if (!entry.bundle) return;
  GUI::set(
    document, note.c_str(), GUI::Style{lit ? STYLES::SECOND : STYLES::MUTED});
  write(
    note, told(entry, standing), NAME + indent,
    GUI::GET::position(document, note.c_str()).y);
}
}  // namespace
}  // namespace LAUNCHER::LIBRARY

void LAUNCHER::LIBRARY::mark() { generation = 0; }

void LAUNCHER::LIBRARY::LISTING::refresh() {
  GUI::set(document, IDS::TREE, GUI::Rows{entries.size()});
  keep();
  const Whole first = GUI::GET::first(document, IDS::TREE);
  const Whole window = GUI::GET::window(document, IDS::TREE);
  for (Whole at = 0; at < window && first + at < entries.size(); at += 1)
    write(at, entries[first + at]);
}

auto LAUNCHER::LIBRARY::LISTING::entry(const String &id) -> Whole {
  const Whole first = GUI::GET::first(document, IDS::TREE);
  const Whole window = GUI::GET::window(document, IDS::TREE);
  for (Whole at = first; at < first + window && at < entries.size(); at += 1)
    if (id == item(IDS::TREE, at - first)) return at;
  return ISLANDS::SELECT::NONE;
}

auto LAUNCHER::LIBRARY::LISTING::row() -> String {
  const Whole first = GUI::GET::first(document, IDS::TREE);
  const Whole at = LAUNCHER::GET::picked();
  const Flag drawn = at >= first && at < entries.size() &&
                     at - first < GUI::GET::window(document, IDS::TREE);
  return drawn ? item(IDS::TREE, at - first) : String();
}
