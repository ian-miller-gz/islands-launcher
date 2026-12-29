// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

namespace LAUNCHER::LIBRARY::RETURN {
namespace {
constexpr Float EAST = 240;

void seat() {
  const Float width = GUI::GET::extent(document, IDS::BACK).w;
  slide(document, IDS::BACK, std::min(EAST, GET::room().width - SIDE - width));
}
}  // namespace
}  // namespace LAUNCHER::LIBRARY::RETURN

void LAUNCHER::LIBRARY::RETURN::refresh(const Entry &entry) {
  const String text = BACK::GET::offered(entry.directory);
  const Flag barred = !BACK::GET::barred(entry.directory).empty();
  show(document, IDS::BACK, !text.empty());
  GUI::set(
    document, IDS::BACK, GUI::Style{barred ? STYLES::STILL : STYLES::PLACE});
  GUI::set(document, IDS::BACK, GUI::Text{text});
  seat();
}

void LAUNCHER::LIBRARY::RETURN::run() { BACK::ask(chosen); }

auto LAUNCHER::LIBRARY::RETURN::told(const Entry &entry) -> String {
  const String key = BACK::GET::barred(entry.directory);
  if (key.empty() || BACK::GET::version(entry.directory).empty()) return {};
  if (key != TEXT::BARRED::RUNNING) return TEXT::get(key);
  return TEXT::fill(key, LAUNCHER::GET::plain(entry.name));
}
