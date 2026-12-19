# Comments of tools/capture/src/scenes/shorts.cpp

Raw material, not published: the comments removed from `tools/capture/src/scenes/shorts.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 21

````cpp
/// Debug-menu rows, by label, clicked in this order.
````

Before: `using Clicks = std::span<const std::string_view>;`

## Line 24

````cpp
/// Length of a Demo pair: thirty seconds, as long as a comparison short, so the two clips
````

Before: `constexpr int demo_frames = 450;`

## Line 25

````cpp
/// never stand still under its voice.
````

Before: `constexpr int demo_frames = 450;`

## Line 28

````cpp
/// Window size of every shorts clip: the gallery clips', so a short crops them alike.
````

Before: `constexpr int width = 960, height = 540;`

## Line 31

````cpp
/// Clicks `layers` and then `labels` in the debug menu, opened and closed around them, as the
````

Before: `void menu(Stage &stage, Clicks layers, Clicks labels) {`

## Line 32

````cpp
/// first steps of a session. Both clips of a pair click as many rows, so they record from the same step; the
````

Before: `void menu(Stage &stage, Clicks layers, Clicks labels) {`

## Line 33

````cpp
/// clip that keeps the rule clicks the section twice (open, close) or chooses the value the
````

Before: `void menu(Stage &stage, Clicks layers, Clicks labels) {`

## Line 34

````cpp
/// row already has.
````

Before: `void menu(Stage &stage, Clicks layers, Clicks labels) {`

## Line 44

````cpp
/// No layer changed: the showcase's own debug view.
````

Before: `constexpr std::array<std::string_view, 0> own_layers{};`

## Line 46

````cpp
/// The AIDS layer for every body, without SENSING, whose squares would cover a small floor:
````

Before: `constexpr std::array<std::string_view, 5> aids{"LAYERS", "AIDS", "SENSING", "ALL BODIES", "LAYERS"};`

## Line 47

````cpp
/// whom each one answers (ENCOUNTER), the velocity it wants (WANTED) and its trail. The
````

Before: `constexpr std::array<std::string_view, 5> aids{"LAYERS", "AIDS", "SENSING", "ALL BODIES", "LAYERS"};`

## Line 48

````cpp
/// section is closed again, so the rows after it are where they were.
````

Before: `constexpr std::array<std::string_view, 5> aids{"LAYERS", "AIDS", "SENSING", "ALL BODIES", "LAYERS"};`

## Line 51

````cpp
/// Records `frames` of Demo's showcase `scenario` after `layers` and `labels` in the debug
````

Before: `void demo_clip(Stage &stage, demo::Scenario scenario, int frames, Clicks layers, Clicks labels) {`

## Line 52

````cpp
/// menu. A showcase starts in Debug Mode, with its route lines, as the gallery's clips show it.
````

Before: `void demo_clip(Stage &stage, demo::Scenario scenario, int frames, Clicks layers, Clicks labels) {`

## Line 59

````cpp
/// Demo with reciprocal avoidance, the default, and with legacy steering instead.
````

Before: `constexpr std::array<std::string_view, 3> reciprocal{"MOTION", "AVOIDANCE", "RECIPROCAL"};`

## Line 62

````cpp
/// i4sim: the TRAFFIC section opened and closed, or one of its rules switched off; and the
````

Before: `constexpr std::array<std::string_view, 2> traffic{"TRAFFIC", "TRAFFIC"};`

## Line 63

````cpp
/// profile chosen again, or the original one.
````

Before: `constexpr std::array<std::string_view, 2> traffic{"TRAFFIC", "TRAFFIC"};`

## Line 72

````cpp
/// Records `cycles` cycles of i4sim's showcase scene `scene` after `layers` and `labels` in
````

Before: `void i4sim_clip(Stage &stage, std::string_view scene, int cycles, Clicks layers, Clicks labels) {`

## Line 73

````cpp
/// the debug menu. The length is that of the scene as authored, so both clips of a pair last
````

Before: `void i4sim_clip(Stage &stage, std::string_view scene, int cycles, Clicks layers, Clicks labels) {`

## Line 74

````cpp
/// as long.
````

Before: `void i4sim_clip(Stage &stage, std::string_view scene, int cycles, Clicks layers, Clicks labels) {`

## Line 87

````cpp
// namespace
````

Before: `std::vector<Scene> short_scenes() {`

## Line 124

````cpp
// i4sim, all with the AIDS layer: the scene's traffic rule off, for 25 to 35 seconds of
````

Before: `clip("short-i4sim-junction-crossing-on-clip",`

## Line 125

````cpp
// whole cycles; H crossing, steered alone, on the original profile.
````

Before: `clip("short-i4sim-junction-crossing-on-clip",`

## Line 151

````cpp
// namespace capture
````
