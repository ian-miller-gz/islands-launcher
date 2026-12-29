// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::PAGES {
namespace {
GUI::Handle given = GUI::NONE;

using Key = INPUT::KEYS::Event;

auto stands(const Key &event) -> Flag {
  return event.action != INPUT::KEYS::TEXT || event.codepoint != 0;
}

auto paged(GUI::Handle, const Key &event) -> Flag {
  if (CARDS::GET::standing() || given != GUI::NONE || GET::veiled())
    return false;
  const Page *page = GET::page(GET::shown());
  return page != nullptr && page->key != nullptr && page->key(event);
}

auto carded(GUI::Handle, const Key &event) -> Flag { return CARDS::key(event); }

auto listed(GUI::Handle, const Key &event) -> Flag { return MENU::key(event); }

using Taker = auto (*)(GUI::Handle document, const Key &event) -> Flag;
constexpr Taker TAKERS[] = {KEYS::take, carded, listed, paged};

void offer(GUI::Handle document, const Key &event) {
  if (!stands(event)) return;
  for (const Taker taker : TAKERS)
    if (taker(document, event)) return;
}
}  // namespace
}  // namespace LAUNCHER::PAGES

void LAUNCHER::PAGES::listen(GUI::Handle document) { given = document; }

auto LAUNCHER::PAGES::GET::listening() -> GUI::Handle {
  return given != GUI::NONE ? given : document();
}

void LAUNCHER::PAGES::keys() {
  const GUI::Handle document = GET::listening();
  offer(document, GUI::GET::keyed(document));
  offer(document, GUI::GET::passed(document));
}
