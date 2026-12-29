// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::STORE {
struct Cells {
  String leaf;
  String name, detail;
  String held, offered;
  String line;
};

namespace GET {
auto lead() -> Whole;
auto rows() -> Whole;
auto leaf(Whole at) -> String;
auto seated(Whole at) -> String;
auto cells(Whole at) -> Cells;
}  // namespace GET
}  // namespace LAUNCHER::STORE
