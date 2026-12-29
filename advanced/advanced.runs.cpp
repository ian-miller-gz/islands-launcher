// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <ranges>

#include "../cartridge.hpp"
#include "advanced.internal.hpp"

namespace LAUNCHER::ADVANCED::CORES {
namespace {
namespace IDS = LAUNCHER::SETTINGS::IDS;
using LAUNCHER::SETTINGS::document;

constexpr STRING::Hot FIRST = "library.launch", AGAIN = "library.another";
constexpr Float REST = 0.5f;

Float started = -REST;
Vector<Whole> settled;

auto entered(const Row &row) -> Entry {
  return {
    .name = row.name,
    .directory = row.directory,
    .bundle = true,
    .built = row.built};
}

auto youngest(const Row &row, Stage stage) -> const Run * {
  for (const Run &run : runs | std::views::reverse)
    if (run.stage == stage && RUNS::GET::copy(run, row.directory)) return &run;
  return nullptr;
}

auto fell(const Row &row) -> Vector<Whole> {
  Vector<Whole> found;
  for (const Run &run : runs)
    if (run.stage == Stage::FELL && RUNS::GET::copy(run, row.directory))
      found.push_back(run.process);
  return found;
}

auto fallen(const Row &row) -> Flag {
  return std::ranges::any_of(fell(row), [](Whole process) {
    return std::ranges::find(settled, process) == settled.end();
  });
}

auto hindered(const Row &row) -> String {
  if (!row.built) return TEXT::BARRED::UNBUILT;
  return LINE::GET::renewing() ? TEXT::BARRED::ISLANDS : String();
}

auto worn(Flag live) -> GUI::Style {
  return {live ? STYLES::PLACE : STYLES::STILL};
}
}  // namespace
}  // namespace LAUNCHER::ADVANCED::CORES

auto LAUNCHER::ADVANCED::CORES::owns(const Row &row) -> Flag {
  return row.core && row.leaf.empty();
}

auto LAUNCHER::ADVANCED::CORES::told(const Row &row) -> String {
  if (!owns(row)) return {};
  if (const String reason = hindered(row); !reason.empty()) return reason;
  if (youngest(row, Stage::STARTING)) return TEXT::RUNS::STARTING;
  if (youngest(row, Stage::RUNNING)) return TEXT::RUNS::RUNNING;
  return fallen(row) ? String(TEXT::RUNS::FELL) : String();
}

void LAUNCHER::ADVANCED::CORES::launch() {
  const Row row = GET::picked();
  const Float now = CLOCK::GET::elapsed();
  if (!owns(row) || now - started < REST) return;
  started = now;
  const Vector<Whole> late = fell(row);
  settled.insert(settled.end(), late.begin(), late.end());
  LIBRARY::start(entered(row));
}

void LAUNCHER::ADVANCED::CORES::stop() {
  const Row row = GET::picked();
  const Run *run = youngest(row, Stage::RUNNING);
  if (owns(row) && run != nullptr) ENDINGS::stop(run->process);
}

void LAUNCHER::ADVANCED::CORES::refresh(const Row &row) {
  const Flag shown = owns(row);
  show(document, IDS::CORELAUNCH, shown);
  show(document, IDS::CORESTOP, shown);
  if (!shown) return;
  const Flag again = RUNS::GET::standing(row.directory);
  GUI::set(
    document, IDS::CORELAUNCH, GUI::Text{TEXT::get(again ? AGAIN : FIRST)});
  GUI::set(document, IDS::CORELAUNCH, worn(hindered(row).empty()));
  GUI::set(document, IDS::CORESTOP, GUI::Text{TEXT::get(TEXT::RUNS::STOP)});
  GUI::set(
    document, IDS::CORESTOP, worn(youngest(row, Stage::RUNNING) != nullptr));
}
