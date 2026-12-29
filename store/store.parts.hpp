// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/manifest.hpp>

namespace LAUNCHER::STORE {
namespace ASSET {
constexpr STRING::Hot PART = ".part.";

struct Amount {
  Whole received = 0, expected = 0;
};

extern const STRING::Hot TAIL;
extern const Flag PACKED, COMPILES;

auto compiles() -> Flag;
auto native(const CARTRIDGE::Manifest &manifest) -> Flag;
auto compiled(const Offer &offer) -> Flag;
auto address(const Offer &offer) -> String;
auto wait(Offer &offer) -> Whole;
void rest();
auto amount() -> Amount;
void sweep();
}  // namespace ASSET

namespace PLACE {
auto held(Offer &offer) -> Flag;
}  // namespace PLACE

namespace ARCHIVE {
constexpr STRING::Hot UNWRITTEN = "cannot write ";

auto unpack(const String &bytes, const String &into, String &error) -> Flag;
}  // namespace ARCHIVE
}  // namespace LAUNCHER::STORE
