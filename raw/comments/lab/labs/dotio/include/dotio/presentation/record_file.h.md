# Comments of labs/dotio/include/dotio/presentation/record_file.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/presentation/record_file.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// Where Dotio's record book is kept: the entry `dotio/record.json` of a Lab store, in the
````

Before: `namespace dotio {`

## Line 12

````cpp
/// format `dotio.record`.
````

Before: `namespace dotio {`

## Line 15

````cpp
/// The store entry that holds Dotio's record book.
````

Before: `inline constexpr std::string_view record_entry = "dotio/record.json";`

## Line 18

````cpp
/// The record book's format, `dotio.record`, version 1: `data` holds an object per difficulty
````

Before: `[[nodiscard]] const kinetra_lab::Document &record_format();`

## Line 19

````cpp
/// with a record (`easy`, `medium`, `hard`, `legendary`), each with `seconds_survived`, `kills`,
````

Before: `[[nodiscard]] const kinetra_lab::Document &record_format();`

## Line 20

````cpp
/// `highest_bolt_speed` and `date`.
````

Before: `[[nodiscard]] const kinetra_lab::Document &record_format();`

## Line 23

````cpp
/// The record book as the `data` of its format.
````

Before: `[[nodiscard]] nlohmann::json record_data(const RecordBook &book);`

## Line 25

````cpp
/// The record book in `data`. Throws nlohmann::json::exception or std::invalid_argument for data
````

Before: `[[nodiscard]] RecordBook record_book(const nlohmann::json &data);`

## Line 26

````cpp
/// that is no record book: a missing or mistyped field (kills not a whole number, a date not
````

Before: `[[nodiscard]] RecordBook record_book(const nlohmann::json &data);`

## Line 27

````cpp
/// `YYYY-MM-DD`), or a negative or nonfinite number.
````

Before: `[[nodiscard]] RecordBook record_book(const nlohmann::json &data);`

## Line 30

````cpp
/// A record book read from a store, and what the read found.
````

Before: `struct LoadedRecords {`

## Line 35

````cpp
/// The record book saved in `store`, or an empty one: when there is none, when a newer build
````

Before: `[[nodiscard]] LoadedRecords load_records(kinetra_lab::Store &store);`

## Line 36

````cpp
/// saved it (kept as it is), or when it cannot be read (set aside as `<entry>.unreadable`, or
````

Before: `[[nodiscard]] LoadedRecords load_records(kinetra_lab::Store &store);`

## Line 37

````cpp
/// kept where it is when the store has no room for the copy).
````

Before: `[[nodiscard]] LoadedRecords load_records(kinetra_lab::Store &store);`

## Line 39

````cpp
/// Saves `book` into `store`; returns false when a newer build's book is kept instead, when an
````

Before: `bool save_records(kinetra_lab::Store &store, const RecordBook &book);`

## Line 40

````cpp
/// unreadable book could not be set aside, or when the store has no room.
````

Before: `bool save_records(kinetra_lab::Store &store, const RecordBook &book);`

## Line 43

````cpp
// namespace dotio
````
