// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "../cartridge.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::SETTINGS {
namespace {
constexpr STRING::Hot ASKED = "settings.previous.ask";
constexpr STRING::Hot ONE = "settings.previous.cost.one";
constexpr STRING::Hot SEVERAL = "settings.previous.cost";
constexpr STRING::Hot ACT = "settings.previous.act";
constexpr STRING::Hot STAY = "settings.previous.keep";
constexpr Whole NAME = 24;

auto losing() -> Vector<String> {
  const fs::path kept = fs::path(STORE::GET::stage()) / STORE::BEFORE;
  Vector<String> names;
  for (const Entry &entry : entries) {
    const String leaf = LAUNCHER::GET::leaf(entry.directory);
    std::error_code slip;
    if (!leaf.empty() && fs::exists(kept / leaf / MANIFEST, slip))
      names.push_back(entry.name);
  }
  return names;
}

auto cost(const Vector<String> &names) -> String {
  if (names.size() > 1) return TEXT::fill(SEVERAL, names.size());
  return TEXT::fill(ONE, LAUNCHER::GET::shortened(names.front(), NAME));
}

void stop(const String &) { KEPT::set(PREVIOUS, KEPT::OFF); }
}  // namespace
}  // namespace LAUNCHER::SETTINGS

void LAUNCHER::SETTINGS::keep(const String &value) {
  const Vector<String> names =
    value == KEPT::OFF && KEPT::GET::on(PREVIOUS) ? losing() : Vector<String>();
  if (names.empty()) {
    KEPT::set(PREVIOUS, value);
    return;
  }
  CARDS::ask(
    {.title = TEXT::get(ASKED),
     .line = cost(names),
     .act = TEXT::get(ACT),
     .keep = TEXT::get(STAY),
     .taken = stop});
}
