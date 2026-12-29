// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::SHADE {
constexpr STRING::Hot THEME = "theme";
constexpr STRING::Hot CHOICE = "choice";
constexpr STRING::Hot SYSTEM = "system";
constexpr STRING::Hot LIGHT = "light";
constexpr STRING::Hot DARK = "dark";

inline String choice = SYSTEM;
inline String worn = LIGHT;

void read(STRING::Hot assets);

void write();

void wear(const String &shade);

void choose(const String &value);

void poll();
}  // namespace LAUNCHER::SHADE
