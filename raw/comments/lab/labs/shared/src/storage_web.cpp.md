# Comments of labs/shared/src/storage_web.cpp

Raw material, not published: the comments removed from `labs/shared/src/storage_web.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 22

````cpp
// namespace
````

Before: `WebStore::WebStore(std::unique_ptr<PageStorage> storage) : storage_(std::move(storage)) {`

## Line 51

````cpp
// A key another tab removed since keys() is no entry.
````

Before: `if (const auto text = storage_->get(key))`

## Line 62

````cpp
// The glue to the page's localStorage. Every call catches what the browser throws: a refused
````

Before: `// clang-format off`

## Line 63

````cpp
// storage reads as none, a full one (QuotaExceededError) makes a set return 0. Text crosses as
````

Before: `// clang-format off`

## Line 64

````cpp
// UTF-8 in buffers the C++ side owns: a size call (-1 for none), then a copy into the buffer.
````

Before: `// clang-format off`

## Line 134

````cpp
/// A text the glue hands over: `size` bytes (none when negative) that `copy` writes, with
````

Before: `template <class Copy> std::optional<std::string> fetched(int size, Copy copy) {`

## Line 135

````cpp
/// its NUL, into a buffer of the given capacity.
````

Before: `template <class Copy> std::optional<std::string> fetched(int size, Copy copy) {`

## Line 153

````cpp
// UTF8ToString reads all `size` bytes, NULs too (its ignoreNul); save checked the UTF-8.
````

Before: `return kinetra_lab_storage_set(key.c_str(), value.data(), static_cast<int>(value.size())) != 0;`

## Line 171

````cpp
// The page's file picker hands its file over through globalThis.kinetraLabUpload: state 0
````

Before: `// clang-format off`

## Line 172

````cpp
// while waiting, 1 when cancelled or unreadable, 2 with the file's text.
````

Before: `// clang-format off`

## Line 260

````cpp
// namespace
````

Before: `std::unique_ptr<PageStorage> local_storage() {`

## Line 273

````cpp
// namespace kinetra_lab
````
