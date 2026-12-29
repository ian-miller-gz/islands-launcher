// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "cards.internal.hpp"

namespace LAUNCHER::CARDS {
namespace {
struct Card {
  STRING::Hot id;
  STRING::Hot reached;
};

constexpr Card CARDS[] = {{IDS::QUESTION, IDS::KEEP}};
}  // namespace
}  // namespace LAUNCHER::CARDS

void LAUNCHER::CARDS::write(const String &up) {
  for (const Card &card : CARDS) {
    LAUNCHER::show(document, card.id, up == card.id);
    if (up == card.id && GUI::GET::editing(document).empty())
      GUI::edit(document, card.reached, false);
  }
}
