// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cinttypes>
#include <cstdio>
#include <ctime>
#include <format>

#include "../cartridge.hpp"
#include "known.internal.hpp"

namespace LAUNCHER::KNOWN {
namespace {
constexpr Integer EPOCH = 1900;
constexpr Integer FIELDS = 5;
constexpr STRING::Hot SCAN = "%4" SCNdFAST32 "-%2" SCNdFAST32 "-%2" SCNdFAST32
                             " %2" SCNdFAST32 ":%2" SCNdFAST32;
constexpr Integer MONTHS = 12, DAYS = 31, HOURS = 24, MINUTES = 60;

auto within(Integer value, Integer first, Integer past) -> Flag {
  return value >= first && value < past;
}
}  // namespace
}  // namespace LAUNCHER::KNOWN

auto LAUNCHER::KNOWN::now() -> Moment {
  const std::time_t time = std::time(nullptr);
  const std::tm *local = std::localtime(&time);
  if (local == nullptr) return {};
  return {
    .year = local->tm_year + EPOCH,
    .month = local->tm_mon + 1,
    .day = local->tm_mday,
    .hour = local->tm_hour,
    .minute = local->tm_min};
}

auto LAUNCHER::KNOWN::written(const Moment &moment) -> String {
  return std::format(
    "{:04}-{:02}-{:02} {:02}:{:02}", moment.year, moment.month, moment.day,
    moment.hour, moment.minute);
}

auto LAUNCHER::KNOWN::parsed(const String &text, Moment &moment) -> Flag {
  Moment read;
  const Integer found = std::sscanf(
    text.c_str(), SCAN, &read.year, &read.month, &read.day, &read.hour,
    &read.minute);
  if (
    found != FIELDS || !within(read.month, 1, MONTHS + 1) ||
    !within(read.day, 1, DAYS + 1) || !within(read.hour, 0, HOURS) ||
    !within(read.minute, 0, MINUTES))
    return false;
  moment = read;
  return true;
}
