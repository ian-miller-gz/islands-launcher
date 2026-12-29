// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/graphics/sprites/sprites.hpp>

#include "../cartridge.hpp"
#include "pictures.internal.hpp"

namespace LAUNCHER::PICTURES {
namespace {
namespace ATLASES = GFX::SPRITES::ATLASES;

struct File {
  STRING::Hot name, path;
  GUI::Extent most;
};

constexpr File LIGHT = {"logo", "assets/logo.png", {480, 128}};
constexpr File DARK = {"logo.dark", "assets/logo.dark.png", {480, 128}};
constexpr File VIEW = {"preview", "assets/preview.png", {1248, 1400}};
constexpr File FILES[] = {LIGHT, DARK, VIEW};
constexpr STRING::Hot DOT = ".";

const Picture NONE;
Map<String, Picture> held;

auto named(const Entry &entry, const File &file) -> String {
  const String leaf = LAUNCHER::GET::leaf(entry.directory);
  return file.name + (DOT + (leaf.empty() ? entry.directory : leaf)) + DOT +
         entry.release;
}

auto bound(const String &name, const GFX::IMAGES::Image &image) -> Picture {
  const auto atlas = ATLASES::create(image.width, image.height, {}, image.rgba);
  ATLASES::smooth(atlas);
  GUI::bind(name.c_str(), atlas);
  return {
    .atlas = name,
    .own = {
      .w = static_cast<Float>(image.width),
      .h = static_cast<Float>(image.height)}};
}

auto read(const Entry &entry) -> Flag {
  if (!entry.bundle) return false;
  for (const File &file : FILES) {
    const String name = named(entry, file);
    const auto [at, fresh] = held.try_emplace(name);
    if (!fresh) continue;
    const auto image = decoded(entry.directory + "/" + file.path, file.most);
    if (image.rgba.empty()) continue;
    at->second = bound(name, image);
    return true;
  }
  return false;
}

auto found(const Entry &entry, const File &file) -> const Picture & {
  const auto at = held.find(named(entry, file));
  return at == held.end() ? NONE : at->second;
}
}  // namespace
}  // namespace LAUNCHER::PICTURES

void LAUNCHER::PICTURES::create() { held.clear(); }

void LAUNCHER::PICTURES::poll() {
  if (String(PAGES::GET::shown()) != PAGES::LIBRARY) return;
  const Whole at = LAUNCHER::GET::picked();
  if (at < entries.size() && read(entries[at])) return;
  for (const Entry &entry : entries)
    if (read(entry)) return;
}

auto LAUNCHER::PICTURES::get(const Entry &entry, Kind kind) -> const Picture & {
  if (kind == PREVIEW) return found(entry, VIEW);
  const Flag dark = GUI::GET::theme() == GUI::DARK;
  const Picture &own = found(entry, dark ? DARK : LIGHT);
  return own.atlas.empty() ? found(entry, LIGHT) : own;
}
