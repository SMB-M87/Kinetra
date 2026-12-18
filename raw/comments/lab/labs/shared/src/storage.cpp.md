# Comments of labs/shared/src/storage.cpp

Raw material, not published: the comments removed from `labs/shared/src/storage.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 28

````cpp
// After windows.h, which it needs.
````

Before: `#include <shellapi.h>`

## Line 51

````cpp
/// The header of a stored document: its format and version, when it has both.
````

Before: `struct Header {`

## Line 65

````cpp
// A version past what int64 holds is unsigned in nlohmann: newer than any build.
````

Before: `if (version->is_number_unsigned() &&`

## Line 72

````cpp
// namespace
````

Before: `bool valid_utf8(std::string_view text) {`

## Line 90

````cpp
// overlong
````

Before: `if (lead == 0xed)`

## Line 92

````cpp
// surrogates
````

Before: `} else if (lead >= 0xf0 && lead <= 0xf4) {`

## Line 96

````cpp
// overlong
````

Before: `if (lead == 0xf4)`

## Line 98

````cpp
// past U+10FFFF
````

Before: `} else {`

## Line 203

````cpp
// Replaces an existing file by the standard ([fs.op.rename]); on a failure the old file
````

Before: `fs::rename(temporary, path, error);`

## Line 204

````cpp
// stays whole, and only the temporary goes.
````

Before: `fs::rename(temporary, path, error);`

## Line 283

````cpp
// Without room for the copy the entry stays where it is, so the evidence is never lost.
````

Before: `if (!store.write(std::string(name) + ".unreadable", *text))`

## Line 296

````cpp
// An entry that read() would set aside keeps its evidence here too.
````

Before: `if (!header || header->format != format_ || header->version < 1 || !document.contains("data")) {`

## Line 310

````cpp
/// Whether `name` is one that a bundle never carries: the bundle file itself, and the copies a
````

Before: `bool local_only(std::string_view name) {`

## Line 311

````cpp
/// Document set aside.
````

Before: `bool local_only(std::string_view name) {`

## Line 318

````cpp
/// `count` entries, in words: "1 entry", "3 entries".
````

Before: `std::string entries_text(std::size_t count) {`

## Line 322

````cpp
// namespace
````

Before: `ExportBundle export_bundle(const Store &store) {`

## Line 331

````cpp
// Removed between the listing and the read: not part of the bundle.
````

Before: `if (!text)`

## Line 375

````cpp
// An object's keys come sorted, so the lists of the result are too.
````

Before: `for (const auto &item : entries->items()) {`

## Line 415

````cpp
// CommandLineToArgvW's one allocation, freed with LocalFree also when a conversion throws.
````

Before: `const std::unique_ptr<wchar_t *, decltype(&LocalFree)> wide(CommandLineToArgvW(command_line, &count),`

## Line 430

````cpp
// The narrow argv is the code page's (#925): the same command line, read wide.
````

Before: `return utf8_arguments(GetCommandLineW());`

## Line 438

````cpp
// An empty variable counts as unset.
````

Before: `const auto named = [&variable](const char *name) -> std::optional<std::string> {`

## Line 449

````cpp
// The XDG rule: a relative XDG_DATA_HOME is ignored. Absolute means POSIX's leading slash,
````

Before: `if (const auto data_home = named("XDG_DATA_HOME"); data_home && data_home->front() == '/')`

## Line 450

````cpp
// whatever platform the rule is read on.
````

Before: `if (const auto data_home = named("XDG_DATA_HOME"); data_home && data_home->front() == '/')`

## Line 459

````cpp
// Read wide: the narrow getenv gives the code page, where a character outside it is `?` (#920).
````

Before: `return data_folder(true, [](const char *name) -> std::optional<std::string> {`

## Line 527

````cpp
// From oldest to newest: by file name, which begins with its time stamp, then by whole name.
````

Before: `const auto file_name = [](const std::string &name) {`

## Line 560

````cpp
// namespace kinetra_lab
````
