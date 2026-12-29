// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::LIBRARY {
namespace {
struct Seat {
  Float top = 0;
  Float height = 0;
};

auto seat(Whole row) -> Seat {
  const auto corner = GUI::GET::position(document, IDS::TREE);
  const Float pitch = GUI::GET::pitch(document, IDS::TREE);
  const Float pad = GUI::GET::pad(document, IDS::TREE);
  return {corner.y + static_cast<Float>(row) * (pitch + pad), pitch};
}

auto foot(Whole row, Whole entry, Whole window) -> Float {
  constexpr Float MIDDLE = 2;
  const Whole depth = entries[entry].depth;
  const Whole first = GUI::GET::first(document, IDS::TREE);
  Float end = 0;
  for (Whole at = row + 1; at < window; at += 1) {
    const Whole index = first + at;
    if (index >= entries.size()) break;
    if (entries[index].depth <= depth) break;
    const Seat below = seat(at);
    end = below.top + (entries[index].depth == depth + 1 ? below.height / MIDDLE
                                                         : below.height);
  }
  return end;
}

auto draw(Whole slot, Whole row, Whole entry, Whole window) -> Flag {
  const Seat above = seat(row);
  const Float top = above.top + above.height;
  const Float end = foot(row, entry, window);
  if (end <= top) return false;
  const String id = cell(IDS::RULE, slot);
  const Float inset = GUI::GET::position(document, IDS::TREE).x;
  const Float step = static_cast<Float>(entries[entry].depth) * INDENT;
  slide(document, id.c_str(), inset + STEM + step);
  LAUNCHER::span(document, id.c_str(), top, end - top);
  GUI::set(document, id.c_str(), GUI::Visibility{true});
  return true;
}

void elbow(Whole at, Whole index, Whole window) {
  constexpr Float MIDDLE = 2;
  const String id = cell(IDS::TICK, at);
  const Flag shown =
    at < window && index < entries.size() && entries[index].depth > 0;
  GUI::set(document, id.c_str(), GUI::Visibility{shown});
  if (!shown) return;
  const Seat here = seat(at);
  const Float inset = GUI::GET::position(document, IDS::TREE).x;
  const Float step = static_cast<Float>(entries[index].depth) * INDENT;
  auto position = GUI::GET::position(document, id.c_str());
  position.x = inset + STEM + step - INDENT;
  position.y = here.top + here.height / MIDDLE;
  GUI::set(document, id.c_str(), position);
}
}  // namespace
}  // namespace LAUNCHER::LIBRARY

void LAUNCHER::LIBRARY::LINEWORK::refresh() {
  const Whole window = GUI::GET::window(document, IDS::TREE);
  const Whole first = GUI::GET::first(document, IDS::TREE);
  Whole used = 0;
  for (Whole at = 0; at < window && used < IDS::RULES; at += 1) {
    const Whole index = first + at;
    if (index >= entries.size()) break;
    if (entries[index].open && draw(used, at, index, window)) used += 1;
  }
  for (Whole at = used; at < IDS::RULES; at += 1) {
    const String id = cell(IDS::RULE, at);
    GUI::set(document, id.c_str(), GUI::Visibility{false});
  }
  for (Whole at = 0; at < IDS::TICKS; at += 1) elbow(at, first + at, window);
}
