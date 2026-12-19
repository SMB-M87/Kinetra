# Comments of launcher/src/main.cpp

Raw material, not published: the comments removed from `launcher/src/main.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 35

````cpp
/// A world seed in 0..4294967295, the range of `kinetra_dotio --seed` and `kinetra_i4sim --seed`.
````

Before: `std::uint32_t seed_argument(const std::string &value) {`

## Line 40

````cpp
/// The names of `--variant`, in launcher::Variant's order.
````

Before: `const std::array<std::string, 4> variant_names{"demo", "dotio", "i4sim", "evo"};`

## Line 43

````cpp
/// The exit code of a scene file that cannot be read or has problems, as kinetra_demo's.
````

Before: `constexpr int broken_scene = 2;`

## Line 46

````cpp
/// Reads Demo's scene file at `path` into `options`; or prints why it cannot play, every problem as
````

Before: `bool read_scene_file(const std::string &path, launcher::Options &options) {`

## Line 47

````cpp
/// `<path><where>: <message>`, and returns false.
````

Before: `bool read_scene_file(const std::string &path, launcher::Options &options) {`

## Line 61

````cpp
// Demo's reader names broken JSON's line and column; a file of another format is a problem
````

Before: `auto scene = demo::read_scene(text);`

## Line 62

````cpp
// at its format. Dotio has difficulties, no scene files (#941).
````

Before: `auto scene = demo::read_scene(text);`

## Line 74

````cpp
// namespace
````

Before: `int main(int argc, char **argv) {`

## Line 78

````cpp
// UTF-8 on every platform: the narrow argv holds the code page on Windows (#925).
````

Before: `const auto arguments = kinetra_lab::utf8_arguments(argc, argv);`

## Line 132

````cpp
// Demo's scene file, read before anything opens, so a broken one stops here with every
````

Before: `if (scene) {`

## Line 133

````cpp
// problem.
````

Before: `if (scene) {`

## Line 141

````cpp
// Evo's world by name, which starts Evo as --scenario starts Demo.
````

Before: `if (evo_habitat) {`

## Line 154

````cpp
// One store for the run, which every lab's memory shares (GuideMemory::store).
````

Before: `options.store = kinetra_lab::run_store(data);`

## Line 156

````cpp
// The run's saved settings, which every lab shares; without `--difficulty`, Dotio starts
````

Before: `options.settings = std::make_shared<kinetra_lab::RunSettings>(options.store);`

## Line 157

````cpp
// at the difficulty last started (dotio/presentation/settings_file.h).
````

Before: `options.settings = std::make_shared<kinetra_lab::RunSettings>(options.store);`

## Line 162

````cpp
// The same seed starts every application with the same world; print it so a run can
````

Before: `options.seed = seed ? *seed : std::random_device{}();`

## Line 163

````cpp
// be repeated with --seed.
````

Before: `options.seed = seed ? *seed : std::random_device{}();`

## Line 165

````cpp
// The run's log, before the window, so the runtime's warnings land in it.
````

Before: `kinetra_lab::RunLog run_log(log_options, "launcher", options.seed, std::cerr);`

## Line 179

````cpp
// The menu's clicks sound as the saved SOUND says before any lab applies it.
````

Before: `runtime.audio().apply(*options.settings->sound());`

## Line 183

````cpp
// The page's storage is no folder a person copies: MY DATA exports and imports a file, and
````

Before: `options.page_files = kinetra_lab::page_files();`

## Line 184

````cpp
// IMPORT takes a scene file of Demo into its scenes (#502, step 6).
````

Before: `options.page_files = kinetra_lab::page_files();`

## Line 187

````cpp
// MY DATA in every lab's settings panel (#937).
````

Before: `options.my_data = true;`
