// SPDX-License-Identifier: AGPL-3.0-or-later
#include <logger.hpp>

#include <cartridge.hpp>

#include "../cartridge.hpp"
#include "back.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::BACK {
namespace {
constexpr STRING::Hot CATEGORY = "~/launcher/back";
constexpr STRING::Hot RELEASED = "release", NEEDED = "islands";

constexpr Float PERIOD = 0.25f;

struct Known {
  Float asked = 0;
  fs::file_time_type time = {};
  String entry;
  Bundle bundle;
};

Map<String, Known> known;

auto stated(const CARTRIDGE::Manifest &manifest, STRING::Hot key) -> String {
  const auto found = manifest.keys.find(key);
  return found == manifest.keys.end() ? String() : found->second;
}

auto learned(const String &folder, fs::file_time_type time) -> Known {
  const CARTRIDGE::Manifest manifest = CARTRIDGE::MANIFEST::read(folder);
  const Flag fit = manifest.version == CARTRIDGE::VERSION;
  return {
    .time = time,
    .entry = fit ? CARTRIDGE::MANIFEST::entry(folder, manifest) : String(),
    .bundle = {
      .release = stated(manifest, RELEASED),
      .engine = stated(manifest, NEEDED)}};
}

void look(const fs::path &folder, Known &held) {
  std::error_code slip;
  const auto time = fs::last_write_time(folder / MANIFEST, slip);
  if (slip)
    held = {};
  else if (held.time != time)
    held = learned(folder.string(), time);
  held.asked = CLOCK::GET::elapsed();
  held.bundle.whole = !held.entry.empty() && fs::exists(held.entry, slip);
}
}  // namespace
}  // namespace LAUNCHER::BACK

auto LAUNCHER::BACK::seats(const String &leaf) -> Seats {
  const STORE::Offer offer = {.leaf = leaf};
  return {
    .home = STORE::GET::placed(offer),
    .kept = STORE::GET::before(offer),
    .swap = fs::path(STORE::GET::stage()) / SWAP / leaf};
}

auto LAUNCHER::BACK::read(const fs::path &folder) -> Bundle {
  const auto [at, fresh] = known.try_emplace(folder.string());
  Known &held = at->second;
  if (fresh || CLOCK::GET::elapsed() - held.asked >= PERIOD) look(folder, held);
  return held.bundle;
}

void LAUNCHER::BACK::lapse() { known.clear(); }

auto LAUNCHER::BACK::moved(const fs::path &from, const fs::path &into) -> Flag {
  std::error_code slip;
  lapse();
  fs::rename(from, into, slip);
  if (slip)
    LOGGER::get(CATEGORY).error(
      "%s is not moved to %s: %s", from.string().c_str(), into.string().c_str(),
      slip.message().c_str());
  return !slip;
}
