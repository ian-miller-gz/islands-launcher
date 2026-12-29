// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include <cartridge.hpp>

#include "../cartridge.hpp"

namespace LAUNCHER::STORE {
namespace {
constexpr STRING::Hot RELEASED = "release";
constexpr STRING::Hot ISLANDS = "islands";

auto row(const CARTRIDGE::Manifest &manifest, STRING::Hot key) -> String {
  const auto found = manifest.keys.find(key);
  return found != manifest.keys.end() ? found->second : String();
}
}  // namespace
}  // namespace LAUNCHER::STORE

auto LAUNCHER::STORE::verify(Offer &offer, const String &folder) -> Flag {
  const CARTRIDGE::Manifest manifest = CARTRIDGE::MANIFEST::read(folder);
  offer.release.clear();
  offer.engine.clear();
  offer.line = GET::branch(offer);
  if (
    manifest.name.empty() || manifest.entry.empty() ||
    manifest.version != CARTRIDGE::VERSION) {
    offer.state = {REFUSED};
    return false;
  }
  offer.name = manifest.name;
  offer.entry = manifest.entry;
  offer.release = row(manifest, RELEASED);
  offer.engine = row(manifest, ISLANDS);
  const Flag held = ASSET::native(manifest);
  offer.state = held ? State{} : State{ELSEWHERE};
  return held;
}

void LAUNCHER::STORE::installed(Offer &offer) {
  const String home = GET::placed(offer);
  const CARTRIDGE::Manifest manifest = CARTRIDGE::MANIFEST::read(home);
  std::error_code slip;
  offer.installed =
    !manifest.entry.empty() &&
    std::filesystem::exists(CARTRIDGE::MANIFEST::entry(home, manifest), slip);
  offer.held = offer.installed ? row(manifest, RELEASED) : String();
  offer.title = offer.installed ? manifest.name : String();
}
