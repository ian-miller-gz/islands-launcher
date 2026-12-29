// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>
#include <utility>

#include "../cartridge.hpp"
#include "known.internal.hpp"

namespace fs = std::filesystem;
using LAUNCHER::STORE::Offer;

namespace LAUNCHER::KNOWN {
namespace {
constexpr Whole REFUSAL = 1;
constexpr STRING::Hot FOREIGN = "the manifest names other systems";
constexpr STRING::Hot UNREAD = "the manifest is not for this engine";
constexpr STRING::Hot SILENT = "git brought no manifest";
constexpr STRING::Hot PAGED = "a page came in place of the manifest";

std::optional<Ask> own;
Flag probed = false;

auto refused(Offer &offer, STRING::Hot fault, const String &line) -> Whole {
  offer.fault = fault;
  STORE::note(line);
  return REFUSAL;
}

auto settled(Offer &offer, const String &folder) -> Whole {
  const Flag verified = STORE::verify(offer, folder);
  keep();
  if (!verified && offer.state.key == STORE::ELSEWHERE)
    return refused(offer, STORE::FAULT::ABSENT, FOREIGN);
  if (!verified) return refused(offer, STORE::FAULT::REFUSED, UNREAD);
  if (STORE::fitted(offer)) return 0;
  offer.fault = STORE::FAULT::REFUSED;
  return REFUSAL;
}

auto cloned(Offer &offer) -> Whole {
  if (offer.reaching) return ISLANDS::SELECT::NONE;
  const String folder = STORE::GET::staging(offer);
  std::error_code slip;
  const Flag stands = fs::exists(fs::path(folder) / MANIFEST, slip);
  if (!stands && !std::exchange(probed, true)) {
    offer.reaching = true;
    return ISLANDS::SELECT::NONE;
  }
  if (!stands) return refused(offer, STORE::FAULT::NETWORK, SILENT);
  return settled(offer, folder);
}

auto fetched(Offer &offer) -> Whole {
  if (!own) own = begin(offer, true);
  Answer answer = Answer::NONE;
  if (!heard(*own, offer, true, answer)) return ISLANDS::SELECT::NONE;
  if (answer == Answer::SERVED)
    return settled(offer, STORE::GET::scratch(offer));
  if (answer == Answer::FOREIGN)
    return refused(offer, STORE::FAULT::NETWORK, PAGED);
  const NETWORK::WEB::Result &said = own->transfer->answer;
  return refused(offer, STORE::GET::fault(said), STORE::GET::reason(said));
}
}  // namespace
}  // namespace LAUNCHER::KNOWN

auto LAUNCHER::KNOWN::wait(Offer &offer) -> Whole {
  const Whole status =
    STORE::GET::probed(offer) ? cloned(offer) : fetched(offer);
  if (status != ISLANDS::SELECT::NONE) rest();
  return status;
}

void LAUNCHER::KNOWN::rest() {
  if (own) own->transfer->watch.stopped = true;
  own.reset();
  probed = false;
}
