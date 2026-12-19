# Comments of tools/bench/include/bench/tables.h

Raw material, not published: the comments removed from `tools/bench/include/bench/tables.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The tables kinetra_bench writes and compares, whatever the lab: runs.csv, a line per run, and
````

Before: `#include <cstdint>`

## Line 3

````cpp
// recording.csv, what of runs.csv no machine changes plus a fingerprint of each run's event log.
````

Before: `#include <cstdint>`

## Line 4

````cpp
//
````

Before: `#include <cstdint>`

## Line 5

````cpp
// A lab names its compared columns, a comma-separated header whose first three columns are the
````

Before: `#include <cstdint>`

## Line 6

````cpp
// key of a run (its variant, scenario and seed) and whose others are the run's results, which
````

Before: `#include <cstdint>`

## Line 7

````cpp
// are equal whenever the run is. runs.csv adds `elapsed_ms`, `ticks_per_second` and `replay`,
````

Before: `#include <cstdint>`

## Line 8

````cpp
// which are not compared; recording.csv adds `events` and `event_log`.
````

Before: `#include <cstdint>`

## Line 18

````cpp
/// Writes `field` as one CSV field, quoted when it holds a comma, a quote or a line break.
````

Before: `void write_csv_field(std::ostream &out, std::string_view field);`

## Line 21

````cpp
/// Splits one CSV line into its fields, undoing write_csv_field()'s quotes.
````

Before: `std::vector<std::string> csv_fields(std::string_view line);`

## Line 24

````cpp
/// The header of runs.csv for a lab's compared `columns`.
````

Before: `std::string runs_header(std::string_view columns);`

## Line 27

````cpp
/// The header of recording.csv for a lab's compared `columns`.
````

Before: `std::string recording_header(std::string_view columns);`

## Line 30

````cpp
/// The lines of a runs.csv text under `columns` but its header, each split into its fields, in
````

Before: `std::vector<std::vector<std::string>> runs_lines(std::string_view columns, std::string_view runs_csv,`

## Line 31

````cpp
/// the order of the file; `which` names the table in an error. Throws std::runtime_error when
````

Before: `std::vector<std::vector<std::string>> runs_lines(std::string_view columns, std::string_view runs_csv,`

## Line 32

````cpp
/// the header is not runs_header(`columns`) or a line has the wrong number of fields.
````

Before: `std::vector<std::vector<std::string>> runs_lines(std::string_view columns, std::string_view runs_csv,`

## Line 36

````cpp
/// A 64-bit FNV-1a fingerprint of `text`'s bytes without carriage returns, in sixteen
````

Before: `std::string fingerprint(std::string_view text);`

## Line 37

````cpp
/// hexadecimal digits: the same for a file checked out on Windows as on Linux.
````

Before: `std::string fingerprint(std::string_view text);`

## Line 40

````cpp
/// Compares an earlier runs.csv text with the current one, run by run, keyed by the first three
````

Before: `std::vector<std::string> compare_runs(std::string_view columns, std::string_view earlier,`

## Line 41

````cpp
/// columns: every compared column must be equal, the times and the replay command may differ.
````

Before: `std::vector<std::string> compare_runs(std::string_view columns, std::string_view earlier,`

## Line 42

````cpp
/// The earlier text may have only some of the columns, in their order and with the key, as an
````

Before: `std::vector<std::string> compare_runs(std::string_view columns, std::string_view earlier,`

## Line 43

````cpp
/// output written before the lab added columns: those it has are compared, by name
````

Before: `std::vector<std::string> compare_runs(std::string_view columns, std::string_view earlier,`

## Line 44

````cpp
/// (unrecorded_columns() names the others). Returns one line per difference: a column that
````

Before: `std::vector<std::string> compare_runs(std::string_view columns, std::string_view earlier,`

## Line 45

````cpp
/// differs (`key: column before -> now`), a run missing from the earlier output, and, when
````

Before: `std::vector<std::string> compare_runs(std::string_view columns, std::string_view earlier,`

## Line 46

````cpp
/// `whole`, a run of the earlier output that this one did not run. Throws std::runtime_error
````

Before: `std::vector<std::string> compare_runs(std::string_view columns, std::string_view earlier,`

## Line 47

