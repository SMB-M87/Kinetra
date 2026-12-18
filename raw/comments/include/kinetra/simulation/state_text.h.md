# Comments of include/kinetra/simulation/state_text.h

Raw material, not published: the comments removed from `include/kinetra/simulation/state_text.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// The state of a mechanism as lines of words, for a snapshot (snapshot.h): each line starts
````

Before: `namespace kinetra {`

## Line 19

````cpp
/// with a tag, then its values as exact text (exact_text.h). A mechanism writes its state with
````

Before: `namespace kinetra {`

## Line 20

````cpp
/// a StateWriter in store_state() and reads it back with a StateReader in restore_state(); the
````

Before: `namespace kinetra {`

## Line 21

````cpp
/// rules it was built with are not part of it, so it restores into an object built with the
````

Before: `namespace kinetra {`

## Line 22

````cpp
/// same rules. A reader throws std::runtime_error, naming the tag, on any line it did not expect.
````

Before: `namespace kinetra {`

## Line 25

````cpp
/// A value a StateWriter writes and a StateReader reads: a truth value, a whole number, an
````

Before: `template <class T>`

## Line 26

````cpp
/// enumeration, a float, a double or a Vec2.
````

Before: `template <class T>`

## Line 31

````cpp
/// Writes tagged lines of exact words to a stream.
````

Before: `class StateWriter {`

## Line 39

````cpp
/// Ends the current line and starts one with `tag`, a single word.
````

Before: `StateWriter &line(std::string_view tag) {`

## Line 46

````cpp
/// Appends `value` to the current line as one word, a Vec2 as two.
````

Before: `template <StateValue T> StateWriter &operator<<(T value) {`

## Line 51

````cpp
/// Appends 0 for no value, or 1 and the value.
````

Before: `template <StateValue T> StateWriter &operator<<(const std::optional<T> &value) {`

## Line 58

````cpp
/// Writes `values` as one line: `tag`, their count, then each value. On one line, a lost
````

Before: `template <StateValue T> StateWriter &list(std::string_view tag, const std::vector<T> &values) {`

## Line 59

````cpp
/// value or count cannot pass for another line.
````

Before: `template <StateValue T> StateWriter &list(std::string_view tag, const std::vector<T> &values) {`

## Line 67

````cpp
/// Writes a line `tag` with the count of the lines that follow it.
````

Before: `StateWriter &count(std::string_view tag, std::size_t count) { return line(tag) << count; }`

## Line 69

````cpp
/// Ends the current line, if any.
````

Before: `void end_line() {`

## Line 95

````cpp
/// Reads the lines a StateWriter wrote, checking each tag and each word. A restore_state() may
````

Before: `class StateReader {`

## Line 96

````cpp
/// end on an open line; a reader of a whole state calls end_line() once it has read the last
````

Before: `class StateReader {`

## Line 97

````cpp
/// value, so that a word too many there is refused as well.
````

Before: `class StateReader {`

## Line 102

````cpp
/// Reads the next line; throws unless it starts with `tag`. The values that follow are
````

Before: `StateReader &line(std::string_view tag) {`

## Line 103

````cpp
/// read with operator>> or value(), and end_line() checks that none is left.
````

Before: `StateReader &line(std::string_view tag) {`

## Line 120

````cpp
/// The next value of the current line.
````

Before: `template <StateValue T> T value() {`

## Line 146

````cpp
/// The next value of the current line, an enumerator from the first one to `last`. Throws
````

Before: `template <class E>`

## Line 147

````cpp
/// for any other number.
````

Before: `template <class E>`

## Line 157

````cpp
/// The count StateWriter::count() wrote under `tag`. Throws when it is above `most`.
````

Before: `std::size_t count(std::string_view tag, std::size_t most = std::size_t{1} << 24) {`

## Line 164

````cpp
/// The values StateWriter::list() wrote under `tag`. Throws when there are more than `most`.
````

Before: `template <StateValue T>`

## Line 175

````cpp
/// Checks that the current line has no value left.
````

Before: `void end_line() {`

## Line 195

````cpp
// namespace kinetra
````
