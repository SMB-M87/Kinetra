# Comments of labs/shared/include/kinetra_lab/saved_settings.h

Raw material, not published: the comments removed from `labs/shared/include/kinetra_lab/saved_settings.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 3

````cpp
// The settings a run keeps between runs (SMB-M87/Kinetra-Lab#475, step 4): the one list that
````

Before: `#include "kinetra_lab/storage.h"`

## Line 4

````cpp
// names them, and the run's settings file `settings.json` in the run's store. Headless: plain
````

Before: `#include "kinetra_lab/storage.h"`

## Line 5

````cpp
// values and their JSON, no Kinetra types; the run's settings that the labs share
````

Before: `#include "kinetra_lab/storage.h"`

## Line 6

````cpp
// (kinetra_lab::RunSettings in kinetra_lab/guide.h) fill and read them.
````

Before: `#include "kinetra_lab/storage.h"`

## Line 17

````cpp
/// A setting a run can keep between runs.
````

Before: `enum class SavedSetting {`

## Line 19

````cpp
/// CALM MODE (kinetra::Accessibility::calm), which every lab of a run shares.
````

Before: `calm_mode,`

## Line 21

````cpp
/// SOUND: whether it plays and its volume (kinetra::SoundSettings), shared like CALM MODE.
````

Before: `sound,`

## Line 23

````cpp
/// Dotio's last difficulty, in Dotio's own file (dotio/presentation/settings_file.h).
````

Before: `dotio_difficulty,`

## Line 25

````cpp
/// Dotio's HUD places: the small map's and the bars' places, opacity and the map minimized,
````

Before: `dotio_hud,`

## Line 26

````cpp
/// in Dotio's own file (dotio/presentation/hud_file.h).
````

Before: `dotio_hud,`

## Line 30

````cpp
/// A set of SavedSetting values: which settings a run saves.
````

Before: `class SavedSet {`

## Line 38

````cpp
/// Whether `setting` is in the set.
````

Before: `[[nodiscard]] constexpr bool has(SavedSetting setting) const { return (bits_ & bit(setting)) != 0; }`

## Line 40

````cpp
/// The set without `setting`, for a test that leaves one out.
````

Before: `[[nodiscard]] constexpr SavedSet without(SavedSetting setting) const {`

## Line 54

````cpp
/// The settings a run saves: the one switch point of decision O3 of SMB-M87/Kinetra-Lab#475.
````

Before: `inline constexpr SavedSet saved_settings{SavedSetting::calm_mode, SavedSetting::sound,`

## Line 55

````cpp
/// A setting left out of this list is neither read nor written. Every function that reads or
````

Before: `inline constexpr SavedSet saved_settings{SavedSetting::calm_mode, SavedSetting::sound,`

## Line 56

````cpp
/// writes a saved setting takes the set as a parameter with this list as its default, so a test
````

Before: `inline constexpr SavedSet saved_settings{SavedSetting::calm_mode, SavedSetting::sound,`

## Line 57

````cpp
/// can leave each one out. Never saved, so a restart is a clean start for debugging: VSync,
````

Before: `inline constexpr SavedSet saved_settings{SavedSetting::calm_mode, SavedSetting::sound,`

## Line 58

````cpp
/// STATISTICS, DEBUG MODE, FRAME TIMES, the debug menu's overlay rows and its cheats (Dotio's
````

Before: `inline constexpr SavedSet saved_settings{SavedSetting::calm_mode, SavedSetting::sound,`

## Line 59

````cpp
/// INVULNERABLE).
````

Before: `inline constexpr SavedSet saved_settings{SavedSetting::calm_mode, SavedSetting::sound,`

## Line 63

````cpp
/// Whether `setting` is in saved_settings.
````

Before: `constexpr bool saved(SavedSetting setting) {`

## Line 68

````cpp
/// The entry of the run's shared settings in the run's store.
````

Before: `inline constexpr std::string_view settings_entry = "settings.json";`

