// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::PAGES {
struct Frame;
}  // namespace LAUNCHER::PAGES

namespace LAUNCHER::WIDE {
constexpr Float SLIM = 232;
constexpr Float MOST = 1400;
constexpr GUI::Extent PAGE = {680, 544};
constexpr GUI::Extent LEAST = {960, 600};

void poll();

namespace GET {
auto frame(GUI::Extent window, Flag whole) -> PAGES::Frame;
auto commands() -> const Vector<SHELL::Command> &;
}  // namespace GET
}  // namespace LAUNCHER::WIDE
