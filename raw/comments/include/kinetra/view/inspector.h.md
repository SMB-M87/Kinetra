# Comments of include/kinetra/view/inspector.h

Raw material, not published: the comments removed from `include/kinetra/view/inspector.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// What an inspector row's value is as data, beside its display text: nothing (the text is all
````

Before: `using InspectorValue = std::variant<std::monostate, bool, std::int64_t, double, Vec2, std::string>;`

## Line 19

````cpp
/// there is), a truth value, a whole number, a number in the row's units, a vector in them, or
````

Before: `using InspectorValue = std::variant<std::monostate, bool, std::int64_t, double, Vec2, std::string>;`

## Line 20

````cpp
/// text. A program reads this instead of parsing the text (kinetra/control/interpreter.h).
````

Before: `using InspectorValue = std::variant<std::monostate, bool, std::int64_t, double, Vec2, std::string>;`

## Line 23

````cpp
/// One read-only diagnostic value, with units in the display text where applicable.
````

Before: `struct InspectorRow {`

## Line 25

````cpp
/// Left-hand label and right-hand display value.
````

Before: `std::string label, value;`

## Line 27

````cpp
/// The same value as data, in the units of the display text; empty on a row that only has
````

Before: `InspectorValue typed{};`

## Line 28

````cpp
/// its text. inspector_row() fills both from one value.
````

Before: `InspectorValue typed{};`

## Line 32

````cpp
/// A heading and its rows, in presentation order.
````

Before: `struct InspectorGroup {`

## Line 34

````cpp
/// Optional heading above the rows.
````

Before: `std::string heading;`

## Line 36

````cpp
/// Rows in reading order.
````

Before: `std::vector<InspectorRow> rows;`

## Line 40

````cpp
/// The details for one selected object at one instant. Owns all text and needs no runtime.
````

Before: `struct InspectorSnapshot {`

## Line 42

````cpp
/// The text shown in the fixed title bar.
````

Before: `std::string title;`

## Line 44

````cpp
/// Groups in reading order.
````

Before: `std::vector<InspectorGroup> groups;`

## Line 46

````cpp
/// Whether the title bar offers a check LOCKED, and whether it is on: empty shows none.
````

Before: `std::optional<bool> lock{};`

## Line 47

````cpp
/// The application keeps the state and changes it on InspectorInput::toggle_lock; what
````

Before: `std::optional<bool> lock{};`

## Line 48

````cpp
/// locking does, such as keeping the camera on the selected object, is its own.
````

Before: `std::optional<bool> lock{};`

## Line 52

````cpp
/// Format a number as locale-independent inspector text. Precision is clamped to the
````

Before: `inline std::string inspector_number(double value, int digits = 5) {`

## Line 53

````cpp
/// significant-digit range that a double can represent.
````

Before: `inline std::string inspector_number(double value, int digits = 5) {`

## Line 61

````cpp
/// Format a two-dimensional value followed by its display units.
````

Before: `inline std::string inspector_vector(kinetra::Vec2 value, std::string_view unit) {`

## Line 68

````cpp
/// A row of `value` as text (inspector_number, then `unit`) and as data, a double.
````

Before: `template <std::floating_point T>`

## Line 75

````cpp
/// A row of `value` as text (inspector_vector) and as data.
````

Before: `inline InspectorRow inspector_row(std::string label, kinetra::Vec2 value, std::string_view unit = {}) {`

## Line 79

````cpp
/// A row of a whole number as text and as data: a std::int64_t, or the text itself for an
````

Before: `template <std::integral T>`

## Line 80

````cpp
/// unsigned number above std::int64_t's range, so the data never contradicts the text.
````

Before: `template <std::integral T>`

## Line 90

````cpp
/// A row of a truth value: the text `on` or `off`, unless `text` says otherwise, and the value
````

Before: `inline InspectorRow inspector_row(std::string label, bool value, std::string text = {}) {`

## Line 91

````cpp
/// as data.
````

Before: `inline InspectorRow inspector_row(std::string label, bool value, std::string text = {}) {`

## Line 97

````cpp
// namespace kinetra
````
