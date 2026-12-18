# Comments of labs/dotio/include/dotio/presentation/hud_file.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/presentation/hud_file.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// Where the player put Dotio's HUD (SMB-M87/Kinetra-Lab#943): the small map's and the bars'
````

Before: `namespace dotio {`

## Line 12

````cpp
/// places, opacity and whether the map is minimized, kept in Dotio's own file. Read and saved
````

Before: `namespace dotio {`

## Line 13

````cpp
/// only while the set given (kinetra_lab::saved_settings by default) holds
````

Before: `namespace dotio {`

## Line 14

````cpp
/// kinetra_lab::SavedSetting::dotio_hud.
````

Before: `namespace dotio {`

## Line 17

````cpp
/// The least opacity of a HUD element, so a faded element can still be found; and the step its
````

Before: `inline constexpr float least_hud_opacity = 0.3f, hud_opacity_step = 0.1f;`

## Line 18

````cpp
/// opacity is counted in.
````

Before: `inline constexpr float least_hud_opacity = 0.3f, hud_opacity_step = 0.1f;`

## Line 21

````cpp
/// The opacity after `opacity` on a press of an opacity button: three hud_opacity_step lower,
````

Before: `constexpr float next_hud_opacity(float opacity) {`

## Line 22

````cpp
/// and back to 1 where that would go below least_hud_opacity, so 1, 0.7, 0.4, 1.
````

Before: `constexpr float next_hud_opacity(float opacity) {`

## Line 24

````cpp
// Stepped to the ladder's own values, so the steps never drift: a saved opacity off the
````

Before: `if (opacity > 1 - 1.5f * hud_opacity_step)`

## Line 25

````cpp
// ladder goes to the rung after the nearest one (0.8 to 0.4, 0.5 to 1).
````

Before: `if (opacity > 1 - 1.5f * hud_opacity_step)`

## Line 33

````cpp
/// One movable element of the HUD: where it sits, or nothing for its automatic place (today's
````

Before: `struct HudPlace {`

## Line 34

````cpp
/// layout), and how opaque it draws, least_hud_opacity to 1.
````

Before: `struct HudPlace {`

## Line 41

````cpp
/// The places of Dotio's movable HUD: the small map (MAP) and the bars (health, mana and bullet
````

Before: `struct HudPlaces {`

## Line 42

````cpp
/// speed as one group). The default is the automatic layout at full opacity.
````

Before: `struct HudPlaces {`

## Line 45

````cpp
/// Whether the small map shows only its title row.
````

Before: `bool map_minimized{};`

## Line 51

````cpp
/// The store entry that holds the HUD's places.
````

Before: `inline constexpr std::string_view hud_entry = "dotio/hud.json";`

## Line 54

````cpp
/// The format of the HUD's places, `dotio.hud`, version 1: `data` holds `map` and `bars`, each
````

Before: `[[nodiscard]] const kinetra_lab::Document &hud_format();`

## Line 55

````cpp
/// with `opacity` and, when moved, `anchor` (one of `top_left` to `bottom_right`) and `offset`
````

Before: `[[nodiscard]] const kinetra_lab::Document &hud_format();`

## Line 56

````cpp
/// (`[x, y]` in panel pixels); `map` also holds `minimized`.
````

Before: `[[nodiscard]] const kinetra_lab::Document &hud_format();`

## Line 59

````cpp
/// The HUD's saved places, or the automatic ones: when `which` does not hold them, when there is
````

Before: `[[nodiscard]] HudPlaces saved_hud(kinetra_lab::Store &store,`

## Line 60

````cpp
/// no file or a newer build's, or when the file does not decode (then set aside as
````

Before: `[[nodiscard]] HudPlaces saved_hud(kinetra_lab::Store &store,`

## Line 61

````cpp
/// `<entry>.unreadable`).
````

Before: `[[nodiscard]] HudPlaces saved_hud(kinetra_lab::Store &store,`

## Line 64

````cpp
/// Saves `places` when `which` holds them and they differ from those in `store`; returns whether
````

Before: `bool save_hud(kinetra_lab::Store &store, const HudPlaces &places,`

## Line 65

````cpp
/// it wrote. A newer build's file is kept, and so is a broken one the store had no room to set
````

Before: `bool save_hud(kinetra_lab::Store &store, const HudPlaces &places,`

## Line 66

````cpp
/// aside. Throws std::invalid_argument for an opacity outside least_hud_opacity to 1.
````

Before: `bool save_hud(kinetra_lab::Store &store, const HudPlaces &places,`

## Line 70

````cpp
// namespace dotio
````
