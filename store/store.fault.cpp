// SPDX-License-Identifier: AGPL-3.0-or-later
#include <logger.hpp>

#include "../cartridge.hpp"

namespace LAUNCHER::STORE {
namespace {
constexpr STRING::Hot CATEGORY = "~/launcher/store";
constexpr STRING::Hot STATUS = "HTTP ";

struct Sign {
  STRING::Hot key, piece, meant;
};

constexpr Sign SIGNS[] = {
  {FAULT::NETWORK, "not found", FAULT::ABSENT},
  {FAULT::NETWORK, "could not read Username", FAULT::ABSENT},
  {FAULT::NETWORK, "ermission denied", FAULT::DISK},
  {FAULT::NETWORK, "No space left", FAULT::DISK},
  {FAULT::COMPILE, "No space left", FAULT::DISK}};

auto meant(const String &key, const Vector<String> &lines) -> String {
  for (const Sign &sign : SIGNS) {
    if (sign.key != key) continue;
    for (const String &line : lines)
      if (line.contains(sign.piece)) return sign.meant;
  }
  return key;
}
}  // namespace
}  // namespace LAUNCHER::STORE

void LAUNCHER::STORE::fail(
  Offer &offer, STRING::Hot key, const Vector<String> &lines) {
  if (offer.fault.empty()) offer.fault = meant(key, lines);
  String last;
  for (const String &line : lines) {
    if (line != last)
      LOGGER::get(CATEGORY).error("%s: %s", offer.leaf.c_str(), line.c_str());
    last = line;
  }
}

auto LAUNCHER::STORE::GET::told(const State &state) -> String {
  if (state.parts.empty()) return TEXT::shown(state.key);
  Vector<String> parts;
  for (const String &part : state.parts) parts.push_back(TEXT::shown(part));
  return TEXT::fill(state.key, parts);
}

auto LAUNCHER::STORE::GET::fault(const NETWORK::WEB::Result &answer)
  -> STRING::Hot {
  if (answer.error.starts_with(ARCHIVE::UNWRITTEN)) return FAULT::DISK;
  if (answer.ok) return FAULT::ABSENT;
  return answer.status == SERVED ? FAULT::DAMAGED : FAULT::NETWORK;
}

auto LAUNCHER::STORE::GET::reason(const NETWORK::WEB::Result &answer)
  -> String {
  return answer.error.empty() ? STATUS + std::to_string(answer.status)
                              : answer.error;
}
