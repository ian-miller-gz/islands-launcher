// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <charconv>

#include "../cartridge.hpp"
#include "tips.internal.hpp"

namespace LAUNCHER::TIPS {
namespace {
constexpr STRING::Hot DIGITS = "0123456789";

struct Act {
  String act;
  STRING::Hot text;
};

struct Stored {
  STORE::Act act;
  STRING::Hot text;
};

auto numbered(const String &control) -> Whole {
  const auto from = control.find_last_not_of(DIGITS) + 1;
  Whole at = ISLANDS::SELECT::NONE;
  std::from_chars(control.data() + from, control.data() + control.size(), at);
  return at;
}

auto picked() -> const Entry * {
  const Whole at = LAUNCHER::GET::picked();
  return at < entries.size() ? &entries[at] : nullptr;
}

auto idle() -> Flag {
  const Entry *entry = picked();
  return entry != nullptr && RUNS::GET::count(entry->directory) == 0;
}
}  // namespace
}  // namespace LAUNCHER::TIPS

auto LAUNCHER::TIPS::CHOSEN::enters() -> Flag {
  return idle() && LIBRARY::GET::barred(*picked()).empty();
}

auto LAUNCHER::TIPS::CHOSEN::launched(const String &) -> STRING::Hot {
  return idle() ? "tip.launch" : "tip.another";
}

auto LAUNCHER::TIPS::CHOSEN::logged(const String &) -> STRING::Hot {
  return LOGS::GET::alarmed() ? "tip.logs.fell" : "tip.logs";
}

auto LAUNCHER::TIPS::CHOSEN::acted(const String &control) -> STRING::Hot {
  static const Act ACTS[] = {
    {TEXT::RUNS::STOP, "tip.stop"},
    {TEXT::RUNS::END, "tip.end"},
    {TEXT::RUNS::AGAIN, "tip.again"}};
  const Whole at = numbered(control);
  if (at >= LIBRARY::STRIP::drawn.size()) return nullptr;
  const Run *run = RUNS::GET::run(LIBRARY::STRIP::drawn[at].process);
  const auto *standing = run ? ENDINGS::GET::standing(*run) : nullptr;
  if (standing == nullptr || standing->act == nullptr) return nullptr;
  const auto act = std::ranges::find(ACTS, standing->act, &Act::act);
  return act == std::end(ACTS) ? nullptr : act->text;
}

auto LAUNCHER::TIPS::CHOSEN::stored(const String &control) -> STRING::Hot {
  static const Stored ACTS[] = {
    {STORE::Act::INSTALL, "tip.install"},
    {STORE::Act::UPDATE, "tip.update"},
    {STORE::Act::CANCEL, "tip.cancel"},
    {STORE::Act::RETRY, "tip.retry"},
    {STORE::Act::UNINSTALL, "tip.uninstall"}};
  const Whole at = numbered(control);
  if (at >= STORE::SEATS::ROWS) return nullptr;
  const STORE::Act now = STORE::GET::verdict(STORE::GET::seated(at)).act;
  const auto act = std::ranges::find(ACTS, now, &Stored::act);
  return act == std::end(ACTS) ? nullptr : act->text;
}

auto LAUNCHER::TIPS::CHOSEN::drawn(const String &control) -> STRING::Hot {
  const auto &rows = SETTINGS::GET::rows();
  const auto row =
    std::ranges::find(rows, String(SETTINGS::IDS::SOLID), &SETTINGS::Row::id);
  const Whole at = numbered(control);
  if (row == rows.end() || at >= row->values.size()) return nullptr;
  return String(KEPT::ON) == row->values[at] ? "tip.solid" : "tip.clear.panels";
}
