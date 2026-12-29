// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cctype>

#include "../cartridge.hpp"
#include "catalog.internal.hpp"

static auto lowered(Char letter) -> Char {
  return static_cast<Char>(std::tolower(LAUNCHER::GET::octet(letter)));
}

static auto before(const String &left, const String &right) -> Flag {
  Whole here = 0, there = 0;
  while (here < left.size() && there < right.size()) {
    if (std::isdigit(left[here]) && std::isdigit(right[there])) {
      Whole first = 0, second = 0;
      for (; here < left.size() && std::isdigit(left[here]); here += 1)
        first = first * 10 + static_cast<Whole>(left[here] - '0');
      for (; there < right.size() && std::isdigit(right[there]); there += 1)
        second = second * 10 + static_cast<Whole>(right[there] - '0');
      if (first != second) return first < second;
      continue;
    }
    const Char first = ::lowered(left[here]), second = ::lowered(right[there]);
    if (first != second) return first < second;
    here += 1;
    there += 1;
  }
  return left.size() - here < right.size() - there;
}

auto LAUNCHER::ordered(const Entry &left, const Entry &right) -> Flag {
  if (left.bundle != right.bundle) return right.bundle;
  return ::before(left.name, right.name);
}
