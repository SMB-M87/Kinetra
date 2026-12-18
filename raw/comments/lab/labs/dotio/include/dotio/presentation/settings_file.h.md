# Comments of labs/dotio/include/dotio/presentation/settings_file.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/presentation/settings_file.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// Dotio's own saved settings (SMB-M87/Kinetra-Lab#475, step 4): the difficulty last started,
````

Before: `namespace dotio {`

## Line 11

````cpp
/// which the launcher and `kinetra_dotio` start with when no `--difficulty` is given. Read and
````

Before: `namespace dotio {`

## Line 12

````cpp
/// saved only while the set given (kinetra_lab::saved_settings by default) holds
````

Before: `namespace dotio {`

## Line 13

````cpp
/// kinetra_lab::SavedSetting::dotio_difficulty.
````

Before: `namespace dotio {`

## Line 16

````cpp
/// The store entry that holds Dotio's settings.
````

Before: `inline constexpr std::string_view settings_entry = "dotio/settings.json";`

## Line 19

````cpp
/// The format of Dotio's settings, `dotio.settings`, version 1: `data` holds `difficulty`,
````

Before: `[[nodiscard]] const kinetra_lab::Document &settings_format();`

## Line 20

````cpp
/// one of `easy`, `medium`, `hard` and `legendary`.
````

Before: `[[nodiscard]] const kinetra_lab::Document &settings_format();`

## Line 23

````cpp
/// The difficulty last started, as an index into difficulty_names(), or nothing: when `which`
````

Before: `[[nodiscard]] std::optional<std::size_t>`

## Line 24

````cpp
/// does not hold it, when there is no file or a newer build's, or when the file does not
````

Before: `[[nodiscard]] std::optional<std::size_t>`

## Line 25

````cpp
/// decode (then set aside as `<entry>.unreadable`).
````

Before: `[[nodiscard]] std::optional<std::size_t>`

## Line 28

````cpp
/// Saves `difficulty` (an index into difficulty_names()) as the one last started, when `which`
````

Before: `bool save_difficulty(kinetra_lab::Store &store, std::size_t difficulty,`

## Line 29

````cpp
/// holds it and it differs from the one in `store`; returns whether it wrote. Throws
````

Before: `bool save_difficulty(kinetra_lab::Store &store, std::size_t difficulty,`

## Line 30

````cpp
/// std::invalid_argument for an index outside difficulty_names().
````

Before: `bool save_difficulty(kinetra_lab::Store &store, std::size_t difficulty,`

## Line 34

````cpp
// namespace dotio
````
