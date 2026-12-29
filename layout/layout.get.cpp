// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/graphics/text/text.hpp>

#include "../cartridge.hpp"

auto LAUNCHER::pressed(std::span<const Click> clicks, const String &id)
  -> Flag {
  for (const Click &click : clicks)
    if (id == click.id) return click.run(), true;
  return false;
}

auto LAUNCHER::pressed(std::span<const Bank> banks, const String &id) -> Flag {
  for (const Bank &bank : banks)
    for (Whole at = 0; at < bank.count; at += 1)
      if (id == cell(bank.name, at)) return bank.run(at), true;
  return false;
}

auto LAUNCHER::cell(STRING::Hot bank, Whole at) -> String {
  return String(bank) + std::to_string(at);
}

auto LAUNCHER::item(STRING::Hot list, Whole at) -> String {
  return String(list) + "." + std::to_string(at);
}

void LAUNCHER::show(GUI::Handle document, const String &id, Flag on) {
  GUI::set(document, id.c_str(), GUI::Visibility{on});
}

void LAUNCHER::slide(GUI::Handle document, STRING::Hot id, Float x) {
  auto position = GUI::GET::position(document, id);
  position.x = x;
  GUI::set(document, id, position);
}

void LAUNCHER::lower(GUI::Handle document, STRING::Hot id, Float y) {
  auto position = GUI::GET::position(document, id);
  position.y = y;
  GUI::set(document, id, position);
}

void LAUNCHER::span(
  GUI::Handle document, STRING::Hot id, Float y, Float height) {
  lower(document, id, y);
  auto extent = GUI::GET::extent(document, id);
  extent.h = height;
  GUI::set(document, id, extent);
}

void LAUNCHER::fill(
  GUI::Handle document, STRING::Hot list, const Vector<String> &texts) {
  GUI::set(document, list, GUI::Rows{texts.size()});
  const Whole first = GUI::GET::first(document, list);
  const Whole window = GUI::GET::window(document, list);
  for (Whole at = 0; at < window && first + at < texts.size(); at += 1)
    GUI::set(
      document, item(list, at).c_str(),
      GUI::Text{GET::plain(texts[first + at])});
}

auto LAUNCHER::GET::advance(GUI::Handle document, const String &label)
  -> Float {
  const Float size = GUI::GET::size(document, label.c_str());
  return GFX::TEXT::GET::advance(size > 0 ? size / GFX::TEXT::EM : 1.0f);
}

auto LAUNCHER::GET::fitted(
  GUI::Handle document, const String &label, const String &text, Float room)
  -> String {
  const Whole most = columns(document, label, room);
  return most ? shortened(text, most) : String();
}

auto LAUNCHER::GET::plain(const String &text) -> String {
  constexpr Whole PLAIN = 0x80;
  String run;
  Flag folded = false;
  for (const Char letter : text) {
    const Flag wide = octet(letter) >= PLAIN;
    if (wide && folded) continue;
    run += wide ? '-' : letter;
    folded = wide;
  }
  return run;
}

auto LAUNCHER::GET::shortened(const String &text, Whole columns) -> String {
  constexpr STRING::Hot MARK = "...";
  constexpr Whole CUT = 3;
  const String run = plain(text);
  if (!columns || run.size() <= columns) return run;
  if (columns <= CUT) return run.substr(0, columns);
  return run.substr(0, columns - CUT) + MARK;
}
