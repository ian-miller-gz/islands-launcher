// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <filesystem>
#include <logger.hpp>

#include "../cartridge.hpp"
#include "pictures.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::PICTURES {
namespace {
constexpr STRING::Hot OPENING = "\x89PNG\r\n\x1a\n";
constexpr STRING::Hot FIRST = "IHDR";
constexpr Whole KIND = 12, WIDTH = 16, HEIGHT = 20, HEADER = 24;
constexpr Whole NUMBER = 4, BYTE = 8;
constexpr Whole WIDEST = 2000, TALLEST = 1400;

using Header = std::array<Char, HEADER>;

auto number(const Header &header, Whole from) -> Whole {
  Whole value = 0;
  for (Whole at = from; at < from + NUMBER; at += 1)
    value = (value << BYTE) | LAUNCHER::GET::octet(header[at]);
  return value;
}

auto taken(const String &path) -> Flag {
  Header header = {};
  IO::STREAMS::Input in(path, std::ios::binary);
  if (!in.read(header.data(), header.size())) return false;
  const String said(header.data(), header.size());
  const Whole wide = number(header, WIDTH), tall = number(header, HEIGHT);
  return said.starts_with(OPENING) && said.substr(KIND).starts_with(FIRST) &&
         wide > 0 && wide <= WIDEST && tall > 0 && tall <= TALLEST;
}

auto large(const GFX::IMAGES::Image &image, GUI::Extent most) -> Flag {
  return static_cast<Float>(image.width) > most.w ||
         static_cast<Float>(image.height) > most.h;
}
}  // namespace
}  // namespace LAUNCHER::PICTURES

auto LAUNCHER::PICTURES::decoded(const String &path, GUI::Extent most)
  -> GFX::IMAGES::Image {
  std::error_code slip;
  if (!fs::exists(path, slip)) return {};
  if (!taken(path)) {
    LOGGER::get(CATEGORY).warn(
      std::format("{} is no PNG of at most {} by {}.", path, WIDEST, TALLEST));
    return {};
  }
  GFX::IMAGES::Image image = GFX::IMAGES::load(path.c_str());
  if (large(image, most)) image = halved(image);
  spread(image);
  return image;
}
