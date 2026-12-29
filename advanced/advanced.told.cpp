// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "advanced.internal.hpp"

auto LAUNCHER::ADVANCED::GET::barred(const Row &row) -> String {
  return row.leaf.empty() ? String() : LINE::GET::barred(row.leaf);
}

auto LAUNCHER::ADVANCED::GET::told(const Row &row) -> String {
  if (!noted.empty()) return TEXT::get(noted);
  if (const String reason = barred(row); !reason.empty())
    return TEXT::get(reason);
  if (row.added && STORE::GET::running()) return TEXT::get(TEXT::BARRED::BUSY);
  const String stands = CORES::told(row);
  return stands.empty() ? String() : TEXT::get(stands);
}
