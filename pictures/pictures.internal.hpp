// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/graphics/images/images.hpp>

namespace LAUNCHER::PICTURES {
constexpr STRING::Hot CATEGORY = "~/launcher/pictures";

auto decoded(const String &path, GUI::Extent most) -> GFX::IMAGES::Image;

auto halved(const GFX::IMAGES::Image &image) -> GFX::IMAGES::Image;

void spread(GFX::IMAGES::Image &image);
}  // namespace LAUNCHER::PICTURES
