# Comments of tests/support/kinetra/testing/failure_artifacts.h

Raw material, not published: the comments removed from `tests/support/kinetra/testing/failure_artifacts.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// The evidence a failed test leaves behind: its log ring, seed and last inspector trace,
````

Before: `namespace kinetra::testing {`

## Line 15

````cpp
/// written into `$KINETRA_ARTIFACTS/<test>/` so that a red CI run can be read without running
````

Before: `namespace kinetra::testing {`

## Line 16

````cpp
/// it again. Linked as `Kinetra::TestArtifacts` by any doctest executable of Kinetra or
````

Before: `namespace kinetra::testing {`

## Line 17

````cpp
/// Kinetra-Lab; https://github.com/SMB-M87/Kinetra/wiki/Work-workbench says where CI keeps the folder.
````

Before: `namespace kinetra::testing {`

## Line 20

````cpp
/// The environment variable that names the folder the evidence goes into. When it is unset
````

Before: `inline constexpr std::string_view artifacts_variable = "KINETRA_ARTIFACTS";`

## Line 21

````cpp
/// or empty, nothing is written, so a local run leaves no files.
````

Before: `inline constexpr std::string_view artifacts_variable = "KINETRA_ARTIFACTS";`

## Line 24

````cpp
/// The folder `artifacts_variable` names, or std::nullopt when it is unset or empty.
````

Before: `std::optional<std::filesystem::path> artifacts_root();`

## Line 27

````cpp
/// A folder name for a test: `source` (the test's file, of which only the stem is kept) and
````

Before: `std::string artifact_folder_name(std::string_view source, std::string_view test);`

## Line 28

````cpp
/// `test` (the case name) joined by a dot, every byte outside `A-Z a-z 0-9 - _ .` made `_`, runs
````

Before: `std::string artifact_folder_name(std::string_view source, std::string_view test);`

## Line 29

````cpp
/// of `_` made one. A name longer than 120 bytes keeps its first 111 and ends in `-` and 8 hex
````

Before: `std::string artifact_folder_name(std::string_view source, std::string_view test);`

## Line 30

````cpp
/// digits of a hash of the whole name, so the path stays short on Windows and names that share
````

Before: `std::string artifact_folder_name(std::string_view source, std::string_view test);`

## Line 31

````cpp
/// their start stay apart.
````

Before: `std::string artifact_folder_name(std::string_view source, std::string_view test);`

## Line 32

````cpp
/// `("tests/log_tests.cpp", "a ring keeps the last records")` gives
````

Before: `std::string artifact_folder_name(std::string_view source, std::string_view test);`

## Line 33

````cpp
/// `log_tests.a_ring_keeps_the_last_records`.
````

Before: `std::string artifact_folder_name(std::string_view source, std::string_view test);`

## Line 36

````cpp
/// `snapshot` as plain text, one line per row: the title (with `[locked]` or `[unlocked]`
````

Before: `std::string inspector_text(const InspectorSnapshot &snapshot);`

## Line 37

````cpp
/// when it offers a lock), then per group `## <heading>` when it has one and `<label>: <value>`
````

Before: `std::string inspector_text(const InspectorSnapshot &snapshot);`

## Line 38

````cpp
/// per row.
````

Before: `std::string inspector_text(const InspectorSnapshot &snapshot);`

## Line 41

````cpp
/// What a failed test leaves. Each part is optional; a part left empty writes no file.
````

Before: `struct FailureEvidence {`

## Line 43

````cpp
/// The test's case name, or the folder name given to FailureArtifacts' second constructor.
````

Before: `std::string test{};`

## Line 45

````cpp
/// The seed the test ran with: `seed.txt`.
````

Before: `std::optional<std::uint64_t> seed{};`

## Line 47

````cpp
/// The log ring's records, oldest first, one to_json_line() each: `log.jsonl`.
````

Before: `std::vector<LogRecord> log{};`

## Line 49

````cpp
/// How many records the ring dropped before those.
````

Before: `std::uint64_t log_dropped = 0;`

## Line 51

````cpp
/// The last inspector trace, as inspector_text() writes it: `inspector.txt`.
````

Before: `std::optional<std::string> inspector{};`

## Line 53

````cpp
/// Further files by name, such as a run log of Lab's `RunLog`: written as given.
````

Before: `std::vector<std::pair<std::string, std::string>> files{};`

## Line 57

````cpp
/// Writes `evidence` into `folder`, created when missing; the files directly in it are removed
````

Before: `void write_evidence(const std::filesystem::path &folder, const FailureEvidence &evidence);`

## Line 58

````cpp
/// first (not the folders below it, which are left as they are):
````

Before: `void write_evidence(const std::filesystem::path &folder, const FailureEvidence &evidence);`

## Line 59

````cpp
/// `evidence.json` (test, seed or null, records kept and dropped, the files written) and each
````

Before: `void write_evidence(const std::filesystem::path &folder, const FailureEvidence &evidence);`

## Line 60

````cpp
/// part's file. Throws std::filesystem::filesystem_error or std::ios_base::failure when a file
````

Before: `void write_evidence(const std::filesystem::path &folder, const FailureEvidence &evidence);`

## Line 61

````cpp
/// cannot be written, and std::invalid_argument, before anything is changed, for a file name
````

Before: `void write_evidence(const std::filesystem::path &folder, const FailureEvidence &evidence);`

## Line 62

````cpp
/// that is empty, `.` or `..`, holds a byte other than `A-Z a-z 0-9 - _ .`, or is the name of a
````

Before: `void write_evidence(const std::filesystem::path &folder, const FailureEvidence &evidence);`

## Line 63

````cpp
/// part's own file (`evidence.json`, `seed.txt`, `log.jsonl`, `inspector.txt`).
````

Before: `void write_evidence(const std::filesystem::path &folder, const FailureEvidence &evidence);`

## Line 66

````cpp
/// Collects a test's evidence while it runs and writes it when the test fails. Declare it
````

Before: `class FailureArtifacts {`

## Line 67

````cpp
/// after the log (or ring) it reads, at the top of a TEST_CASE: it is destroyed first, at the end
````

Before: `class FailureArtifacts {`

## Line 68

````cpp
/// of the case, and writes then when a check of the case failed while it lived or an exception
````

Before: `class FailureArtifacts {`

## Line 69

````cpp
/// is leaving the case. A subcase that passes in a later run of the case therefore leaves the
````

Before: `class FailureArtifacts {`

## Line 70

````cpp
/// evidence of one that failed before it. It never throws; a write that fails is
````

Before: `class FailureArtifacts {`

## Line 71

````cpp
/// reported on std::cerr.
````

Before: `class FailureArtifacts {`

## Line 72

````cpp
///
````

Before: `class FailureArtifacts {`

## Line 73

````cpp
/// ```cpp
````

Before: `class FailureArtifacts {`

## Line 74

````cpp
/// kinetra::Log log;
````

Before: `class FailureArtifacts {`

## Line 75

````cpp
/// const auto &ring = log.add_sink<kinetra::RingLogSink>(std::size_t{256});
````

Before: `class FailureArtifacts {`

## Line 76

````cpp
/// kinetra::testing::FailureArtifacts evidence;
````

Before: `class FailureArtifacts {`

## Line 77

````cpp
/// evidence.seed(seed);
````

Before: `class FailureArtifacts {`

## Line 78

````cpp
/// evidence.log(ring);
````

Before: `class FailureArtifacts {`

## Line 79

````cpp
/// ```
````

Before: `class FailureArtifacts {`

## Line 82

````cpp
/// Writes into `$KINETRA_ARTIFACTS/<artifact_folder_name(file, case)>`, the current doctest
````

Before: `FailureArtifacts();`

## Line 83

````cpp
/// case; inactive when the variable is unset or empty, or outside a test case.
````

Before: `FailureArtifacts();`

## Line 85

````cpp
/// Writes into `root / folder` on failure, whatever the environment says. A `folder` that is
````

Before: `FailureArtifacts(std::filesystem::path root, std::string folder);`

## Line 86

````cpp
/// empty, `.` or `..`, or holds a byte other than `A-Z a-z 0-9 - _ .`, leaves the object
````

Before: `FailureArtifacts(std::filesystem::path root, std::string folder);`

## Line 87

````cpp
/// inactive, reported on std::cerr.
````

Before: `FailureArtifacts(std::filesystem::path root, std::string folder);`

## Line 93

````cpp
/// The seed the test runs with.
````

Before: `void seed(std::uint64_t value) { evidence_.seed = value; }`

## Line 95

````cpp
/// The ring to copy on failure; borrowed, so it must outlive this object.
````

Before: `void log(const RingLogSink &ring) { ring_ = &ring; }`

## Line 97

````cpp
/// The inspector trace to keep; each call replaces the one before, so call it whenever the
````

Before: `void inspector(const InspectorSnapshot &snapshot) { evidence_.inspector = inspector_text(snapshot); }`

## Line 98

````cpp
/// inspector changes and the last one is written.
````

Before: `void inspector(const InspectorSnapshot &snapshot) { evidence_.inspector = inspector_text(snapshot); }`

## Line 100

````cpp
/// A further file to write on failure, by name; a later call with the same name replaces it.
````

Before: `void file(std::string name, std::string content);`

## Line 102

````cpp
/// A file on disk to copy in on failure under its own name, such as a run log the test
````

Before: `void copy(std::filesystem::path source);`

## Line 103

````cpp
/// wrote, each byte outside `A-Z a-z 0-9 - _ .` of the name made `_`. A file that is missing
````

Before: `void copy(std::filesystem::path source);`

## Line 104

````cpp
/// then is skipped; one with a reserved name (write_evidence())
````

Before: `void copy(std::filesystem::path source);`

## Line 105

````cpp
/// makes the write fail, reported on std::cerr.
````

Before: `void copy(std::filesystem::path source);`

## Line 108

````cpp
/// Whether this object writes on failure.
````

Before: `bool active() const { return folder_.has_value(); }`

## Line 110

````cpp
/// The folder it writes into, when active.
````

Before: `const std::optional<std::filesystem::path> &folder() const { return folder_; }`

## Line 122

````cpp
/// How many checks of the current doctest case have failed so far, over all its subcases:
````

Before: `int failed_checks_in_current_test();`

## Line 123

````cpp
/// every failed CHECK, REQUIRE and their kin, but no WARN. 0 outside a test case.
````

Before: `int failed_checks_in_current_test();`

## Line 126

````cpp
// namespace kinetra::testing
````
