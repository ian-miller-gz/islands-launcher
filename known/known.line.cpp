// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../cartridge.hpp"
#include "known.internal.hpp"

namespace LAUNCHER::KNOWN {
namespace {
namespace IDS = LAUNCHER::STORE::IDS;
using LAUNCHER::STORE::document;

constexpr STRING::Hot ASKING = "known.asking";
constexpr STRING::Hot NEVER = "known.offline.never";
constexpr STRING::Hot MONTH = "month.";
constexpr Float GAP = 8, SINGLE = 22, DOUBLE = 12;
constexpr Whole FOLDS = 2;

struct Said {
  STRING::Hot today, dated;
};

constexpr Said ONLINE = {"known.today", "known.on"};
constexpr Said OFFLINE = {"known.offline.today", "known.offline.on"};

auto dated(const Moment &then, const Moment &today) -> String {
  const String month = TEXT::get(MONTH + std::to_string(then.month));
  return then.year == today.year ? month
                                 : std::format("{} {}", month, then.year);
}

auto told(const Said &said, const Moment &then) -> String {
  const Moment current = now();
  Moment today = current;
  today.hour = today.minute = 0;
  if (then >= today)
    return TEXT::fill(
      said.today, std::format("{:02}:{:02}", then.hour, then.minute));
  return TEXT::fill(said.dated, then.day, dated(then, current));
}

void lay(const String &text) {
  const auto x = GUI::GET::position(document, IDS::CHECKED).x;
  const Float button = PAGES::GET::frame().page.w +
                       GUI::GET::position(document, IDS::AGAIN).x -
                       GUI::GET::extent(document, IDS::AGAIN).w;
  const Float step = LAUNCHER::GET::advance(document, IDS::CHECKED);
  const Whole columns =
    step > 0 ? static_cast<Whole>((button - GAP - x) / step) : 0;
  const Vector<String> lines = LAUNCHER::GET::folded(text, columns, FOLDS);
  String shown;
  for (const String &line : lines) shown += (shown.empty() ? "" : " ") + line;
  const Float y = lines.size() == FOLDS ? DOUBLE : SINGLE;
  GUI::set(document, IDS::CHECKED, GUI::Wrap{columns});
  GUI::set(document, IDS::CHECKED, GUI::Text{shown});
  GUI::set(document, IDS::CHECKED, GUI::Position{.x = x, .y = y});
}
}  // namespace
}  // namespace LAUNCHER::KNOWN

auto LAUNCHER::KNOWN::GET::line() -> String {
  if (asking()) return TEXT::get(ASKING);
  Moment then;
  if (parsed(checked(), then)) return told(offline() ? OFFLINE : ONLINE, then);
  return offline() ? TEXT::get(NEVER) : String();
}

auto LAUNCHER::KNOWN::GET::barred(const String &leaf) -> String {
  const Flag islands = leaf == LINE::ITEM;
  if (islands ? LINE::GET::checking() : asking()) return ASKING;
  const Flag loads = !islands && STORE::GET::fetching();
  return loads ? TEXT::BARRED::BUSY : String();
}

void LAUNCHER::KNOWN::tell() {
  const String text = GET::line();
  show(document, IDS::CHECKED, !text.empty());
  lay(text);
  const Flag barred = !GET::barred().empty();
  show(document, IDS::AGAIN, true);
  GUI::set(
    document, IDS::AGAIN, GUI::Style{barred ? STYLES::STILL : STYLES::PLACE});
}

auto LAUNCHER::KNOWN::click(const String &id) -> Flag {
  if (id != IDS::AGAIN) return false;
  if (GET::barred().empty()) refresh(true);
  return true;
}
