# Comments of labs/shared/include/kinetra_lab/run_log.h

Raw material, not published: the comments removed from `labs/shared/include/kinetra_lab/run_log.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 21

````cpp
/// The run log of a Lab program (SMB-M87/Kinetra#402): the `--log` and `--log-level` options,
````

Before: `namespace kinetra_lab {`

## Line 22

````cpp
/// read the same way by every executable, and the file of one run. The log itself, its levels,
````

Before: `namespace kinetra_lab {`

## Line 23

````cpp
/// categories and sinks are Kinetra's (`kinetra/simulation/log.h`); the options, the file's
````

Before: `namespace kinetra_lab {`

## Line 24

````cpp
/// name and its folder are Lab's.
````

Before: `namespace kinetra_lab {`

## Line 27

````cpp
/// What `--log` and `--log-level` asked for.
````

Before: `struct LogOptions {`

## Line 29

````cpp
/// `--log DIR`: the folder that gets the run's file of JSON lines; none writes no file.
````

Before: `std::optional<std::filesystem::path> folder{};`

## Line 31

````cpp
/// Each `--log-level`, in the order given: an empty category is the default level.
````

Before: `std::vector<std::pair<std::string, kinetra::LogLevel>> levels{};`

## Line 35

````cpp
/// The options in a program's usage line.
````

Before: `inline constexpr std::string_view log_usage = "[--log DIR|data] [--log-level [CATEGORY=]LEVEL]";`

## Line 38

````cpp
/// The `--log` value that names the data folder's `logs` folder instead of a folder of that name
````

Before: `inline constexpr std::string_view log_in_data_folder = "data";`

## Line 39

````cpp
/// (`./data` names that one).
````

Before: `inline constexpr std::string_view log_in_data_folder = "data";`

## Line 42

````cpp
/// The window size a Lab program passes to kinetra::Runtime with its log, which the constructor
````

Before: `inline constexpr int window_width = 1280;`

## Line 43

````cpp
/// takes after the size: the runtime's own default.
````

Before: `inline constexpr int window_width = 1280;`

## Line 47

````cpp
/// Reads `value` into `options` when `option` is `--log` or `--log-level`, and returns whether
````

Before: `bool log_argument(std::string_view option, std::string_view value, LogOptions &options);`

## Line 48

````cpp
/// it was one of them. `--log DIR` takes a folder, made when the run starts, or `data` for
````

Before: `bool log_argument(std::string_view option, std::string_view value, LogOptions &options);`

## Line 49

````cpp
/// `<data folder>/logs` (the default data_folder(), not a `--data DIR`, which the option does
````

Before: `bool log_argument(std::string_view option, std::string_view value, LogOptions &options);`

## Line 50

````cpp
/// not see); `--log-level` takes `LEVEL` for the default or
````

Before: `bool log_argument(std::string_view option, std::string_view value, LogOptions &options);`

## Line 51

````cpp
/// `CATEGORY=LEVEL`, a level of kinetra::parse_log_level(). Throws std::invalid_argument for an
````

Before: `bool log_argument(std::string_view option, std::string_view value, LogOptions &options);`

## Line 52

````cpp
/// unknown level or a malformed category, so a typo stops the program before it starts.
````

Before: `bool log_argument(std::string_view option, std::string_view value, LogOptions &options);`

## Line 55

````cpp
/// The name of a run's file: `<lab>-<seed>-<YYYYMMDD-HHMMSS>.jsonl`, `time` in UTC to the
````

Before: `std::string log_file_name(std::string_view lab, std::uint32_t seed,`

## Line 56

````cpp
/// second (time_stamp()), so the files of one folder sort by lab, seed and start.
````

Before: `std::string log_file_name(std::string_view lab, std::uint32_t seed,`

## Line 60

````cpp
/// The records a RunLog keeps in memory for a fault (RunLog::write_fault()).
````

Before: `inline constexpr std::size_t fault_records = 1000;`

## Line 63

````cpp
/// The log of one run, which the program owns and passes down by reference: never global.
````

Before: `class RunLog {`

## Line 64

````cpp
///
````

Before: `class RunLog {`

## Line 65

````cpp
/// Writes warnings and errors as readable lines to `errors` (the standard error, as
````

Before: `class RunLog {`

## Line 66

````cpp
/// kinetra::Runtime's own log does), those that the levels let through: `--log-level error`
````

Before: `class RunLog {`

## Line 67

````cpp
/// or `off` on a category silences its warnings there too. With a folder in the options it also writes every
````

Before: `class RunLog {`

## Line 68

````cpp
/// record its levels let through, at any level, as JSON lines to a new file in that folder (log_file_name(),
````

Before: `class RunLog {`

## Line 69

````cpp
/// with `-2`, `-3`, ... before `.jsonl` when the name is taken). The levels are the options' (`info` by
````

Before: `class RunLog {`

## Line 70

````cpp
/// default), so a log without a folder costs one comparison per record below `warn`. Writes `<lab>.run`
````

Before: `class RunLog {`

## Line 71

````cpp
/// `started` with the seed and the file at once; the program then writes its configuration and its events in
````

Before: `class RunLog {`

## Line 72

````cpp
/// categories `<lab>.<topic>`.
````

Before: `class RunLog {`

## Line 73

````cpp
///
````

Before: `class RunLog {`

## Line 74

````cpp
/// It also keeps the last fault_records records its levels let through in a ring, which
````

Before: `class RunLog {`

## Line 75

````cpp
/// write_fault() leaves behind with a snapshot of the state when a tick throws (SMB-M87/Kinetra#426).
````

Before: `class RunLog {`

## Line 78

````cpp
/// Throws std::runtime_error when the folder cannot be made or the file not opened,
````

Before: `RunLog(const LogOptions &options, std::string_view lab, std::uint32_t seed, std::ostream &errors);`

## Line 79

````cpp
/// std::invalid_argument for an empty `lab`.
````

Before: `RunLog(const LogOptions &options, std::string_view lab, std::uint32_t seed, std::ostream &errors);`

## Line 88

````cpp
/// The run's file, or none without a folder.
````

Before: `const std::optional<std::filesystem::path> &file() const { return file_; }`

## Line 90

````cpp
/// The last fault_records records the levels let through, oldest first.
````

Before: `const kinetra::RingLogSink &ring() const { return *ring_; }`

## Line 93

````cpp
/// Writes what a tick that threw leaves behind, by kinetra::write_fault(): the ring and an
````

Before: `std::optional<std::filesystem::path>`

## Line 94

````cpp
/// error record with `what` at the log's time as `<stem>.fault.jsonl`, and what `store`
````

Before: `std::optional<std::filesystem::path>`

## Line 95

````cpp
/// writes, the state's snapshot, as `<stem>.snapshot.txt`. `<stem>` is the run's file without
````

Before: `std::optional<std::filesystem::path>`

## Line 96

````cpp
/// `.jsonl`, or, without a folder, log_file_name()'s stem in the data folder's `logs`
````

Before: `std::optional<std::filesystem::path>`

## Line 97

````cpp
/// folder. Reports the files, or why they could not be written, on the errors stream as an
````

Before: `std::optional<std::filesystem::path>`

## Line 98

````cpp
/// error record and returns the snapshot's path or std::nullopt; never throws. The files are
````

Before: `std::optional<std::filesystem::path>`

## Line 99

````cpp
/// the last fault's: a second fault in the same run writes over the first's, which
````

Before: `std::optional<std::filesystem::path>`

## Line 100

````cpp
/// guarded_tick() never makes, as it lets the throw end the run.
````

Before: `std::optional<std::filesystem::path>`

## Line 105

````cpp
// Declared before the log, so the log and its sinks go first.
````

Before: `std::unique_ptr<std::ofstream> stream_;`

## Line 115

````cpp
/// Runs `tick()` and returns what it returns. When it throws a std::exception and `log` is not
````

Before: `template <class Store, class Tick> decltype(auto) guarded_tick(RunLog *log, Store &&store, Tick &&tick) {`

## Line 116

````cpp
/// null, writes the fault first (RunLog::write_fault()), with `store(out)` writing the state's
````

Before: `template <class Store, class Tick> decltype(auto) guarded_tick(RunLog *log, Store &&store, Tick &&tick) {`

## Line 117

````cpp
/// snapshot; the exception then propagates as it was.
````

Before: `template <class Store, class Tick> decltype(auto) guarded_tick(RunLog *log, Store &&store, Tick &&tick) {`

## Line 128

````cpp
// namespace kinetra_lab
````
