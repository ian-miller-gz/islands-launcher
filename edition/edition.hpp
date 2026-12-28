// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::EDITION {
constexpr STRING::Hot PATH = "configs/edition.yaml";
constexpr STRING::Hot NAME = "name";

inline String name;

void read();
void refresh();

namespace GET {
auto limited() -> Flag;
}  // namespace GET
}  // namespace LAUNCHER::EDITION
