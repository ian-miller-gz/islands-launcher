// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::STORE::GET {
auto list() -> String;
auto home() -> String;
auto stage() -> String;
auto leaf(const String &repository) -> String;
auto alike(const String &one, const String &other) -> Flag;
auto seatable(const String &leaf) -> Flag;
auto taken(const String &repository) -> Flag;
auto root(const String &repository) -> String;
auto steps() -> const Vector<Step> &;
auto places() -> const Vector<Step> &;
auto step() -> String;
auto running() -> Flag;
auto walking(const Vector<Step> &steps) -> Flag;
auto told(const State &state) -> String;
auto fault(const NETWORK::WEB::Result &answer) -> STRING::Hot;
auto reason(const NETWORK::WEB::Result &answer) -> String;
auto links() -> Vector<String>;
auto staging(const Offer &offer) -> String;
auto scratch(const Offer &offer) -> String;
auto manifest(const Offer &offer, const String &revision) -> String;
auto working(const Offer &offer) -> Flag;
auto fetching() -> Flag;
auto placed(const Offer &offer) -> String;
auto before(const Offer &offer) -> String;
auto version(const Offer &offer) -> String;
auto whole(const Offer &offer, const String &version) -> Flag;
auto served(const String &url) -> String;
}  // namespace LAUNCHER::STORE::GET
