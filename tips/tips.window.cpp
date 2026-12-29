// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/tip.hpp>
#include <island/splash/splash.hpp>
#include <island/window/backend.hpp>

#include "../cartridge.hpp"
#include "tips.internal.hpp"

namespace LAUNCHER::TIPS::WINDOWS {
namespace {
constexpr STRING::Hot SOURCE = "islands.splash";

auto shaded() -> STRING::Hot {
  return GUI::GET::theme() == GUI::DARK ? "tip.light" : "tip.dark";
}

auto swollen() -> STRING::Hot {
  return WINDOW::GET::maximized() ? "tip.restore" : "tip.swell";
}

struct Told {
  SPLASH::Control control;
  auto (*text)() -> STRING::Hot;
};

constexpr Told TOLD[] = {
  {SPLASH::Control::SHADE, shaded},
  {SPLASH::Control::SHRINK, []() -> STRING::Hot { return "tip.shrink"; }},
  {SPLASH::Control::SWELL, swollen},
  {SPLASH::Control::LEAVE, []() -> STRING::Hot { return "tip.leave"; }}};
}  // namespace
}  // namespace LAUNCHER::TIPS::WINDOWS

void LAUNCHER::TIPS::WINDOWS::refresh() {
  for (const Told &told : TOLD)
    SPLASH::hint(told.control, TEXT::get(told.text()));
  GUI::TIP::follow(document(), true);
}

auto LAUNCHER::TIPS::WINDOWS::document() -> GUI::Handle {
  return GUI::GET::document(SOURCE);
}
