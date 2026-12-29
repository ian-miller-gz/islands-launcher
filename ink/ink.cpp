// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <logger.hpp>

#include <island/graphics/backend/pipelines.hpp>
#include <island/graphics/backend/resources.hpp>
#include <island/graphics/camera.hpp>
#include <island/graphics/text/text.hpp>

#include "../cartridge.hpp"
#include "ink.internal.hpp"

namespace LAUNCHER::INK {
namespace {
constexpr STRING::Hot CATEGORY = "~/launcher/ink";
constexpr STRING::Hot PAIR = "flat";
constexpr Whole PLACE = 2, SHADE = 4;

GFX::Handle pipeline = GFX::NONE;
std::array<GFX::Handle, FRAMES> buffers;
Whole turn = 0;
Whole laid = 0, drawn = 0;
Flag told = false;

auto scale() -> Float {
  const Float now = GFX::TEXT::GET::scale();
  return now > 0 ? now : 1.0f;
}
}  // namespace
}  // namespace LAUNCHER::INK

void LAUNCHER::INK::create() {
  const String pair = COMMON::ASSETS::SHADERS + PAIR;
  pipeline = GFX::PIPELINES::create(
    {.vertex =
       {.path = pair + ".vertex", .uniforms = {sizeof(GFX::SHADERS::Camera)}},
     .fragment = {.path = pair + ".fragment"},
     .attributes = {PLACE, SHADE},
     .blend = true});
  for (GFX::Handle &buffer : buffers)
    buffer =
      GFX::BUFFERS::create(MOST * sizeof(Vertex), GFX::BUFFERS::VERTICES);
}

void LAUNCHER::INK::begin() {
  turn = (turn + 1) % FRAMES;
  laid = drawn = 0;
}

void LAUNCHER::INK::lay(const Vector<Vertex> &shape) {
  if (shape.size() > GET::left()) {
    if (!told)
      LOGGER::get(CATEGORY).error("a shape is left out: the frame is full.");
    told = true;
    return;
  }
  auto *const into = GFX::BUFFERS::GET::data<Vertex>(buffers[turn]);
  if (into == nullptr) return;
  std::ranges::copy(shape, into + laid);
  laid += shape.size();
}

void LAUNCHER::INK::flush(GFX::Pass &pass) {
  if (laid == drawn || pipeline == GFX::NONE) return;
  const auto camera = GFX::CAMERA::orthographic(
    0, pass.viewport.w / scale(), pass.viewport.h / scale(), 0);
  pass.draws.push_back(
    {.pipeline = pipeline,
     .uniforms = {GFX::pack(camera)},
     .vertices = buffers[turn],
     .first = drawn,
     .count = laid - drawn});
  drawn = laid;
}

auto LAUNCHER::INK::GET::left() -> Whole { return MOST - laid; }

auto LAUNCHER::INK::GET::pixel() -> Float { return 1.0f / scale(); }
