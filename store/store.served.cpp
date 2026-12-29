// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>

#include "../cartridge.hpp"

namespace LAUNCHER::STORE {
namespace {
constexpr STRING::Hot HOST = "ISLANDS_FORGE";
constexpr STRING::Hot RAWS = "raw/";
constexpr Char SLASH = '/';

auto host() -> String {
  const STRING::Hot given = std::getenv(HOST);
  String text = given == nullptr ? String() : String(given);
  if (!text.empty() && text.back() != SLASH) text += SLASH;
  return text;
}

auto branched(const String &path) -> String {
  const auto repository = path.find(SLASH, path.find(SLASH) + 1);
  if (repository == String::npos) return path;
  return path.substr(0, repository + 1) + RAWS + path.substr(repository + 1);
}
}  // namespace
}  // namespace LAUNCHER::STORE

auto LAUNCHER::STORE::GET::served(const String &url) -> String {
  const String own = host();
  if (own.empty()) return url;
  if (url.starts_with(RAW))
    return own + branched(url.substr(String(RAW).size()));
  if (url.starts_with(FORGE)) return own + url.substr(String(FORGE).size());
  return url;
}
