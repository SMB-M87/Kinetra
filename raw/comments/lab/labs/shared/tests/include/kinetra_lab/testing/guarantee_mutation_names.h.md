# Comments of labs/shared/tests/include/kinetra_lab/testing/guarantee_mutation_names.h

Raw material, not published: the comments removed from `labs/shared/tests/include/kinetra_lab/testing/guarantee_mutation_names.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The guarantee mutations by the names a bench variant's `geometry.guaranteeMutation` gives them
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 3

````cpp
// (#245, step 9), shared by i4sim's and Demo's bench adapters.
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 12

````cpp
/// kinetra::GuaranteeMutation's enumerators by name.
````

Before: `inline constexpr std::array<std::pair<std::string_view, kinetra::GuaranteeMutation>, 3>`

## Line 20

````cpp
/// The names for an error message.
````

Before: `inline constexpr std::string_view known_guarantee_mutations =`

## Line 24

````cpp
/// The mutation `name` names, if any.
````

Before: `inline std::optional<kinetra::GuaranteeMutation> guarantee_mutation_of(std::string_view name) {`

## Line 31

````cpp
// namespace kinetra_lab::testing
````
