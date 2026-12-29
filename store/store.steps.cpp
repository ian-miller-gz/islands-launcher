// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>
#include <logger.hpp>

#include <cartridge.hpp>

#include "../cartridge.hpp"

namespace fs = std::filesystem;
using LAUNCHER::STORE::Offer;

namespace LAUNCHER::STORE {
namespace {
constexpr STRING::Hot CATEGORY = "~/launcher/store";
constexpr STRING::Hot SOURCE = "cartridge.cpp";

using LAUNCHER::STORE::GET::staging;

auto cloning(const Offer &offer) -> String {
  if (offer.packed) return {};
  std::error_code slip;
  if (
    GET::reached(offer) && !STAGE::marked(offer) &&
    fs::exists(fs::path(staging(offer)) / SOURCE, slip))
    return {};
  return LAUNCHER::STORE::GET::staged(offer);
}

auto building(const Offer &offer) -> String {
  return offer.packed ? String() : LAUNCHER::STORE::STAGE::build(offer);
}

auto delivered(
  const Offer &offer, const String &home, const CARTRIDGE::Manifest &manifest)
  -> Flag {
  std::error_code slip;
  return !offer.packed ||
         fs::exists(CARTRIDGE::MANIFEST::entry(home, manifest), slip);
}

auto checked(Offer &offer) -> Flag {
  const String home = staging(offer);
  const CARTRIDGE::Manifest manifest = CARTRIDGE::MANIFEST::read(home);
  std::error_code slip;
  if (!fitted(offer)) return false;
  return manifest.name == offer.name && manifest.entry == offer.entry &&
         manifest.version == CARTRIDGE::VERSION &&
         fs::exists(fs::path(home) / SOURCE, slip) &&
         delivered(offer, home, manifest);
}

auto confirmed(Offer &offer) -> Flag {
  LAUNCHER::STORE::installed(offer);
  if (!offer.installed)
    return note(GET::placed(offer) + ": does not stand"), false;
  LAUNCHER::LINE::mark(offer.leaf, offer.tip);
  LAUNCHER::BACK::forget(offer.leaf);
  LOGGER::get(CATEGORY).info(
    "%s: installed %s", offer.leaf.c_str(), GET::placed(offer).c_str());
  LAUNCHER::scan();
  return true;
}
}  // namespace
}  // namespace LAUNCHER::STORE

auto LAUNCHER::STORE::quiet(const Offer &) -> String { return {}; }

auto LAUNCHER::STORE::ended(Offer &) -> Flag { return true; }

auto LAUNCHER::STORE::GET::steps() -> const Vector<Step> & {
  static const Vector<Step> packed = {
    {ASKING, quiet, ended, KNOWN::wait, FAULT::NETWORK},
    {FETCHING, quiet, ended, ASSET::wait, FAULT::NETWORK},
    {CHECKING, quiet, checked, nullptr, FAULT::REFUSED},
  };
  static const Vector<Step> compiled = {
    packed[0],
    packed[1],
    {FETCHING, cloning, ended, nullptr, FAULT::NETWORK},
    packed[2],
    {COMPILING, building, ended, nullptr, FAULT::COMPILE},
  };
  return ASSET::compiles() ? compiled : packed;
}

auto LAUNCHER::STORE::GET::places() -> const Vector<Step> & {
  static const Vector<Step> walk = {
    {PLACING, quiet, PLACE::held, nullptr, FAULT::FILES},
    {PLACING, quiet, confirmed, nullptr, FAULT::FILES},
  };
  return walk;
}
