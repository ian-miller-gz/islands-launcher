// SPDX-License-Identifier: AGPL-3.0-or-later
#include <common.hpp>
#include <filesystem>

#include "../cartridge.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::STORE {
namespace {
constexpr Char SEPARATOR = '/';
constexpr STRING::Hot SEPARATORS = "/:";
}  // namespace
}  // namespace LAUNCHER::STORE

auto LAUNCHER::STORE::GET::home() -> String {
  if (COMMON::STATE == COMMON::HOME) return String(HOME);
  return (fs::path(COMMON::STATE) / HOME).string();
}

auto LAUNCHER::STORE::GET::stage() -> String {
  if (COMMON::STATE == COMMON::HOME) return String(STAGING);
  return (fs::path(COMMON::STATE) / STAGING).string();
}

auto LAUNCHER::STORE::GET::root(const String &repository) -> String {
  String kept = repository;
  while (kept.size() > 1 && kept.back() == SEPARATOR) kept.pop_back();
  if (kept.ends_with(SUFFIX)) kept.resize(kept.size() - String(SUFFIX).size());
  return kept;
}

auto LAUNCHER::STORE::GET::leaf(const String &repository) -> String {
  const String prefix = PREFIX;
  const String kept = root(repository);
  const auto cut = kept.find_last_of(SEPARATORS);
  const String last = cut == String::npos ? kept : kept.substr(cut + 1);
  return last.starts_with(prefix) ? last.substr(prefix.size()) : last;
}