## Line 71

````cpp
/// What the settings file holds. Its sound values have no defaults of their own: a reader
````

Before: `struct Settings {`

## Line 72

````cpp
/// passes Kinetra's (RunSettings in kinetra_lab/guide.h), so the defaults live in one place.
````

Before: `struct Settings {`

## Line 74

````cpp
/// CALM MODE.
````

Before: `bool calm{};`

## Line 76

````cpp
/// Whether sound plays.
````

Before: `bool sound_on{};`

## Line 78

````cpp
/// The master volume, 0 to 1.
````

Before: `float volume{};`

## Line 84

````cpp
/// The format of the settings file: `kinetra-lab.settings`, version 1. A file written before
````

Before: `[[nodiscard]] const Document &settings_format();`

## Line 85

````cpp
/// SMB-M87/Kinetra-Lab#938 may hold each lab's `guides` (its tour and hints): reading ignores
````

Before: `[[nodiscard]] const Document &settings_format();`

## Line 86

````cpp
/// them, and the next write leaves them out.
````

Before: `[[nodiscard]] const Document &settings_format();`

## Line 89

````cpp
/// The data of the settings file for `settings`: only the settings in `which` (saved_settings),
````

Before: `[[nodiscard]] nlohmann::json settings_data(const Settings &settings, SavedSet which = saved_settings);`

## Line 90

````cpp
/// so a setting left out of it is not written.
````

Before: `[[nodiscard]] nlohmann::json settings_data(const Settings &settings, SavedSet which = saved_settings);`

## Line 93

````cpp
/// `fallback` with what `data` holds of the settings in `which` (saved_settings); a setting the
````

Before: `[[nodiscard]] Settings settings_from(const nlohmann::json &data, Settings fallback,`

## Line 94

````cpp
/// data lacks, or one not in `which`, keeps the fallback's value, and a field it does not know
````

Before: `[[nodiscard]] Settings settings_from(const nlohmann::json &data, Settings fallback,`

## Line 95

````cpp
/// (an old file's `guides`) is ignored. Throws std::invalid_argument
````

Before: `[[nodiscard]] Settings settings_from(const nlohmann::json &data, Settings fallback,`

## Line 96

````cpp
/// when `data` is not an object or a value it holds has the wrong type or range (a volume
````

Before: `[[nodiscard]] Settings settings_from(const nlohmann::json &data, Settings fallback,`

## Line 97

````cpp
/// outside 0 to 1).
````

Before: `[[nodiscard]] Settings settings_from(const nlohmann::json &data, Settings fallback,`

## Line 101

````cpp
/// The settings file's settings and what reading it found.
````

Before: `struct LoadedSettings {`

## Line 107

````cpp
/// The settings in `store`'s settings file, or `fallback`: with no file, a file of a newer
````

Before: `[[nodiscard]] LoadedSettings load_settings(Store &store, const Settings &fallback,`

## Line 108

````cpp
/// build, or one that does not read or decode, which is then set aside
````

Before: `[[nodiscard]] LoadedSettings load_settings(Store &store, const Settings &fallback,`

## Line 109

````cpp
/// (Document::set_aside), so the next write starts afresh.
````

Before: `[[nodiscard]] LoadedSettings load_settings(Store &store, const Settings &fallback,`

## Line 113

````cpp
/// Writes `settings` to `store`'s settings file, with the settings in `which`; returns whether it
````

Before: `bool save_settings(Store &store, const Settings &settings, SavedSet which = saved_settings);`

## Line 114

````cpp
/// wrote. Leaves a file of a newer build as it is, and writes nothing when the store has no
````

Before: `bool save_settings(Store &store, const Settings &settings, SavedSet which = saved_settings);`

## Line 115

````cpp
/// room, keeping the old file.
````

Before: `bool save_settings(Store &store, const Settings &settings, SavedSet which = saved_settings);`

## Line 118

````cpp
// namespace kinetra_lab
````
