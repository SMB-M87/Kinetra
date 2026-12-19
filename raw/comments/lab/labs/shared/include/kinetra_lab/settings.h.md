# Comments of labs/shared/include/kinetra_lab/settings.h

Raw material, not published: the comments removed from `labs/shared/include/kinetra_lab/settings.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
/// Help lines that every Lab application shows under DEBUG CONTROLS before its own.
````

Before: `inline const std::string debug_menu_help = "SHIFT + CTRL  DEBUG MENU";`

## Line 22

````cpp
/// Help lines of the time keys (LabAction in kinetra_lab/input.h), which act in debug mode only:
````

Before: `inline const std::vector<std::string> time_controls_help = {"SPACE  PAUSE / PLAY", "T  ONE TICK",`

## Line 23

````cpp
/// settings_rows() lists them under DEBUG CONTROLS.
````

Before: `inline const std::vector<std::string> time_controls_help = {"SPACE  PAUSE / PLAY", "T  ONE TICK",`

## Line 27

````cpp
/// The settings rows every Lab application shows, in Lab's order: STATISTICS, DEBUG MODE,
````

Before: `inline std::vector<kinetra::SettingsRow>`

## Line 28

````cpp
/// FRAME TIMES, CALM MODE, SOUND, VOLUME, the action rows `data` (MY DATA's, GuideMemory::data_rows in
````

Before: `inline std::vector<kinetra::SettingsRow>`

## Line 29

````cpp
/// kinetra_lab/guide.h: EXPORT and IMPORT on the web page, DATA FOLDER on the desktop, none in a
````

Before: `inline std::vector<kinetra::SettingsRow>`

## Line 30

````cpp
/// test or a capture), SIM CONTROLS and DEBUG CONTROLS. The frame rate is the FPS row of
````

Before: `inline std::vector<kinetra::SettingsRow>`

## Line 31

````cpp
/// the debug menu (kinetra::FrameRateSetting). CALM MODE, SOUND and VOLUME are Kinetra's rows
````

Before: `inline std::vector<kinetra::SettingsRow>`

## Line 32

````cpp
/// (kinetra::calm_mode_row(), kinetra::sound_row(), kinetra::volume_row()) over the run's
````

Before: `inline std::vector<kinetra::SettingsRow>`

## Line 33

````cpp
/// `accessibility` and `sound`,
````

Before: `inline std::vector<kinetra::SettingsRow>`

## Line 34

````cpp
/// which the launcher shares with every lab (GuideMemory in kinetra_lab/guide.h).
````

Before: `inline std::vector<kinetra::SettingsRow>`

## Line 35

````cpp
///
````

Before: `inline std::vector<kinetra::SettingsRow>`

## Line 36

````cpp
/// The three flags, `accessibility` and `sound` are borrowed by the rows and must outlive the
````

Before: `inline std::vector<kinetra::SettingsRow>`

## Line 37

````cpp
/// overlay built from them.
````

Before: `inline std::vector<kinetra::SettingsRow>`

## Line 38

````cpp
/// While `frame_times` is set, the session draws kinetra::draw_frame_times over its frame. The help lines are
````

Before: `inline std::vector<kinetra::SettingsRow>`

## Line 39

````cpp
/// the application's own controls; DEBUG CONTROLS starts with debug_menu_help,
````

Before: `inline std::vector<kinetra::SettingsRow>`

## Line 40

````cpp
/// wheel_zoom_help and time_controls_help. Zoom is not a setting: every application's debug menu has a ZOOM
````

Before: `inline std::vector<kinetra::SettingsRow>`

## Line 41

````cpp
/// row (kinetra_lab/debug.h).
````

Before: `inline std::vector<kinetra::SettingsRow>`

## Line 54

````cpp
// Action rows go before the help sections (kinetra::SettingsOverlay).
````

Before: `for (auto &row : data)`

## Line 62

````cpp
/// `rows` with each row of settings_rows() given the explain card `<lab>.settings.<label>`,
````

Before: `inline std::vector<kinetra::SettingsRow> with_cards(std::vector<kinetra::SettingsRow> rows,`

## Line 63

````cpp
/// its label in lower case with `_` for spaces, such as `demo.settings.debug_mode`: every lab
````

Before: `inline std::vector<kinetra::SettingsRow> with_cards(std::vector<kinetra::SettingsRow> rows,`

## Line 64

````cpp
/// names these cards alike on its cards page (labs/<lab>/docs/cards.md, "The settings panel").
````

Before: `inline std::vector<kinetra::SettingsRow> with_cards(std::vector<kinetra::SettingsRow> rows,`

## Line 81

````cpp
/// Index of the row labelled `label` among the rows of settings_rows(), for a test or a tool
````

Before: `inline std::size_t settings_row(std::string_view label, std::size_t data = 0) {`

## Line 82

````cpp
/// that clicks a settings row by its label ("STATISTICS", "DEBUG MODE", "FRAME TIMES",
````

Before: `inline std::size_t settings_row(std::string_view label, std::size_t data = 0) {`

## Line 83

````cpp
/// "CALM MODE", "SOUND", "VOLUME", "SIM CONTROLS", "DEBUG CONTROLS") instead of by a number kept
````

Before: `inline std::size_t settings_row(std::string_view label, std::size_t data = 0) {`

## Line 84

````cpp
/// up to date by hand. `data` is the number of MY DATA's action rows in the panel (data_rows_of(),
````

Before: `inline std::size_t settings_row(std::string_view label, std::size_t data = 0) {`

## Line 85

````cpp
/// kinetra_lab/guide.h), which come before the help sections: none in a test or a capture.
````

Before: `inline std::size_t settings_row(std::string_view label, std::size_t data = 0) {`

## Line 86

````cpp
/// Throws std::runtime_error that names the label when no row has it.
````

Before: `inline std::size_t settings_row(std::string_view label, std::size_t data = 0) {`

## Line 108

````cpp
/// Sets the Runtime's theme to `look`, the lab's own theme, under `accessibility`
````

Before: `inline void apply_accessibility(kinetra::Runtime &runtime, const kinetra::Accessibility &accessibility,`

## Line 109

````cpp
/// (kinetra::ui::theme_for()): calm motion under calm mode, `look`'s motion otherwise. A session
````

Before: `inline void apply_accessibility(kinetra::Runtime &runtime, const kinetra::Accessibility &accessibility,`

## Line 110

````cpp
/// calls it at the start of every render(), so a toggle of CALM MODE shows in the next frame, and
````

Before: `inline void apply_accessibility(kinetra::Runtime &runtime, const kinetra::Accessibility &accessibility,`

## Line 111

````cpp
/// Kinetra's overlays (ui::overlay_theme()) and every drawing read the lab's look from
````

Before: `inline void apply_accessibility(kinetra::Runtime &runtime, const kinetra::Accessibility &accessibility,`

## Line 112

````cpp
/// Runtime::theme(), wherever the session was started: the launcher, alone, a capture or the tour.
````

Before: `inline void apply_accessibility(kinetra::Runtime &runtime, const kinetra::Accessibility &accessibility,`

## Line 118

````cpp
// namespace kinetra_lab
````
