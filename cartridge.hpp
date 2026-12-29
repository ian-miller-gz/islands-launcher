// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <string>

#include <cartridge/interface.hpp>
#include <common/platform/selection.hpp>
#include <island/graphics/backend/passes.hpp>
#include <island/graphics/color.hpp>
#include <island/gui/gui.hpp>
#include <islands/select.hpp>
#include <network.hpp>
#include <shell/shell.hpp>
#include <shell/os/os.hpp>

namespace LAUNCHER {

void update();
void poll();
auto prompt(GFX::Viewport viewport) -> Flag;
void react();
void layers(GFX::Pass &pass);
}  // namespace LAUNCHER

#include "catalog.hpp"
#include "layout.hpp"
#include "kept.hpp"
#include "text.hpp"
#include "runs.hpp"

#include "pictures.hpp"
#include "library.hpp"
#include "uninstall.hpp"
#include "endings.hpp"
#include "back.hpp"

#include "idle.hpp"
#include "store.hpp"
#include "wire.hpp"
#include "known.hpp"
#include "queue.hpp"

#include "line.hpp"
#include "everything.hpp"
#include "sources.hpp"

#include "logs.hpp"
#include "copied.hpp"

#include "shade.hpp"

#include "desktop.hpp"
#include "setup.hpp"
#include "settings.hpp"
#include "advanced.hpp"

#include "edition.hpp"

#include "keys.hpp"
#include "tips.hpp"
#include "menu.hpp"
#include "wide.hpp"

#include "pages.hpp"
#include "cards.hpp"
#include "commands.hpp"

#include "look.hpp"
#include "ink.hpp"
#include "mark.hpp"
#include "beams.hpp"
