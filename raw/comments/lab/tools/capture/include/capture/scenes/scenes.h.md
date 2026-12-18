# Comments of tools/capture/include/capture/scenes/scenes.h

Raw material, not published: the comments removed from `tools/capture/include/capture/scenes/scenes.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The captures in docs/media: every screenshot and clip, with its size and its script.
````

Before: `#include <kinetra/view/debug_menu.h>`

## Line 16

````cpp
/// Blueprint of the i4sim screenshots and clips, relative to the catalog: the largest
````

Before: `inline constexpr std::string_view i4sim_capture_blueprint = "4320x2400.json";`

## Line 17

````cpp
/// original floor that stays readable at clip size, with 29 movers and 18 producers.
````

Before: `inline constexpr std::string_view i4sim_capture_blueprint = "4320x2400.json";`

## Line 19

````cpp
/// The rows, by label, that give the i4sim captures their motion settings, starting from
````

Before: `inline constexpr std::array<std::string_view, 5> i4sim_motion_clicks{"MOTION", "PROFILE", "RECIPROCAL",`

## Line 20

````cpp
/// the menu of a newly loaded blueprint (SIMULATION open): the Reciprocal profile, which
````

Before: `inline constexpr std::array<std::string_view, 5> i4sim_motion_clicks{"MOTION", "PROFILE", "RECIPROCAL",`

## Line 21

````cpp
/// steers most evenly, and plain A*, whose routes are straight lines instead of detours
````

Before: `inline constexpr std::array<std::string_view, 5> i4sim_motion_clicks{"MOTION", "PROFILE", "RECIPROCAL",`

## Line 22

````cpp
/// around crowds. PROFILE and PLANNER each open a list below them that the next click
````

Before: `inline constexpr std::array<std::string_view, 5> i4sim_motion_clicks{"MOTION", "PROFILE", "RECIPROCAL",`

## Line 23

````cpp
/// chooses from.
````

Before: `inline constexpr std::array<std::string_view, 5> i4sim_motion_clicks{"MOTION", "PROFILE", "RECIPROCAL",`

## Line 26

````cpp
/// The section the i4sim debug screenshot opens in the menu i4sim_motion_clicks leaves behind.
````

Before: `inline constexpr std::string_view i4sim_layers_click = "LAYERS";`

## Line 29

````cpp
/// Runs the action of the first row labelled `label` in `menu`, the rows of `application`'s
````

Before: `void apply_menu_click(std::span<const kinetra::DebugEntry> menu, std::string_view label,`

## Line 30

````cpp
/// debug menu as the click finds it: what a session does for a click on that row.
````

Before: `void apply_menu_click(std::span<const kinetra::DebugEntry> menu, std::string_view label,`

## Line 31

````cpp
/// Throws std::runtime_error that names the application when no row has the label (and
````

Before: `void apply_menu_click(std::span<const kinetra::DebugEntry> menu, std::string_view label,`

## Line 32

````cpp
/// lists the rows) or the row has no action: the menu changed, and the clicks here must
````

Before: `void apply_menu_click(std::span<const kinetra::DebugEntry> menu, std::string_view label,`

## Line 33

````cpp
/// follow.
````

Before: `void apply_menu_click(std::span<const kinetra::DebugEntry> menu, std::string_view label,`

## Line 37

````cpp
/// The rows, by label, that give the Dotio debug scenes their view, starting from the menu
````

Before: `inline constexpr std::array<std::string_view, 13> dotio_debug_clicks{`

## Line 38

````cpp
/// of a new session (SIMULATION open): INVULNERABLE, then the LAYERS section and every layer
````

Before: `inline constexpr std::array<std::string_view, 13> dotio_debug_clicks{`

## Line 39

````cpp
/// in it but AIDS, which explains one selected enemy and draws nothing without one. FORCES
````

Before: `inline constexpr std::array<std::string_view, 13> dotio_debug_clicks{`

## Line 40

````cpp
/// and PATHS each open their four parts right below them; the parts of FORCES start on and
````

Before: `inline constexpr std::array<std::string_view, 13> dotio_debug_clicks{`

## Line 41

````cpp
/// are left so, those of PATHS are clicked on. GHOST CAMERA stays off.
````

Before: `inline constexpr std::array<std::string_view, 13> dotio_debug_clicks{`

## Line 45

````cpp
/// The section the Demo debug screenshot opens in the debug menu of a new Demo session
````

Before: `inline constexpr std::string_view demo_motion_click = "MOTION";`

## Line 46

````cpp
/// (SIMULATION open): MOTION, whose rows are the values that can be tuned while it runs.
````

