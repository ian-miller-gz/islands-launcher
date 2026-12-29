// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER {

struct Entry {
  String name;
  String summary;
  String directory;
  Flag bundle = false;
  Flag built = false;
  String release;
  Whole depth = 0;
  Flag open = false;
  Flag last = false;
};

struct Control {
  String id;
  String label;
  String summary;
  String runs;
  Flag on = false;
  Flag ready = false;
};

constexpr STRING::Hot HOME = "cartridges";
constexpr STRING::Hot MANIFEST = "manifest.yaml";

inline String location = HOME;
inline Vector<Entry> entries;
inline String chosen;

void scan();
void identify(Entry &entry);
auto list(const String &directory, Whole depth) -> Vector<Entry>;
void choose(Whole entry);
void toggle(Vector<Entry> &rows, Whole entry);
void toggle(Whole entry);


namespace GET {
auto bare(const String &line) -> String;
auto picked() -> Whole;
auto leaf(const String &directory) -> String;
auto named(const String &directory) -> String;
}  // namespace GET
}  // namespace LAUNCHER
