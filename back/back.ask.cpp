// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "back.internal.hpp"

namespace LAUNCHER::BACK {
namespace {
constexpr STRING::Hot ASKED = "back.ask", AGAIN = "back.again";
constexpr STRING::Hot COST = "back.cost", STAYS = "back.stays";
constexpr STRING::Hot KEEP = "back.keep";

auto stands(const String &directory) -> Flag {
  return GET::barred(directory).empty() && !GET::version(directory).empty();
}
}  // namespace
}  // namespace LAUNCHER::BACK

void LAUNCHER::BACK::ask(const String &directory) {
  if (!stands(directory)) return;
  const String kept = GET::version(directory);
  const String name = LAUNCHER::GET::named(directory);
  const String own = read(directory).release;
  const Flag again = GET::left(LAUNCHER::GET::leaf(directory)) == kept;
  const String held = own.empty() ? name : own;
  CARDS::ask(
    {.subject = directory,
     .title = CARDS::titled(again ? AGAIN : ASKED, name, {kept}),
     .line = again ? TEXT::fill(STAYS, held) : TEXT::get(COST),
     .act = GET::offered(directory),
     .keep = TEXT::fill(KEEP, held),
     .taken = [](const String &directory) { turn(directory); },
     .stands = stands});
}
