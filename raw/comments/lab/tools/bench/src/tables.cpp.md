# Comments of tools/bench/src/tables.cpp

Raw material, not published: the comments removed from `tools/bench/src/tables.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// The columns runs.csv adds after the compared ones; they differ between two runs of the same
````

Before: `constexpr std::string_view timing_columns = ",elapsed_ms,ticks_per_second,replay";`

## Line 13

````cpp
/// experiment.
````

Before: `constexpr std::string_view timing_columns = ",elapsed_ms,ticks_per_second,replay";`

## Line 15

````cpp
/// The columns recording.csv adds after the compared ones.
````

Before: `constexpr std::string_view log_columns = ",events,event_log";`

## Line 17

````cpp
/// The key of a run: its variant, scenario and seed.
````

Before: `constexpr std::size_t key_columns = 3;`

## Line 22

````cpp
/// A table's column names and its runs by key, in their order.
````

Before: `struct Table {`

## Line 28

````cpp
/// Whether `header`'s names are some of `full`'s, in `full`'s order, with the key first.
````

Before: `bool part_of(const std::vector<std::string> &header, const std::vector<std::string> &full) {`

## Line 42

````cpp
/// The runs of a table under `header` by key, in their order; `which` names the table in an
````

Before: `Table read_table(std::string_view text, std::string_view header, const std::string &which,`

## Line 43

````cpp
/// error. With `partial`, the table may have only some of `header`'s columns, in its order and
````

Before: `Table read_table(std::string_view text, std::string_view header, const std::string &which,`

## Line 44

````cpp
/// with the key: an earlier table written before columns were added. A line may end in a
````

Before: `Table read_table(std::string_view text, std::string_view header, const std::string &which,`

## Line 45

````cpp
/// carriage return, as a checkout on Windows can give a recording.
````

Before: `Table read_table(std::string_view text, std::string_view header, const std::string &which,`

## Line 79

````cpp
/// The differences between two tables of runs, in `before`'s columns after the key that are
````

Before: `std::vector<std::string> compare_tables(const Table &before, const Table &now,`

## Line 80

````cpp
/// among `compared`, each with the column of that name in `now`: one line per column that
````

Before: `std::vector<std::string> compare_tables(const Table &before, const Table &now,`

## Line 81

````cpp
/// differs, per run of `now` that `before` lacks, and, when `whole`, per run of `before` that
````

Before: `std::vector<std::string> compare_tables(const Table &before, const Table &now,`

## Line 82

````cpp
/// `now` lacks. `earlier` names `before` in those lines.
````

Before: `std::vector<std::string> compare_tables(const Table &before, const Table &now,`

## Line 86

````cpp
// Each compared column of `before` with its index in `now`.
````

Before: `std::vector<std::pair<std::size_t, std::size_t>> columns;`

## Line 114

````cpp
/// The names of `table`'s columns after the key that `earlier`, a header, lacks.
````

Before: `std::vector<std::string> missing_columns(std::string_view table, std::string_view earlier) {`

## Line 124

````cpp
/// The first line of `text`, without a carriage return.
````

Before: `std::string first_line(std::string_view text) {`

## Line 131

````cpp
// namespace
````

Before: `void write_csv_field(std::ostream &out, std::string_view field) {`

## Line 226

````cpp
// The log's lines but the header, and its fingerprint; carriage returns are left out of
````

Before: `const auto log = read_file(event_logs[i]);`

## Line 227

````cpp
// both, so a log written on Windows gives the same two values.
````

Before: `const auto log = read_file(event_logs[i]);`

## Line 262

````cpp
// namespace bench
````
