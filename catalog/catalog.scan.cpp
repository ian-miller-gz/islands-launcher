// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

namespace LAUNCHER {
namespace {
auto unfolded() -> Vector<String> {
  Vector<String> found;
  for (const Entry &entry : entries)
    if (entry.open) found.push_back(entry.directory);
  return found;
}

auto near(Whole place) -> String {
  String found;
  for (Whole at = 0; at < entries.size(); at += 1) {
    if (!entries[at].bundle) continue;
    found = entries[at].directory;
    if (at >= place) break;
  }
  return found;
}
}  // namespace
}  // namespace LAUNCHER

void LAUNCHER::scan() {
  const Vector<String> open = unfolded();
  const Whole before = GET::picked();
  entries = list(location, 0);
  for (Whole at = 0; at < entries.size(); at += 1)
    if (std::ranges::contains(open, entries[at].directory)) toggle(at);
  if (GET::picked() == ISLANDS::SELECT::NONE)
    chosen = near(before == ISLANDS::SELECT::NONE ? 0 : before);
  LIBRARY::mark();
  ADVANCED::settle();
}
