// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "../cartridge.hpp"
#include "keys.internal.hpp"

namespace LAUNCHER::KEYS {
namespace {
constexpr STRING::Hot SIDE = "launcher", SMALL = "cards", NONE = "none";
constexpr STRING::Hot WINDOW = "window";
constexpr STRING::Hot CLOSE = "key.close";

struct Named {
  STRING::Hot control, text;
};

constexpr Named NAMES[] = {
  {LIBRARY::IDS::LAUNCH, "key.launch"},
  {LOGS::IDS::FOLLOW, "key.newest"},
  {SETTINGS::IDS::SOURCE::CLOSE, CLOSE}};

auto sheet(GUI::Handle document) -> STRING::Hot {
  if (document == RAIL::document) return SIDE;
  if (document == RING::window()) return WINDOW;
  return document == CARDS::document ? SMALL : PAGES::GET::shown();
}

auto told(const String &text) -> String { return text.empty() ? NONE : text; }

void answer(SHELL::Session &session) {
  if (session.arguments.size() > 1)
    return session.print(told(GET::named(session.arguments[1])));
  session.print(
    String(sheet(PAGES::GET::listening())) + " " + told(GET::reached()));
}
}  // namespace
}  // namespace LAUNCHER::KEYS

auto LAUNCHER::KEYS::held(GUI::Handle document) -> String {
  return String(GUI::GET::editing(document));
}

void LAUNCHER::KEYS::release(GUI::Handle document) {
  GUI::edit(document, NOTHING);
}

auto LAUNCHER::KEYS::GET::reached() -> String {
  return held(PAGES::GET::listening());
}

auto LAUNCHER::KEYS::GET::named(const String &control) -> String {
  const auto door = std::ranges::find(DOORS, control, &Door::page);
  if (door != std::end(DOORS)) return TEXT::get(door->text);
  const auto found = std::ranges::find(NAMES, control, &Named::control);
  return found == std::end(NAMES) ? String() : TEXT::get(found->text);
}

auto LAUNCHER::KEYS::GET::commands() -> const Vector<SHELL::Command> & {
  static const Vector<SHELL::Command> table = {
    {"keys", "", answer}};
  return table;
}
