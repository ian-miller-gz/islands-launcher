// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>
#include <system_error>

#include <cartridge.hpp>

#include "../cartridge.hpp"

namespace fs = std::filesystem;
using LAUNCHER::STORE::Offer;

namespace LAUNCHER::STORE {
namespace {
auto moved(const fs::path &from, const fs::path &into) -> Flag {
  std::error_code slip;
  fs::remove_all(into, slip);
  fs::rename(from, into, slip);
  if (!slip) return true;
  if (slip == std::errc::cross_device_link)
    fs::copy(from, into, fs::copy_options::recursive, slip);
  if (slip) return note(into.string() + ": " + slip.message()), false;
  fs::remove_all(from, slip);
  return true;
}
}  // namespace
}  // namespace LAUNCHER::STORE

auto LAUNCHER::STORE::GET::placed(const Offer &offer) -> String {
  return (fs::path(home()) / offer.leaf).string();
}

auto LAUNCHER::STORE::GET::before(const Offer &offer) -> String {
  return (fs::path(stage()) / BEFORE / offer.leaf).string();
}

auto LAUNCHER::STORE::GET::version(const Offer &offer) -> String {
  return named(offer) ? offer.tip : offer.release;
}

auto LAUNCHER::STORE::GET::whole(const Offer &offer, const String &version)
  -> Flag {
  Offer seen = offer;
  const String home = staging(offer);
  const CARTRIDGE::Manifest manifest = CARTRIDGE::MANIFEST::read(home);
  std::error_code slip;
  return verify(seen, home) && (named(offer) || seen.release == version) &&
         fs::exists(CARTRIDGE::MANIFEST::entry(home, manifest), slip);
}

auto LAUNCHER::STORE::PLACE::held(Offer &offer) -> Flag {
  const fs::path home = GET::placed(offer);
  const fs::path kept = GET::before(offer);
  std::error_code slip;
  fs::create_directories(home.parent_path(), slip);
  fs::create_directories(kept.parent_path(), slip);
  if (fs::exists(home, slip) && !moved(home, kept)) return false;
  if (moved(GET::staging(offer), home) && fs::exists(home / MANIFEST, slip))
    return true;
  moved(kept, home);
  return false;
}
