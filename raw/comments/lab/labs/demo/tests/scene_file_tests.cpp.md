# Comments of labs/demo/tests/scene_file_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/scene_file_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Demo's scene file (#502, step 4): every authored scene written as a file and read back builds
````

Before: `#include "demo/application.h"`

## Line 2

````cpp
// the world the code builds, body for body; a broken file lists every problem with its place.
````

Before: `#include "demo/application.h"`

## Line 30

````cpp
/// Ticks each pair of worlds runs side by side: ten seconds.
````

Before: `constexpr int ticks = 600;`

## Line 33

````cpp
/// The scenes with a fixed layout, GRAVITY to RALLY: every scenario but TERRAIN.
````

Before: `std::vector<Scenario> authored_scenes() {`

## Line 41

````cpp
/// The fingerprint of every moving body of `application`'s world, frame after frame, for
````

Before: `std::uint64_t run(Application &application) {`

## Line 42

````cpp
/// `ticks` frames of one tick each.
````

Before: `std::uint64_t run(Application &application) {`

## Line 53

````cpp
/// The problems of a scene file holding `data`, each as `where: message`.
````

Before: `std::vector<std::string> problems_of(const json &data) {`

## Line 63

````cpp
/// Whether one of `lines` starts with `where` and holds `words`.
````

Before: `bool has_problem(const std::vector<std::string> &lines, std::string_view where, std::string_view words) {`

## Line 70

````cpp
/// A valid scene of two agents that shuttle between two stops each.
````

Before: `json two_agents() {`

## Line 76

````cpp
/// The problems of `file`, one per line, for a failing check's message.
````

Before: `std::string listed(const demo::SceneFile &file) {`

## Line 84

````cpp
/// `lines` one per line, for a failing check's message.
````

Before: `std::string joined(const std::vector<std::string> &lines) {`

## Line 99

````cpp
// namespace
````

Before: `TEST_CASE("every authored scene written as a file and read back runs as the code's world") {`

## Line 111

````cpp
// Written again, the layout read gives the same text: no number moved.
````

Before: `CHECK(demo::scene_json(file.layout, name, demo::scenario_summary(scene)) == text);`

## Line 121

````cpp
// Bit for bit the same motion for ten seconds, so every recorded fingerprint of the
````

Before: `CHECK(run(from_file) == run(from_code));`

## Line 122

````cpp
// scene (scene_characterization_tests.cpp) holds for the file too.
````

Before: `CHECK(run(from_file) == run(from_code));`