````cpp
/// when the current header is not runs_header(`columns`), the earlier one not part of it, or
````

Before: `std::vector<std::string> compare_runs(std::string_view columns, std::string_view earlier,`

## Line 48

````cpp
/// a line has the wrong number of fields.
````

Before: `std::vector<std::string> compare_runs(std::string_view columns, std::string_view earlier,`

## Line 52

````cpp
/// The text of recording.csv: what a run with event logs gives whatever machine ran it, small
````

Before: `std::string recording(std::string_view columns, std::string_view runs_csv,`

## Line 53

````cpp
/// enough to commit, so that later runs compare with it without the earlier output. A header
````

Before: `std::string recording(std::string_view columns, std::string_view runs_csv,`

## Line 54

````cpp
/// and one line per line of `runs_csv` (a runs.csv text under `columns`): its compared columns,
````

Before: `std::string recording(std::string_view columns, std::string_view runs_csv,`

## Line 55

````cpp
/// then `events`, the number of lines but the header in the run's event log, and `event_log`, a
````

Before: `std::string recording(std::string_view columns, std::string_view runs_csv,`

## Line 56

````cpp
/// 64-bit FNV-1a fingerprint of the log's bytes without carriage returns, in sixteen hexadecimal
````

Before: `std::string recording(std::string_view columns, std::string_view runs_csv,`

## Line 57

````cpp
/// digits. `event_logs` holds the log of each line, in order. Throws std::runtime_error when
````

Before: `std::string recording(std::string_view columns, std::string_view runs_csv,`

## Line 58

````cpp
/// `runs_csv` is not under `columns`, its runs and the logs differ in number, or a log cannot be
````

Before: `std::string recording(std::string_view columns, std::string_view runs_csv,`

## Line 59

````cpp
/// read.
````

Before: `std::string recording(std::string_view columns, std::string_view runs_csv,`

## Line 63

````cpp
/// Compares a recording with the current one as compare_runs() does, in every column the
````

Before: `std::vector<std::string> compare_recordings(std::string_view columns, std::string_view recorded,`

## Line 64

````cpp
/// recording has: one line per column that differs, per run missing from the recording, and,
````

Before: `std::vector<std::string> compare_recordings(std::string_view columns, std::string_view recorded,`

## Line 65

````cpp
/// when `whole`, per run of the recording that was not run now. A recording made before the
````

Before: `std::vector<std::string> compare_recordings(std::string_view columns, std::string_view recorded,`

## Line 66

````cpp
/// lab added columns has only some of them, in their order and with the key; the others are
````

Before: `std::vector<std::string> compare_recordings(std::string_view columns, std::string_view recorded,`

## Line 67

````cpp
/// not compared (unrecorded_columns() names them) until the recording is made anew. Throws
````

Before: `std::vector<std::string> compare_recordings(std::string_view columns, std::string_view recorded,`

## Line 68

````cpp
/// std::runtime_error when the current header is not recording_header(`columns`), the
````

Before: `std::vector<std::string> compare_recordings(std::string_view columns, std::string_view recorded,`

## Line 69

````cpp
/// recording's not part of it, or a line has the wrong number of fields.
````

Before: `std::vector<std::string> compare_recordings(std::string_view columns, std::string_view recorded,`

## Line 73

````cpp
/// The lab's compared `columns` after the key that the earlier table `earlier` (a runs.csv or a
````

Before: `std::vector<std::string> unrecorded_columns(std::string_view columns, std::string_view earlier);`

## Line 74

````cpp
/// recording text) does not have, which compare_runs() and compare_recordings() therefore do
````

Before: `std::vector<std::string> unrecorded_columns(std::string_view columns, std::string_view earlier);`

## Line 75

````cpp
/// not compare; empty for a table with every column.
````

Before: `std::vector<std::string> unrecorded_columns(std::string_view columns, std::string_view earlier);`

## Line 78

````cpp
/// Compares the event logs `files`, relative paths, under two directories byte for byte; one
````

Before: `std::vector<std::string> compare_event_logs(std::span<const std::filesystem::path> files,`

## Line 79

````cpp
/// line per log that differs or is missing in either.
````

Before: `std::vector<std::string> compare_event_logs(std::span<const std::filesystem::path> files,`

## Line 83

````cpp
// namespace bench
````
