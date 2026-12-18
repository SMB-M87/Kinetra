# Comments of tools/bench/include/bench/run_record.h

Raw material, not published: the comments removed from `tools/bench/include/bench/run_record.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// run.json: where an output of kinetra_bench comes from. `compare` reads it to pair two outputs
````

Before: `#include <cstddef>`

## Line 3

````cpp
// only when they ran the same experiment, and report.md names the builds it compares.
````

Before: `#include <cstddef>`

## Line 10

````cpp
/// What run.json records about one `run`.
````

Before: `struct RunRecord {`

## Line 12

````cpp
/// The experiment file as given on the command line, the fingerprint() of its text and the
````

Before: `std::string experiment_file, experiment_fingerprint, experiment_text;`

## Line 13

````cpp
/// text itself.
````

Before: `std::string experiment_file, experiment_fingerprint, experiment_text;`

## Line 15

````cpp
/// The commits of Lab and Kinetra the tool was built from (a `-dirty` suffix for local
````

Before: `std::string lab_commit, kinetra_commit, build_type, compiler;`

## Line 16

````cpp
/// changes, `unknown` without Git), its build type and compiler.
````

Before: `std::string lab_commit, kinetra_commit, build_type, compiler;`

## Line 18

````cpp
/// Threads the runs used, and the machine's hardware threads.
````

Before: `unsigned jobs{}, hardware_threads{};`

## Line 20

````cpp
/// Start time in UTC, ISO 8601, and wall time of the runs in seconds.
````

Before: `std::string started;`

## Line 24

````cpp
/// Runs made.
````

Before: `std::size_t runs{};`

## Line 28

````cpp
/// The text of run.json for `record`.
````

Before: `std::string run_json(const RunRecord &record);`

## Line 31

````cpp
/// Reads a run.json text. Throws std::runtime_error when it is not JSON or lacks the experiment's
````

Before: `RunRecord parse_run_json(std::string_view text);`

## Line 32

````cpp
/// file, fingerprint or text, or a field has the wrong type.
````

Before: `RunRecord parse_run_json(std::string_view text);`

## Line 35

````cpp
/// The current time in UTC, ISO 8601 to the second.
````

Before: `std::string utc_now();`

## Line 37

````cpp
// namespace bench
````
