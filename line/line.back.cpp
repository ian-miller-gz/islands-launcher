// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "line.internal.hpp"

namespace LAUNCHER::LINE {
namespace {
constexpr STRING::Hot ISLANDS = "side.islands";
constexpr STRING::Hot ASKED = "back.ask", AGAIN = "back.again";
constexpr STRING::Hot TO = "back.to", FORTH = "back.forth";
constexpr STRING::Hot KEEP = "back.keep";
constexpr STRING::Hot COST = "back.islands.cost";
constexpr STRING::Hot ONE = "back.islands.stranded";
constexpr STRING::Hot SEVERAL = "back.islands.several";
constexpr Whole NAME = 24;

auto cost(const String &version) -> String {
  const Vector<String> names = GET::stranded(version);
  if (names.empty()) return TEXT::get(COST);
  if (names.size() > 1) return TEXT::fill(SEVERAL, names.size());
  return TEXT::fill(ONE, LAUNCHER::GET::shortened(names.front(), NAME));
}

auto ready(const String &version) -> Flag {
  return GET::returnable() && GET::before() == version;
}

void depart(const String &version) {
  if (!ready(version)) return;
  INSTALLER::job = {};
  STORE::run(former, GET::returns());
}

}  // namespace
}  // namespace LAUNCHER::LINE

void LAUNCHER::LINE::retreat() {
  const String version = GET::before(), own = GET::recorded(RECORD);
  if (version.empty() || !ready(version)) return;
  const Flag again = STORE::GET::newer(version, own);
  CARDS::ask(
    {.subject = version,
     .title = TEXT::fill(again ? AGAIN : ASKED, TEXT::get(ISLANDS), version),
     .line = cost(version),
     .act = TEXT::fill(again ? FORTH : TO, version),
     .keep = TEXT::fill(KEEP, own),
     .taken = depart,
     .stands = ready});
}
