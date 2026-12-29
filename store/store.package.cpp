// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "../cartridge.hpp"

namespace fs = std::filesystem;

auto LAUNCHER::STORE::ASSET::compiles() -> Flag { return COMPILES; }

auto LAUNCHER::STORE::ASSET::compiled(const Offer &offer) -> Flag {
  if (!COMPILES) return false;
  return !PACKED || offer.release.empty() || GET::reached(offer);
}

auto LAUNCHER::STORE::ASSET::address(const Offer &offer) -> String {
  return GET::root(offer.repository) + RELEASES + offer.release + "/" +
         offer.leaf + "-" + offer.release + TAIL;
}

void LAUNCHER::STORE::ASSET::sweep() {
  Vector<fs::path> parts;
  std::error_code slip;
  for (const auto &at : fs::directory_iterator(GET::stage(), slip))
    if (at.path().filename().string().contains(PART))
      parts.push_back(at.path());
  for (const fs::path &part : parts) fs::remove_all(part, slip);
}
