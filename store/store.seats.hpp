// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::STORE::SEATS {

/// @brief Where a row's parts stand at the page's width. A row takes one line
/// while its texts and its three buttons fit beside each other, and two when
/// they do not: the buttons beside the name, the other texts beneath.
struct Seats {
  Float release = 0;
  Float detail = 0;
  Float state = 0;
  Float install = 0;
  Float edge = 0;
  Float pitch = 0;
  Flag folded = false;
};

auto measure() -> Seats;

/// @brief Writes a row's texts, each cut to the room it has, and seats them,
/// the buttons and the progress bar.
void write(
  const Seats &seats, Whole at, const Offer &offer, const String &state);
}  // namespace LAUNCHER::STORE::SEATS
