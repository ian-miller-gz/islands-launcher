// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "line.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::LINE::INSTALLER {
namespace {
constexpr STRING::Hot PACKAGE = "islands-", SUM = ".sha256";
constexpr STRING::Hot PACKAGES =
  "ian-miller-gz/islands-packages/releases/download/";
constexpr Char BETWEEN = '-';

auto within(const fs::path &folder) -> Vector<fs::path> {
  Vector<fs::path> found;
  std::error_code slip;
  for (fs::directory_iterator at(folder, slip), end; !slip && at != end;
       at.increment(slip))
    found.push_back(at->path());
  return found;
}

auto package() -> fs::path {
  for (const fs::path &work : within(folder()))
    for (const fs::path &file : within(work)) {
      const String name = file.filename().string();
      if (name.starts_with(PACKAGE) && !name.ends_with(SUM)) return file;
    }
  return {};
}

auto address(const String &name) -> String {
  const String rest = name.substr(String(PACKAGE).size());
  return STORE::GET::served(
    String(STORE::FORGE) + PACKAGES + rest.substr(0, rest.find(BETWEEN)) + "/" +
    name);
}

void ask(const String &name) {
  job.size = std::make_shared<WIRE::Transfer>();
  job.size->url = address(name);
  WIRE::send(job.size, true);
}
}  // namespace
}  // namespace LAUNCHER::LINE::INSTALLER

void LAUNCHER::LINE::INSTALLER::weigh() {
  const fs::path file = package();
  if (file.empty()) return;
  std::error_code slip;
  const auto bytes = fs::file_size(file, slip);
  if (slip) return;
  job.amount.received = static_cast<Whole>(bytes);
  job.loaded = fs::exists(file.string() + SUM, slip);
  if (!job.size) return ask(file.filename().string());
  NETWORK::WEB::Watch &watch = job.size->watch;
  const Whole stated = watch.expected;
  if (stated == 0 && watch.received > 0) watch.stopped = true;
  if (stated == 0 || stated < job.amount.received) return;
  job.amount.expected = stated;
  watch.stopped = true;
}
