# Comments of labs/shared/tests/include/kinetra_lab/testing/path_smoothing_names.h

Raw material, not published: the comments removed from `labs/shared/tests/include/kinetra_lab/testing/path_smoothing_names.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The path smoothing methods by the names a bench variant's `paths.pathSmoothing` gives them
````

Before: `#include <kinetra/simulation/path_smoothing.h>`

## Line 3

````cpp
// (#247), shared by Demo's and Dotio's bench adapters.
````

Before: `#include <kinetra/simulation/path_smoothing.h>`

## Line 12

````cpp
/// kinetra::PathSmoothing's enumerators by name.
````

Before: `inline constexpr std::array<std::pair<std::string_view, kinetra::PathSmoothing>, 7> path_smoothing_names{{`

## Line 23

````cpp
/// The names for an error message.
````

Before: `inline constexpr std::string_view known_path_smoothing =`

## Line 27

````cpp
/// The method `name` names, if any.
````

Before: `inline std::optional<kinetra::PathSmoothing> path_smoothing_of(std::string_view name) {`

## Line 34

````cpp
// namespace kinetra_lab::testing
````
