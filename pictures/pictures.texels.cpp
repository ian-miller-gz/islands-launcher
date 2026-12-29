// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "pictures.internal.hpp"

namespace LAUNCHER::PICTURES {
namespace {
using Image = GFX::IMAGES::Image;
using LAUNCHER::GET::octet;
constexpr Whole STRIDE = GFX::TEXTURES::STRIDE;
constexpr Whole ALPHA = 3;
constexpr Whole PAIR = 2;

struct Sum {
  Whole color[ALPHA] = {};
  Whole weight = 0, count = 0;
};

auto at(const Image &image, Whole x, Whole y) -> Whole {
  return (y * image.width + x) * STRIDE;
}

void add(Sum &sum, const Image &image, Whole x, Whole y) {
  const Byte *texel = &image.rgba[at(image, x, y)];
  const Whole weight = octet(texel[ALPHA]);
  for (Whole part = 0; part < ALPHA; part += 1)
    sum.color[part] += octet(texel[part]) * weight;
  sum.weight += weight;
  sum.count += 1;
}

void tint(Byte *texel, const Sum &sum) {
  if (sum.weight == 0) return;
  for (Whole part = 0; part < ALPHA; part += 1)
    texel[part] =
      static_cast<Byte>((sum.color[part] + sum.weight / PAIR) / sum.weight);
}

auto around(const Image &image, Whole x, Whole y) -> Sum {
  Sum sum;
  const Whole east = std::min(x + PAIR, image.width);
  const Whole south = std::min(y + PAIR, image.height);
  for (Whole down = y > 0 ? y - 1 : 0; down < south; down += 1)
    for (Whole across = x > 0 ? x - 1 : 0; across < east; across += 1)
      add(sum, image, across, down);
  return sum;
}
}  // namespace
}  // namespace LAUNCHER::PICTURES

auto LAUNCHER::PICTURES::halved(const Image &image) -> Image {
  Image half = {
    .width = std::max<Whole>(image.width / PAIR, 1),
    .height = std::max<Whole>(image.height / PAIR, 1)};
  half.rgba.resize(half.width * half.height * STRIDE);
  for (Whole y = 0; y < half.height; y += 1)
    for (Whole x = 0; x < half.width; x += 1) {
      Sum sum;
      for (Whole part = 0; part < PAIR * PAIR; part += 1)
        add(
          sum, image, std::min(x * PAIR + part % PAIR, image.width - 1),
          std::min(y * PAIR + part / PAIR, image.height - 1));
      Byte *texel = &half.rgba[at(half, x, y)];
      tint(texel, sum);
      texel[ALPHA] = static_cast<Byte>(sum.weight / sum.count);
    }
  return half;
}

void LAUNCHER::PICTURES::spread(Image &image) {
  const Image before = image;
  for (Whole y = 0; y < image.height; y += 1)
    for (Whole x = 0; x < image.width; x += 1) {
      Byte *texel = &image.rgba[at(image, x, y)];
      if (LAUNCHER::GET::octet(texel[ALPHA]) == 0)
        tint(texel, around(before, x, y));
    }
}
