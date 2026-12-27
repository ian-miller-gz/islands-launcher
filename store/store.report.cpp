// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>
#include <logger.hpp>

#include <cartridge.hpp>
#include <common/platform/selection.hpp>

#include "../cartridge.hpp"

namespace fs = std::filesystem;
using LAUNCHER::STORE::Offer;

namespace LAUNCHER::STORE {
namespace {
constexpr STRING::Hot CATEGORY = "~/launcher/store";
constexpr STRING::Hot RELEASED = "release";
constexpr STRING::Hot ISLANDS = "islands";
#if SR_PLATFORM == SR_WINDOWS
constexpr STRING::Hot AXIS = "platform", NATIVE = "windows";
#endif

auto row(const CARTRIDGE::Manifest &manifest, STRING::Hot key) -> String {
  const auto found = manifest.keys.find(key);
  return found != manifest.keys.end() ? found->second : String();
}

auto address(const String &repository, const String &revision) -> String {
  namespace STORE = LAUNCHER::STORE;
  const String forge = STORE::FORGE;
  const String root = STORE::GET::root(repository);
  if (root.starts_with(forge))
    return STORE::RAW + root.substr(forge.size()) + "/" + revision + "/" +
           LAUNCHER::MANIFEST;
  return (fs::path(repository) / LAUNCHER::MANIFEST).string();
}

auto fetched(const Offer &offer, String &report) -> Flag {
  namespace STORE = LAUNCHER::STORE;
  if (offer.repository.find(STORE::SCHEME) == String::npos) {
    IO::STREAMS::Input in(address(offer.repository, STORE::REVISION));
    if (!in) return false;
    report.assign(std::istreambuf_iterator<Char>(in), {});
    return true;
  }
  NETWORK::WEB::Result answer =
    NETWORK::WEB::get(address(offer.repository, STORE::GET::branch(offer)));
  if (!answer.ok || answer.status != STORE::SERVED)
    answer = NETWORK::WEB::get(address(offer.repository, STORE::REVISION));
  report = answer.body;
  return answer.ok && answer.status == STORE::SERVED;
}

auto here(const CARTRIDGE::Manifest &manifest) -> Flag {
#if SR_PLATFORM == SR_WINDOWS
  for (const CARTRIDGE::Demand &demand : manifest.demands) {
    if (demand.axis != AXIS) continue;
    const Vector<String> &named = demand.values;
    return std::find(named.begin(), named.end(), NATIVE) != named.end();
  }
#endif
  (void)manifest;
  return true;
}

auto staging(const Offer &offer) -> String {
  return (fs::path(LAUNCHER::STORE::GET::stage()) / offer.leaf).string();
}
}  // namespace
}  // namespace LAUNCHER::STORE

auto LAUNCHER::STORE::report(Offer &offer) -> Flag {
  String text;
  offer.state.clear();
#if SR_PLATFORM != SR_WINDOWS
  std::error_code reached;
  if (GET::reached(offer))
    return fs::exists(fs::path(staging(offer)) / LAUNCHER::MANIFEST, reached);
#endif
  if (GET::named(offer) || !fetched(offer, text)) {
    offer.state = UNREACHED;
    return false;
  }
  const fs::path home = staging(offer);
  std::error_code slip;
  fs::create_directories(home, slip);
  IO::STREAMS::Output out((home / LAUNCHER::MANIFEST).string());
  out << text;
  if (!out.good())
    LOGGER::get(CATEGORY).error(
      "%s: cannot write %s", offer.leaf.c_str(),
      (home / LAUNCHER::MANIFEST).string().c_str());
  return out.good();
}

auto LAUNCHER::STORE::verify(Offer &offer) -> Flag {
  const CARTRIDGE::Manifest manifest =
    CARTRIDGE::MANIFEST::read(staging(offer));
  if (
    manifest.name.empty() || manifest.entry.empty() ||
    manifest.version != CARTRIDGE::VERSION) {
    offer.state = REFUSED;
    return false;
  }
  offer.name = manifest.name;
  offer.entry = manifest.entry;
  offer.release = row(manifest, RELEASED);
  offer.engine = row(manifest, ISLANDS);
  if (here(manifest)) return true;
  offer.state = ELSEWHERE;
  return false;
}

auto LAUNCHER::STORE::GET::staging(const Offer &offer) -> String {
  return LAUNCHER::STORE::staging(offer);
}
