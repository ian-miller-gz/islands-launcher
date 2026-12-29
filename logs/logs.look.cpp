// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "logs.internal.hpp"

namespace LAUNCHER::LOGS {
namespace {
constexpr Float RIMS = 16;

struct Looked {
  Whole process = 0;
  Float when = 0;
};

Looked looked;

auto due(const Tab &tab) -> Flag {
  const Float now = CLOCK::GET::elapsed();
  if (looked.process == tab.process && now - looked.when < PERIOD) return false;
  looked = {.process = tab.process, .when = now};
  return true;
}

auto columns() -> Whole {
  const Float each = LAUNCHER::GET::advance(document, IDS::LINES);
  const Float room = PAGES::GET::frame().log.w -
                     GUI::GET::position(document, IDS::LINES).x -
                     GUI::GET::extent(document, IDS::LINES).w - RIMS;
  return each > 0 && room > 0 ? static_cast<Whole>(room / each) : 0;
}
}  // namespace
}  // namespace LAUNCHER::LOGS

void LAUNCHER::LOGS::look(Tab &tab) {
  Text &text = tab.text;
  const Vector<Row> &rows = text.rows;
  const Whole top =
    text.left + (tab.first < rows.size() ? rows[tab.first].from : 0);
  if (due(tab)) read(tab);
  cut(text, columns());
  const Whole from = top - std::min(top, text.left);
  const auto after = std::ranges::upper_bound(rows, from, {}, &Row::from);
  const auto past = static_cast<Whole>(after - rows.begin());
  tab.first = past > 0 ? past - 1 : 0;
}
