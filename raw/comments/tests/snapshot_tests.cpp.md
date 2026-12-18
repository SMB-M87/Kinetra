# Comments of tests/snapshot_tests.cpp

Raw material, not published: the comments removed from `tests/snapshot_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for kinetra::Fingerprint (include/kinetra/simulation/fingerprint.h) and the
````

Before: `#include <kinetra/simulation/exact_text.h>`

## Line 2

````cpp
// snapshot contract, its header, the fingerprinting hook and the fault dump
````

Before: `#include <kinetra/simulation/exact_text.h>`

## Line 3

````cpp
// (include/kinetra/simulation/snapshot.h).
````

Before: `#include <kinetra/simulation/exact_text.h>`

## Line 25

````cpp
/// A small state that keeps the contract: a seeded walk of a point.
````

Before: `class Walk {`

## Line 76

````cpp
/// A state that cannot move, restored behind a pointer.
````

Before: `struct Pinned {`

## Line 86

````cpp
/// One whose restored() gives something else is no snapshot.
````

Before: `struct Elsewhere {`

## Line 94

````cpp
/// The context and systems of a pipeline over a Walk.
````

Before: `struct Context {`

## Line 105

````cpp
// namespace
````

Before: `TEST_CASE("Fingerprint is FNV-1a over eight little-endian bytes per value") {`

## Line 110

````cpp
// FNV-1a of the eight bytes 01 00 00 00 00 00 00 00, computed by hand from the definition.
````

Before: `std::uint64_t expected = 0xcbf29ce484222325u;`

## Line 235

````cpp
// The state's own line changed after the header: the fingerprint no longer matches.
````

Before: `text.replace(text.find('\n') + 1, 1, "2");`

## Line 352

````cpp
// Tests written by the tester session of SMB-M87/Kinetra#472, from the contract in the
````

Before: `namespace {`

## Line 353

````cpp
// headers' summaries and issue #426, not from the implementation.
````

Before: `namespace {`

## Line 357

````cpp
/// Settings an application keeps outside the state, passed to restored().
````

Before: `struct Settings {`

## Line 361

````cpp
/// A state that needs Settings to restore.
````

Before: `struct Scaled {`

## Line 369

````cpp
/// A state whose store() changes it keeps no contract: a store must leave the run as it was.
````

Before: `struct StoresMutably {`

## Line 376

````cpp
/// A fingerprint of fewer than 64 bits is no Fingerprinted.
````

Before: `struct NarrowHash {`

## Line 382

````cpp
/// A state whose store() writes part of itself and then throws.
````

Before: `struct BreaksOnStore {`

## Line 390

````cpp
// namespace
````

Before: `TEST_CASE("Fingerprint matches FNV-1a values computed outside the engine") {`

## Line 393

````cpp
// Computed with Python's struct.pack('<Q') and the FNV-1a 64 definition, so a change of
````

Before: `Fingerprint wide;`

## Line 394

````cpp
// byte order, prime, offset basis or of how a type widens shows here.
````

Before: `Fingerprint wide;`

## Line 528

````cpp
// Quiet NaNs only: WebAssembly may quiet a signaling NaN that passes through a value.
````

Before: `for (const std::uint32_t bits : {0x7fc00abcu, 0xffc00000u, 0xff800000u, 0x80000001u}) {`
