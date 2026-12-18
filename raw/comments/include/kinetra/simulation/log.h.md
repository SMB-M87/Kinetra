# Comments of include/kinetra/simulation/log.h

Raw material, not published: the comments removed from `include/kinetra/simulation/log.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 26

````cpp
/// How much a record matters, most severe first. A level set on a category or a sink lets
````

Before: `enum class LogLevel : std::uint8_t { off, error, warn, info, debug, trace };`

## Line 27

````cpp
/// records of that level and every more severe one through; `off` lets none through and is
````

Before: `enum class LogLevel : std::uint8_t { off, error, warn, info, debug, trace };`

## Line 28

````cpp
/// never the level of a record.
````

Before: `enum class LogLevel : std::uint8_t { off, error, warn, info, debug, trace };`

## Line 31

````cpp
/// The lowercase name of `level` ("off", "error", "warn", "info", "debug", "trace"), as the
````

Before: `constexpr std::string_view to_string(LogLevel level) {`

## Line 32

````cpp
/// sinks write it and parse_log_level() reads it.
````

Before: `constexpr std::string_view to_string(LogLevel level) {`

## Line 51

````cpp
/// The level that to_string() names `name`, or std::nullopt for any other text, including
````

Before: `constexpr std::optional<LogLevel> parse_log_level(std::string_view name) {`

## Line 52

````cpp
/// another case: a command line's `--log-level` reads through this.
````

Before: `constexpr std::optional<LogLevel> parse_log_level(std::string_view name) {`

## Line 61

````cpp
/// The value of a record's field: a truth value, a whole number, a number or text.
````

Before: `using LogValue = std::variant<bool, std::int64_t, std::uint64_t, double, std::string>;`

## Line 64

````cpp
/// One named value of a record, such as `{"seed", 42}`. Signed whole numbers are kept as
````

Before: `struct LogField {`

## Line 65

````cpp
/// std::int64_t, unsigned ones as std::uint64_t, floating-point ones as double and anything a
````

Before: `struct LogField {`

## Line 66

````cpp
/// std::string can be built from as text, which is UTF-8: the JSON sink passes bytes of 0x80
````

Before: `struct LogField {`

## Line 67

````cpp
/// and above as they are. A `char` is a whole number (its code, negative above 0x7f where
````

Before: `struct LogField {`

## Line 68

````cpp
/// `char` is signed), not text: pass `std::string(1, c)` for a character.
````

Before: `struct LogField {`

## Line 92

````cpp
/// When a record was written: the simulation tick and the drawn frame that the run set with
````

Before: `struct LogTime {`

## Line 93

````cpp
/// Log::set_time(). A headless run leaves `frame` at 0.
````

Before: `struct LogTime {`

## Line 100

````cpp
/// One record of a log: when, how severe, about what, the message, and named values.
````

Before: `struct LogRecord {`

## Line 104

````cpp
/// Dotted, lowercase, most general part first: `simulation.pipeline`, `runtime.window`,
````

Before: `std::string category{};`

## Line 105

````cpp
/// `<lab>.<topic>`.
````

Before: `std::string category{};`

## Line 112

````cpp
/// What Log::write_from() and write_events() build only when a record will be written: the
````

Before: `struct LogEntry {`

## Line 113

````cpp
/// message and the fields of a record.
````

Before: `struct LogEntry {`

## Line 121

````cpp
/// Appends `text` to `out` escaped as inside a JSON string, without the quotes: `"` and `\`
````

Before: `inline void append_escaped(std::string &out, std::string_view text) {`

## Line 122

````cpp
/// escaped, control characters as `\n`, `\t`, `\r` or `\u00XX`, every other byte as is
````

Before: `inline void append_escaped(std::string &out, std::string_view text) {`

## Line 123

````cpp
/// (UTF-8 passes through). The result holds no line break.
````

Before: `inline void append_escaped(std::string &out, std::string_view text) {`

## Line 156

````cpp
/// Appends `text` to `out` as a JSON string: append_escaped() between quotes.
````

Before: `inline void append_json_string(std::string &out, std::string_view text) {`

## Line 163

````cpp
/// Appends `value` as a JSON value: true or false, a whole number, the shortest decimal that
````

Before: `inline void append_json_value(std::string &out, const LogValue &value) {`

## Line 164

````cpp
/// reads back as the same double (null when it is not finite), or a JSON string.
````

Before: `inline void append_json_value(std::string &out, const LogValue &value) {`

## Line 190

````cpp
// namespace detail
````

Before: `inline std::string to_json_line(const LogRecord &record) {`

## Line 192

````cpp
/// `record` as one JSON object without a line break:
````

Before: `inline std::string to_json_line(const LogRecord &record) {`

## Line 193

````cpp
/// `{"tick":12,"frame":3,"level":"info","category":"simulation.pipeline","message":"...","fields":{"seed":42}}`.
````

Before: `inline std::string to_json_line(const LogRecord &record) {`

## Line 194

````cpp
/// The keys come in this order; a field repeated in `fields` is written as often as it occurs.
````

Before: `inline std::string to_json_line(const LogRecord &record) {`

## Line 218

````cpp
/// `record` as one readable line without a line break, for a person at a terminal:
````

Before: `inline std::string to_text_line(const LogRecord &record) {`

## Line 219

````cpp
/// `[tick 12 frame 3] info simulation.pipeline: message seed=42 name="text"`. Values are
````

Before: `inline std::string to_text_line(const LogRecord &record) {`

## Line 220

````cpp
/// written as in to_json_line(), so text is quoted and escaped; the category, the message and
````

Before: `inline std::string to_text_line(const LogRecord &record) {`

## Line 221

````cpp
/// the keys are escaped the same way without quotes, so a line break in them stays `\n`.
````

Before: `inline std::string to_text_line(const LogRecord &record) {`

## Line 242

````cpp
/// Where a Log's records go. A sink has a level of its own, fixed at construction, so one
````

Before: `class LogSink {`

## Line 243

````cpp
/// log can write everything to a file and only warnings to a terminal. Log calls write()
````

Before: `class LogSink {`

## Line 244

````cpp
/// only with records the sink accepts().
````

Before: `class LogSink {`

## Line 247

````cpp
/// A sink that accepts records of `level` and more severe ones; `off` accepts none.
````

Before: `explicit LogSink(LogLevel level) : level_(level) {}`

## Line 253

````cpp
/// The least severe level this sink accepts.
````

Before: `LogLevel level() const { return level_; }`

## Line 255

````cpp
/// Whether a record of `level` goes to this sink.
````

Before: `bool accepts(LogLevel level) const { return level != LogLevel::off && level <= level_; }`

## Line 257

````cpp
/// Takes one record. An exception passes on to the caller of Log::write().
````

Before: `virtual void write(const LogRecord &record) = 0;`

## Line 264

````cpp
/// Keeps the last `capacity` records in memory, oldest first: for tests, and for the records
````

Before: `class RingLogSink final : public LogSink {`

## Line 265

````cpp
/// just before a fault, which an application dumps when it fails.
````

Before: `class RingLogSink final : public LogSink {`

## Line 268

````cpp
/// Throws std::invalid_argument when `capacity` is 0.
````

Before: `explicit RingLogSink(std::size_t capacity, LogLevel level = LogLevel::trace)`

## Line 283

````cpp
/// The records kept, oldest first. Valid until the next write() or clear().
````

Before: `const std::deque<LogRecord> &records() const { return records_; }`

## Line 285

````cpp
/// How many records were dropped to keep at most capacity() since the last clear().
````

Before: `std::uint64_t dropped() const { return dropped_; }`

## Line 288

````cpp
/// Removes every record and resets dropped().
````

Before: `void clear() {`

## Line 300

````cpp
/// Writes each record as one line of to_json_line() to a stream it borrows: the stream must
````

Before: `class JsonLinesLogSink final : public LogSink {`

## Line 301

````cpp
/// outlive the sink. Flushes after a record of level error, so a crash right after it still
````

Before: `class JsonLinesLogSink final : public LogSink {`

## Line 302

````cpp
/// leaves it on disk; otherwise the stream flushes when it wants to.
````

Before: `class JsonLinesLogSink final : public LogSink {`

## Line 317

````cpp
/// Writes each record as one line of to_text_line() to a stream it borrows, such as
````

Before: `class TextLogSink final : public LogSink {`

## Line 318

````cpp
/// std::cerr: the stream must outlive the sink. Flushes after every record, as a terminal
````

Before: `class TextLogSink final : public LogSink {`

## Line 319

````cpp
/// wants.
````

Before: `class TextLogSink final : public LogSink {`

## Line 329

````cpp
/// The log of one run: records by level and category, each stamped with the run's tick and
````

Before: `class Log {`

## Line 330

````cpp
/// frame, written to the sinks the run added. The run owns it and passes it by reference to
````

Before: `class Log {`

## Line 331

````cpp
/// what logs; there is no global log.
````

Before: `class Log {`

## Line 332

````cpp
///
````

Before: `class Log {`

## Line 333

````cpp
/// A category's level decides which of its records are written: the level set for the
````

Before: `class Log {`

## Line 334

````cpp
/// longest dotted prefix of the category (`simulation` covers `simulation.pipeline`), or the
````

Before: `class Log {`

## Line 335

````cpp
/// default level for a category nothing was set for. A record is written only when its
````

Before: `class Log {`

## Line 336

````cpp
/// category's level and at least one sink accept it; enabled() answers that before anything
````

Before: `class Log {`

## Line 337

````cpp
/// is formatted, and write_from() builds a record only then. A log without sinks writes
````

Before: `class Log {`

## Line 338

````cpp
/// nothing, so logging that is off costs one comparison.
````

Before: `class Log {`

## Line 339

````cpp
///
````

Before: `class Log {`

## Line 340

````cpp
/// The log only observes: no decision of the simulation may read it, so a run gives the same
````

Before: `class Log {`

## Line 341

````cpp
/// result with any levels and sinks. Not thread-safe: one thread writes at a time.
````

Before: `class Log {`

## Line 344

````cpp
/// A log without sinks, whose categories all have `level` until set_level() says otherwise.
````

Before: `explicit Log(LogLevel level = LogLevel::info) : default_level_(level) {}`

## Line 352

````cpp
/// Sets the level of every category that has none of its own.
````

Before: `void set_level(LogLevel level) {`

## Line 357

````cpp
/// Sets the level of `category` and of every category below it (`a.b` covers `a.b.c`,
````

Before: `void set_level(std::string_view category, LogLevel level) {`

## Line 358

````cpp
/// not `a.bc`), replacing an earlier level of exactly that category. Throws
````

Before: `void set_level(std::string_view category, LogLevel level) {`

## Line 359

````cpp
/// std::invalid_argument unless `category` is one or more nonempty parts joined by dots.
````

Before: `void set_level(std::string_view category, LogLevel level) {`

## Line 373

````cpp
/// The level that applies to `category`: its longest prefix's, or the default.
````

Before: `LogLevel level(std::string_view category) const {`

## Line 385

````cpp
/// Adds a sink built from `args`, which the log owns; returns it, valid for the log's
````

Before: `template <std::derived_from<LogSink> Sink, class... Args> Sink &add_sink(Args &&...args) {`

## Line 386

````cpp
/// lifetime. Sinks receive records in the order they were added.
````

Before: `template <std::derived_from<LogSink> Sink, class... Args> Sink &add_sink(Args &&...args) {`

## Line 395

````cpp
/// Whether a record of `level` in `category` would be written. Cheap when no sink or no
````

Before: `bool enabled(std::string_view category, LogLevel level) const {`

## Line 396

````cpp
/// category accepts `level`: one comparison.
````

Before: `bool enabled(std::string_view category, LogLevel level) const {`

## Line 403

````cpp
/// Sets the tick and frame of the records written from now on. The run calls this at
````

Before: `void set_time(LogTime time) { time_ = time; }`

## Line 404

````cpp
/// the start of each tick (and frame); it does not change by itself.
````

Before: `void set_time(LogTime time) { time_ = time; }`

## Line 408

````cpp
/// Writes a record of `level` in `category` to every sink that accepts it, if enabled().
````

Before: `void write(LogLevel level, std::string_view category, std::string_view message,`

## Line 415

````cpp
/// Writes the record whose message and fields `make()` returns, as a LogEntry or as a
````

Before: `template <class Make>`

## Line 416

````cpp
/// message alone; calls `make` only if enabled(). An exception from `make` passes on and
````

Before: `template <class Make>`

## Line 417

````cpp
/// writes nothing.
````

Before: `template <class Make>`

## Line 459

````cpp
/// The least severe level any record could be written at: the most permissive of the
````

Before: `void update_ceiling() {`

## Line 460

````cpp
/// category levels, capped by the most permissive sink.
````

Before: `void update_ceiling() {`

## Line 483

````cpp
/// Writes `events` as records of `level` in `category`, one each, in order: the adapter from
````

Before: `template <class Event, class Describe>`

## Line 484

````cpp
/// an EventLog (pass `event_log.events()`, or the part of it not yet written) to a Log.
````

Before: `template <class Event, class Describe>`

## Line 485

````cpp
/// `describe(event)` returns the LogEntry of an event, or its message alone; it is not called
````

Before: `template <class Event, class Describe>`

## Line 486

````cpp
/// when the log would not write the records.
````

Before: `template <class Event, class Describe>`

## Line 497

````cpp
// namespace kinetra
````
