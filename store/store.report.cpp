// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "../cartridge.hpp"

namespace fs = std::filesystem;
using LAUNCHER::STORE::Offer;

auto LAUNCHER::STORE::GET::manifest(const Offer &offer, const String &revision)
  -> String {
  const String forge = FORGE, address = root(offer.repository);
  if (address.starts_with(forge))
    return served(
      RAW + address.substr(forge.size()) + "/" + revision + "/" + MANIFEST);
  return (fs::path(offer.repository) / MANIFEST).string();
}

auto LAUNCHER::STORE::GET::staging(const Offer &offer) -> String {
  return (fs::path(stage()) / offer.leaf).string();
}

auto LAUNCHER::STORE::GET::scratch(const Offer &offer) -> String {
  return (fs::path(stage()) / KNOWN::SCRATCH / offer.leaf).string();
}
