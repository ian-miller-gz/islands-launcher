// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::DESKTOP {
constexpr Float PERIOD = 5;

struct Answer {
  Flag heard = false;
  Flag dark = false;
  Flag still = false;
  Flag solid = false;
};

void seat(STRING::Hot assets);

void poll(Flag followed);

void close();

namespace GET {
auto answer() -> const Answer &;
}  // namespace GET
}  // namespace LAUNCHER::DESKTOP
