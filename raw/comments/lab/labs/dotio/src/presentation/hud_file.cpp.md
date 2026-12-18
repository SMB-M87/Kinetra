# Comments of labs/dotio/src/presentation/hud_file.cpp

Raw material, not published: the comments removed from `labs/dotio/src/presentation/hud_file.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// The anchors' names in the file, in ui::Anchor's order.
````

Before: `constexpr std::array<const char *, ui::anchor_count> anchor_keys{`

## Line 40

````cpp
/// The place in `data`, an object; throws std::invalid_argument for what it does not know.
````

Before: `HudPlace place_from(const nlohmann::json &data) {`

## Line 73

````cpp
/// The saved places, and whether the file did not decode.
````

Before: `struct Loaded {`

## Line 99

````cpp
// Without room for the copy the entry stays where it is; save_hud then keeps it.
````

Before: `(void)kinetra_lab::Document::set_aside(store, hud_entry);`

## Line 105

````cpp
// namespace
````

Before: `const kinetra_lab::Document &hud_format() {`

## Line 123

````cpp
// An absent file reads as the automatic places, which need no file either.
````

Before: `if (loaded.places == places && !loaded.unreadable)`

## Line 126

````cpp
// A file that does not decode is set aside first; one the store had no room to set aside
````

Before: `if (loaded.unreadable && store.read(hud_entry))`

## Line 127

````cpp
// is still there, and is never written over. Document::write keeps a newer build's file.
````

Before: `if (loaded.unreadable && store.read(hud_entry))`

## Line 133

````cpp
// namespace dotio
````
