// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <filesystem>

namespace LAUNCHER {

enum class Stage {
  STARTING,
  RUNNING,
  CLOSED,
  FELL
};

struct Run {
  using Moment = std::filesystem::file_time_type;

  Whole process = 0;
  String name;
  String directory;
  String log;
  Stage stage = Stage::STARTING;
  Whole leader = 0;
  Flag cleared = false;
  Float asked = 0;
  Flag cut = false;
  Flag gone = false;
  Moment since = {};
};

inline Vector<Run> runs;

auto launch(const Entry &entry, Whole leader) -> Whole;

auto stop(Whole process) -> Flag;

namespace RUNS {
constexpr Float PATIENCE = 10.0f;

void poll();

void watch();

void claim(Run &run, const String &path);

void drop(Whole process);

void succeed();

void clear(Whole process);

auto end(Whole process) -> Flag;

void again(Whole process);

namespace GET {
auto run(Whole process) -> const Run *;

auto closing(const Run &run) -> Flag;
auto stuck(const Run &run) -> Flag;
auto stalled(const Run &run) -> Flag;

auto log(const Run &run) -> String;

auto next(const String &directory) -> String;

auto wrote(const Run &run) -> Flag;

auto source(const Run &run) -> Entry;
auto alone() -> Flag;

auto over(const Run &run) -> Flag;

auto standing() -> Whole;

auto called() -> String;

auto standing(const String &directory) -> Flag;

auto copy(const Run &run, const String &directory) -> Flag;
auto within(const Run &run, const String &directory) -> Flag;

auto count(const String &directory) -> Whole;
}  // namespace GET
}  // namespace RUNS
}  // namespace LAUNCHER
