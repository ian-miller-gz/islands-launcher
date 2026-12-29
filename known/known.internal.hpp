// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

namespace LAUNCHER::KNOWN {
constexpr STRING::Hot CATEGORY = "~/launcher/known";

inline String checked;

struct Ask {
  String leaf;
  std::shared_ptr<WIRE::Transfer> transfer;
  Flag last = false;
};

inline Vector<String> waiting;
inline std::optional<Ask> current;

void enlist(STORE::Offer &offer);

auto begin(const STORE::Offer &offer, Flag first) -> Ask;
auto heard(Ask &ask, const STORE::Offer &offer, Flag first, Answer &answer)
  -> Flag;

struct Moment {
  Integer year = 0, month = 0, day = 0, hour = 0, minute = 0;
  auto operator<=>(const Moment &) const = default;
};
auto now() -> Moment;
auto written(const Moment &moment) -> String;
auto parsed(const String &text, Moment &moment) -> Flag;
}  // namespace LAUNCHER::KNOWN
