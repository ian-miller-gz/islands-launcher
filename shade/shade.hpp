// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

/// @brief The launcher's theme: the Settings row that chooses it, the file
/// that keeps it, and the desktop's own colour scheme when that is followed.
/// The file's `theme` key holds what the launcher wears now, light or dark; a
/// launched cartridge set to follow the launcher reads it at its start.
namespace LAUNCHER::SHADE {
constexpr STRING::Hot PATH = "configs/launcher.yaml";
constexpr STRING::Hot THEME = "theme";
constexpr STRING::Hot CHOICE = "choice";
constexpr STRING::Hot SYSTEM = "system";
constexpr STRING::Hot LIGHT = "light";
constexpr STRING::Hot DARK = "dark";
constexpr STRING::Hot CHOICES[] = {SYSTEM, LIGHT, DARK};

inline String choice = LIGHT;
inline String worn = LIGHT;

/// @brief Reads the kept choice and wears it; call before the sheet mounts.
void read(STRING::Hot assets);
void write();

/// @brief Wears a theme by name and keeps it for the cartridges that follow.
void wear(const String &shade);

/// @brief Takes a choice from the Settings row.
auto click(const String &id) -> Flag;

/// @brief Once a frame: adopts a flip made at the title bar as the choice,
/// follows the desktop while that is chosen, and marks the chosen button.
void refresh();

namespace SYSTEMS {
/// @brief Names the folder that holds the probe script, `scheme.sh` or
/// `scheme.cmd`: it prints `scheme light` or `scheme dark`.
void seat(STRING::Hot assets);

/// @brief Asks the desktop for its colour scheme; the answer comes later.
void ask();

/// @brief The desktop's answer since the last call: light, dark, or empty.
auto answer() -> String;
}  // namespace SYSTEMS
}  // namespace LAUNCHER::SHADE
