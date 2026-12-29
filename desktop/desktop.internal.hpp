// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::DESKTOP::SYSTEM {
auto first(const String &assets) -> String;
auto next(const String &assets) -> String;

auto changed(const Vector<String> &said) -> Flag;

void close();
}  // namespace LAUNCHER::DESKTOP::SYSTEM
