# Comments of tools/capture/include/capture/stills.h

Raw material, not published: the comments removed from `tools/capture/include/capture/stills.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// The size of a launcher still, in pixels: a card's picture slot at a 1080p window.
````

Before: `inline constexpr int still_width = 480, still_height = 270;`

## Line 15

````cpp
/// One card of the launcher that shows a still: the still's name (launcher::still_name()) and
````

Before: `struct StillCard {`

## Line 16

````cpp
/// the configuration of `variant` the card starts.
````

Before: `struct StillCard {`

## Line 23

````cpp
/// Every card of the launcher's lab pages that starts a configuration, in the launcher's
````

Before: `std::vector<StillCard> still_cards();`

## Line 24

````cpp
/// order: Demo's scenes, Dotio's difficulties, i4sim's catalog and Evo's worlds.
````

Before: `std::vector<StillCard> still_cards();`

## Line 27

````cpp
/// Renders the still of each card of still_cards() whose name is in `names`, or of every card
````

Before: `void write_stills(const std::filesystem::path &directory, std::span<const std::string> names);`

## Line 28

````cpp
/// when `names` is empty, as `<name>.png` in `directory`, which is created if missing: the
````

Before: `void write_stills(const std::filesystem::path &directory, std::span<const std::string> names);`

## Line 29

````cpp
/// session at capture_seed, a few seconds in, its world without the lab's own UI, at
````

Before: `void write_stills(const std::filesystem::path &directory, std::span<const std::string> names);`

## Line 30

````cpp
/// still_width × still_height. Prints each file's name. Throws std::invalid_argument for a
````

Before: `void write_stills(const std::filesystem::path &directory, std::span<const std::string> names);`

## Line 31

````cpp
/// name that no card has.
````

Before: `void write_stills(const std::filesystem::path &directory, std::span<const std::string> names);`

## Line 33

````cpp
// namespace capture
````
