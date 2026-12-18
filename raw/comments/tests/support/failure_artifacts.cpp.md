# Comments of tests/support/failure_artifacts.cpp

Raw material, not published: the comments removed from `tests/support/failure_artifacts.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
// What the listener knows of the case that runs now. Checks may fail on other threads, so the
````

Before: `struct CurrentCase {`

## Line 18

````cpp
// count is atomic and the names sit behind a mutex.
````

Before: `struct CurrentCase {`

## Line 31

````cpp
// A doctest listener: it reports nothing and only follows the current case and its failures.
````

Before: `struct FailureListener : doctest::IReporter {`

## Line 59

````cpp
// FAIL_CHECK and ADD_FAIL_CHECK arrive here, not in log_assert; MESSAGE and WARN carry is_warn.
````

Before: `void log_message(const doctest::MessageData &data) override {`

## Line 67

````cpp
// The listener registers itself when this file is linked, which FailureArtifacts makes sure of.
````

Before: `REGISTER_LISTENER("kinetra_failure_artifacts", 1, FailureListener);`

## Line 82

````cpp
// Only the bytes of a folder name: actions/upload-artifact refuses `: * ? " < > |` and fails the
````

Before: `void check_file_name(const std::string &name) {`

## Line 83

````cpp
// whole upload, and on Windows `C:x` would leave the folder.
````

Before: `void check_file_name(const std::string &name) {`

## Line 94

````cpp
// namespace
````

Before: `std::optional<std::filesystem::path> artifacts_root() {`

## Line 104

````cpp
// By hand rather than through std::filesystem, so that a Windows path reads the same on
````

Before: `const std::size_t slash = source.find_last_of("/\\");`

## Line 105

````cpp
// every platform.
````

Before: `const std::size_t slash = source.find_last_of("/\\");`

## Line 123

````cpp
// Names that share their first bytes stay apart: the cut name ends in a hash (64-bit
````

Before: `std::uint64_t hash = 14695981039346656037ULL;`

## Line 124

````cpp
// FNV-1a) of the whole name.
````

Before: `std::uint64_t hash = 14695981039346656037ULL;`

## Line 160

````cpp
// Files left by an earlier write would sit beside an evidence.json that does not list them.
````

Before: `std::vector<std::filesystem::path> stale;`

## Line 161

````cpp
// Only files directly in the folder go, never a folder below it: a folder given by mistake,
````

Before: `std::vector<std::filesystem::path> stale;`

## Line 162

````cpp
// such as the evidence root, loses no other test's evidence.
````

Before: `std::vector<std::filesystem::path> stale;`

## Line 293

````cpp
// namespace kinetra::testing
````
