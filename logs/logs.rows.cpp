// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>

#include "../cartridge.hpp"
#include "logs.internal.hpp"

namespace LAUNCHER::LOGS {
namespace {
constexpr Char BREAK = '\n', BLANK = ' ', TAB = '\t';
constexpr STRING::Hot STRANGE = "?";
constexpr Whole HANG = 4, TABBED = 2, LEAST = 16;
constexpr Whole CONTROLS = 0x20, DELETED = 0x7f, PRINTED = 0xa0, WIDE = 0x2e80;
constexpr Whole FULL = 0xff;
constexpr Whole PAIR = 2, LONGEST = 4, TAIL = 6, TAILED = 0x80, MARKED = 0xc0;

struct Letter {
  Whole bytes = 1, columns = 1;
  Flag known = true;
};

auto wide(Whole code) -> Whole {
  if (code < CONTROLS) return code == TAB ? TABBED : 0;
  if (code >= DELETED && code < PRINTED) return 0;
  return code < WIDE ? 1 : PAIR;
}

auto letter(const String &bytes, Whole at) -> Letter {
  const Whole lead = LAUNCHER::GET::octet(bytes[at]);
  if (lead < TAILED) return {.columns = wide(lead)};
  const Whole count = std::countl_zero(lead ^ FULL) - std::countl_zero(FULL);
  if (count < PAIR || count > LONGEST || at + count > bytes.size())
    return {.known = false};
  Whole code = lead & (DELETED >> count);
  for (Whole next = at + 1; next < at + count; next += 1) {
    const Whole tail = LAUNCHER::GET::octet(bytes[next]);
    if ((tail & MARKED) != TAILED) return {.known = false};
    code = code << TAIL | (tail & ~MARKED);
  }
  return {.bytes = count, .columns = wide(code)};
}

auto broken(const String &bytes, Whole at, Whole end, Whole columns) -> Whole {
  Whole used = 0, blank = at, here = at;
  while (here < end) {
    const Letter next = letter(bytes, here);
    if (used + next.columns > columns) return blank > at ? blank : here;
    used += next.columns;
    here += next.bytes;
    if (bytes[here - 1] == BLANK && used > columns / 2) blank = here;
  }
  return end;
}

void lay(Text &text, Whole at, Whole end) {
  Whole columns = text.columns;
  Flag hung = false;
  do {
    const Whole next = broken(text.bytes, at, end, columns);
    text.rows.push_back({.from = at, .count = next - at, .hung = hung});
    at = next;
    columns = text.columns - HANG;
    hung = true;
  } while (at < end);
}
}  // namespace
}  // namespace LAUNCHER::LOGS

void LAUNCHER::LOGS::cut(Text &text, Whole columns) {
  columns = std::max(columns, LEAST);
  if (text.columns == columns && !text.fresh) return;
  if (text.columns != columns) text.rows.clear();
  while (!text.rows.empty() && text.rows.back().hung) text.rows.pop_back();
  Whole at = text.rows.empty() ? 0 : text.rows.back().from;
  if (!text.rows.empty()) text.rows.pop_back();
  text.columns = columns;
  text.fresh = false;
  while (at < text.bytes.size()) {
    const Whole end = std::min(text.bytes.find(BREAK, at), text.bytes.size());
    lay(text, at, end);
    at = end + 1;
  }
}

auto LAUNCHER::LOGS::GET::drawn(const Text &text, const Row &row) -> String {
  String run(row.hung ? HANG : 0, BLANK);
  for (Whole at = row.from; at < row.from + row.count;) {
    const Letter next = letter(text.bytes, at);
    if (!next.known)
      run += STRANGE;
    else if (text.bytes[at] == TAB)
      run.append(TABBED, BLANK);
    else if (next.columns > 0)
      run.append(text.bytes, at, next.bytes);
    at += next.bytes;
  }
  return run;
}
