// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <charconv>
#include <filesystem>
#include <format>
#include <island/graphics/images/images.hpp>
#include <logger.hpp>

#include "../cartridge.hpp"
#include "mark.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::MARK {
namespace {
using GFX::IMAGES::Image;
constexpr STRING::Hot FOLDER = "mark/", SUFFIX = ".png";
constexpr Whole SOLID = 128, ALPHA = 3;

String folder;
Vector<Whole> found;
Map<Whole, Picture> held;

auto numbered(const fs::path &file) -> Whole {
  const String name = file.stem().string();
  const auto *const end = name.data() + name.size();
  Whole side = 0;
  const auto [stopped, slip] = std::from_chars(name.data(), end, side);
  const Flag whole = slip == std::errc() && stopped == end;
  return whole && file.extension() == SUFFIX ? side : 0;
}

auto solid(const Image &image, Whole at) -> Flag {
  const Byte cover = image.rgba[at * GFX::TEXTURES::STRIDE + ALPHA];
  return LAUNCHER::GET::octet(cover) >= SOLID;
}

auto drawn(const Image &image) -> Box {
  Whole west = image.width, north = image.height, east = 0, south = 0;
  for (Whole at = 0; at < image.width * image.height; at += 1) {
    if (!solid(image, at)) continue;
    const Whole x = at % image.width, y = at / image.width;
    west = std::min(west, x), east = std::max(east, x + 1);
    north = std::min(north, y), south = std::max(south, y + 1);
  }
  if (east == 0) return {};
  return {
    .x = static_cast<Float>(west),
    .y = static_cast<Float>(north),
    .w = static_cast<Float>(east - west),
    .h = static_cast<Float>(south - north)};
}

auto read(Whole side) -> Flag {
  const String path = folder + std::to_string(side) + SUFFIX;
  const Image image = GFX::IMAGES::load(path.c_str());
  if (image.rgba.empty()) return false;
  if (image.width != side || image.height != side) {
    LOGGER::get(CATEGORY).error(
      std::format("{} is {} by {}.", path, image.width, image.height));
    return false;
  }
  const auto atlas = GFX::SPRITES::ATLASES::create(side, side, {}, image.rgba);
  held[side] = {
    .side = side,
    .batch = GFX::SPRITES::create(atlas, 1),
    .drawn = drawn(image)};
  return true;
}
}  // namespace
}  // namespace LAUNCHER::MARK

void LAUNCHER::MARK::seek(STRING::Hot assets) {
  folder = String(assets) + FOLDER;
  found.clear();
  held.clear();
  std::error_code slip;
  for (const auto &entry : fs::directory_iterator(folder, slip))
    if (const Whole side = numbered(entry.path())) found.push_back(side);
  std::ranges::sort(found);
  if (found.empty())
    LOGGER::get(CATEGORY).error(folder + " has no picture of the logo.");
}

auto LAUNCHER::MARK::sides() -> const Vector<Whole> & { return found; }

auto LAUNCHER::MARK::fitted(Float pixels) -> const Picture * {
  while (!found.empty()) {
    const Whole side = GET::fitting(found, pixels);
    if (side == 0) break;
    if (held.contains(side) || read(side)) return &held[side];
    std::erase(found, side);
  }
  return nullptr;
}
