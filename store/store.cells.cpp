// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::STORE {
namespace {
auto followed(const Offer &offer) -> String {
  const String line = LINE::GET::line(offer.leaf);
  if (offer.release.empty() || line == LINE::STABLE) return {};
  return LINE::GET::called(line);
}
}  // namespace
}  // namespace LAUNCHER::STORE

auto LAUNCHER::STORE::GET::lead() -> Whole {
  return LINE::GET::stands() ? 1 : 0;
}

auto LAUNCHER::STORE::GET::rows() -> Whole { return lead() + offers.size(); }

auto LAUNCHER::STORE::GET::leaf(Whole at) -> String {
  if (at >= rows()) return {};
  return at < lead() ? String(LINE::ITEM) : offers[at - lead()].leaf;
}

auto LAUNCHER::STORE::GET::seated(Whole at) -> String {
  return leaf(SEATS::above + at);
}

auto LAUNCHER::STORE::GET::cells(Whole at) -> Cells {
  if (at >= rows()) return {};
  if (at < lead()) return LINE::GET::cells();
  const Offer &offer = offers[at - lead()];
  return {
    .leaf = offer.leaf,
    .name = called(at - lead()),
    .detail = offer.description,
    .held = offer.held,
    .offered = offer.release,
    .line = followed(offer)};
}
