// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <island/gui/roster.hpp>
#include <island/gui/tip.hpp>

#include "../cartridge.hpp"
#include "tips.internal.hpp"

namespace LAUNCHER::TIPS {
namespace {
constexpr STRING::Hot DIGITS = "0123456789";
constexpr STRING::Hot KEYED = "{} ({})";

struct Sheet {
  Whole generation = 0;
  Vector<String> controls;
};

Map<GUI::Handle, Sheet> sheets;

auto stands(const Tip &tip, const String &page, const String &control) -> Flag {
  if (page != tip.page || !control.starts_with(tip.control)) return false;
  const auto number = control.substr(String(tip.control).size());
  return number.empty() != tip.bank &&
         number.find_first_not_of(DIGITS) == String::npos;
}

auto read(const String &page, GUI::Handle document) -> const Sheet & {
  Sheet &sheet = sheets[document];
  const Whole now = GUI::GET::generation(document);
  if (sheet.generation == now) return sheet;
  sheet = {.generation = now};
  for (const GUI::Entry &entry : GUI::GET::roster(document))
    if (found(page, entry.id) != nullptr) sheet.controls.push_back(entry.id);
  hang(document);
  return sheet;
}

void write(const String &page, GUI::Handle document) {
  for (const String &control : read(page, document).controls)
    GUI::TIP::note(document, control.c_str(), GET::line(page, control));
}

void names() {
  const GUI::Handle document = LIBRARY::document;
  const Whole window = GUI::GET::window(document, LIBRARY::IDS::TREE);
  for (Whole at = 0; at < window; at += 1) {
    const String row = item(LIBRARY::IDS::TREE, at);
    const Whole entry = LIBRARY::LISTING::entry(row);
    const String name = entry < entries.size()
                          ? LAUNCHER::GET::plain(entries[entry].name)
                          : String();
    const String drawn(
      GUI::GET::text(document, (row + LIBRARY::IDS::CELL::NAME).c_str()));
    GUI::TIP::note(document, row.c_str(), name == drawn ? String() : name);
  }
}
}  // namespace
}  // namespace LAUNCHER::TIPS

auto LAUNCHER::TIPS::found(const String &page, const String &control)
  -> const Tip * {
  const auto row = std::ranges::find_if(
    table(), [&](const Tip &tip) { return stands(tip, page, control); });
  return row == table().end() ? nullptr : &*row;
}

void LAUNCHER::TIPS::refresh() {
  write(SIDE, RAIL::document);
  write(PAGES::GET::shown(), PAGES::GET::document());
  if (PAGES::GET::document() == LIBRARY::document) names();
  WINDOWS::refresh();
}

auto LAUNCHER::TIPS::GET::line(const String &page, const String &control)
  -> String {
  const Tip *tip = found(page, control);
  if (tip == nullptr) return {};
  const STRING::Hot text = tip->chosen ? tip->chosen(control) : tip->text;
  if (text == nullptr) return {};
  const Flag keyed = tip->keyed == nullptr || tip->keyed();
  const String key = keyed ? KEYS::GET::named(control) : String();
  return key.empty() ? TEXT::get(text)
                     : std::format(KEYED, TEXT::get(text), key);
}
