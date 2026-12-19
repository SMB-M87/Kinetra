# Comments of labs/i4sim/tests/include/i4sim/testing/showcase.h

Raw material, not published: the comments removed from `labs/i4sim/tests/include/i4sim/testing/showcase.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Location of the blueprints in the source tree, for i4sim tests. The showcase scenes
````

Before: `#include <filesystem>`

## Line 3

````cpp
// double as traffic fixtures, so tests read them where they are maintained rather than
````

Before: `#include <filesystem>`

## Line 4

````cpp
// from the copy beside the executable. Fixtures that the catalog does not ship live in
````

Before: `#include <filesystem>`

## Line 5

````cpp
// labs/i4sim/tests.
````

Before: `#include <filesystem>`

## Line 11

````cpp
/// The directory `labs/i4sim/blueprints` in the source tree; the test-support target sets
````

Before: `inline std::filesystem::path blueprint_directory() {`

## Line 12

````cpp
/// KINETRA_I4SIM_BLUEPRINT_SOURCE_DIR, so the path does not depend on this header's location.
````

Before: `inline std::filesystem::path blueprint_directory() {`

## Line 16

````cpp
/// Path of `labs/i4sim/tests/<name>.json`, a blueprint kept only for tests, such as
````

Before: `inline std::filesystem::path fixture_blueprint(std::string_view name) {`

## Line 17

````cpp
/// `test-environment`, the reference's MAS demonstrator. The test-support target sets
````

Before: `inline std::filesystem::path fixture_blueprint(std::string_view name) {`

## Line 18

````cpp
/// KINETRA_I4SIM_TEST_FIXTURE_DIR.
````

Before: `inline std::filesystem::path fixture_blueprint(std::string_view name) {`

## Line 22

````cpp
/// Path of `labs/i4sim/blueprints/showcase/<name>.json`.
````

Before: `inline std::filesystem::path showcase_blueprint(std::string_view name) {`

## Line 26

````cpp
// namespace i4sim::test
````