Before: `inline constexpr std::string_view demo_motion_click = "MOTION";`

## Line 49

````cpp
/// What a scene writes.
````

Before: `enum class SceneKind {`

## Line 51

````cpp
/// One PNG file, `<scene>.png`.
````

Before: `screenshot,`

## Line 53

````cpp
/// A directory of numbered PNG frames, `<scene>/frame-NNNN.png`, that the media script
````

Before: `clip,`

## Line 54

````cpp
/// turns into `<scene>.gif`.
````

Before: `clip,`

## Line 58

````cpp
/// The README whose media a scene belongs to.
````

Before: `enum class Gallery {`

## Line 60

````cpp
/// Kinetra-Lab's docs/media: the applications and the launcher's pages.
````

Before: `lab,`

## Line 62

````cpp
/// Kinetra's docs/media (external/Kinetra/docs/media): the shared UI, captured from Demo.
````

Before: `kinetra,`

## Line 64

````cpp
/// No README: the clips only the vertical shorts film (tools/capture/shorts), rendered by
````

Before: `shorts,`

## Line 65

````cpp
/// name and never by capture_media.sh.
````

Before: `shorts,`

## Line 67

````cpp
/// No README: the screenshots of Evo's UI study (labs/evo/docs/ui-study.md), each one
````

Before: `study,`

## Line 68

````cpp
/// debug layer group or panel of a lab alone, rendered by name and never by
````

Before: `study,`

## Line 69

````cpp
/// capture_media.sh.
````

Before: `study,`

## Line 71

````cpp
/// No README: the style mockup of the UI kit (#701, scenes/style.h), one screen of its
````

Before: `style,`

## Line 72

````cpp
/// widgets in the look the user picked, Demo's explain mode and Dotio's HUD grips (#943) for
````

Before: `style,`

## Line 73

````cpp
/// the release video,
````

Before: `style,`

## Line 74

````cpp
/// rendered only by name.
````

Before: `style,`

## Line 78

````cpp
/// Whether `gallery`'s scenes go into a README's docs/media, and so render without names: Lab's
````

Before: `constexpr bool in_docs_media(Gallery gallery) {`

## Line 79

````cpp
/// and Kinetra's, not the shorts, the UI study or the style mockup.
````

Before: `constexpr bool in_docs_media(Gallery gallery) {`

## Line 84

````cpp
/// The subdirectory of the tool's output that holds `gallery`'s files: the output itself for
````

Before: `std::filesystem::path output_subdirectory(Gallery gallery);`

## Line 85

````cpp
/// Lab's, `kinetra` for Kinetra's, which capture_media.sh copies to external/Kinetra/docs/media.
````

Before: `std::filesystem::path output_subdirectory(Gallery gallery);`

## Line 88

````cpp
/// One capture: a name that is also its file name, its window size and its script.
````

Before: `struct Scene {`

## Line 90

````cpp
/// File name without extension, as used in its gallery's docs/media.
````

Before: `std::string_view name;`

## Line 92

````cpp
/// Whether the scene writes a screenshot or the frames of a clip.
````

Before: `SceneKind kind;`

## Line 94

````cpp
/// Window size in logical pixels.
````

Before: `int width, height;`

## Line 96

````cpp
/// Starts a session on the stage, drives it and writes the scene's file or frames.
````

Before: `void (*script)(Stage &stage);`

## Line 98

````cpp
/// The README whose media the scene belongs to.
````

Before: `Gallery gallery{Gallery::lab};`

## Line 102

````cpp
/// Every scene, in the order the galleries show them: the launcher pages, then Demo, Dotio
````

Before: `const std::vector<Scene> &scenes();`

## Line 103

````cpp
/// and i4sim with their screenshots and clips, then the shared UI for Kinetra's README, then
````

Before: `const std::vector<Scene> &scenes();`

## Line 104

````cpp
/// the shorts' clips (shorts.h), then the UI study's screenshots.
````

Before: `const std::vector<Scene> &scenes();`

## Line 107

````cpp
/// The scenes named in `names`, in that order, or, when `names` is empty, every scene of
````

Before: `std::vector<const Scene *> select_scenes(std::span<const std::string> names);`

## Line 108

````cpp
/// docs/media (in_docs_media()); the others are rendered only by name.
````

Before: `std::vector<const Scene *> select_scenes(std::span<const std::string> names);`

## Line 109

````cpp
/// Throws std::invalid_argument for a name that is not a scene.
````

Before: `std::vector<const Scene *> select_scenes(std::span<const std::string> names);`

## Line 111

````cpp
// namespace capture
````
