#pragma once

#include <kinetra/simulation/log.h>
#include <kinetra/view/inspector.h>

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

/// The evidence a failed test leaves behind: its log ring, seed and last inspector trace,
/// written into `$KINETRA_ARTIFACTS/<test>/` so that a red CI run can be read without running
/// it again. Linked as `Kinetra::TestArtifacts` by any doctest executable of Kinetra or
/// Kinetra-Lab; https://github.com/SMB-M87/Kinetra/wiki/Work-workbench says where CI keeps the folder.
namespace kinetra::testing {

/// The environment variable that names the folder the evidence goes into. When it is unset
/// or empty, nothing is written, so a local run leaves no files.
inline constexpr std::string_view artifacts_variable = "KINETRA_ARTIFACTS";

/// The folder `artifacts_variable` names, or std::nullopt when it is unset or empty.
std::optional<std::filesystem::path> artifacts_root();

/// A folder name for a test: `source` (the test's file, of which only the stem is kept) and
/// `test` (the case name) joined by a dot, every byte outside `A-Z a-z 0-9 - _ .` made `_`, runs
/// of `_` made one. A name longer than 120 bytes keeps its first 111 and ends in `-` and 8 hex
/// digits of a hash of the whole name, so the path stays short on Windows and names that share
/// their start stay apart.
/// `("tests/log_tests.cpp", "a ring keeps the last records")` gives
/// `log_tests.a_ring_keeps_the_last_records`.
std::string artifact_folder_name(std::string_view source, std::string_view test);

/// `snapshot` as plain text, one line per row: the title (with `[locked]` or `[unlocked]`
/// when it offers a lock), then per group `## <heading>` when it has one and `<label>: <value>`
/// per row.
std::string inspector_text(const InspectorSnapshot &snapshot);

/// What a failed test leaves. Each part is optional; a part left empty writes no file.
struct FailureEvidence {
    /// The test's case name, or the folder name given to FailureArtifacts' second constructor.
    std::string test{};
    /// The seed the test ran with: `seed.txt`.
    std::optional<std::uint64_t> seed{};
    /// The log ring's records, oldest first, one to_json_line() each: `log.jsonl`.
    std::vector<LogRecord> log{};
    /// How many records the ring dropped before those.
    std::uint64_t log_dropped = 0;
    /// The last inspector trace, as inspector_text() writes it: `inspector.txt`.
    std::optional<std::string> inspector{};
    /// Further files by name, such as a run log of Lab's `RunLog`: written as given.
    std::vector<std::pair<std::string, std::string>> files{};
};

/// Writes `evidence` into `folder`, created when missing; the files directly in it are removed
/// first (not the folders below it, which are left as they are):
/// `evidence.json` (test, seed or null, records kept and dropped, the files written) and each
/// part's file. Throws std::filesystem::filesystem_error or std::ios_base::failure when a file
/// cannot be written, and std::invalid_argument, before anything is changed, for a file name
/// that is empty, `.` or `..`, holds a byte other than `A-Z a-z 0-9 - _ .`, or is the name of a
/// part's own file (`evidence.json`, `seed.txt`, `log.jsonl`, `inspector.txt`).
void write_evidence(const std::filesystem::path &folder, const FailureEvidence &evidence);

/// Collects a test's evidence while it runs and writes it when the test fails. Declare it
/// after the log (or ring) it reads, at the top of a TEST_CASE: it is destroyed first, at the end
/// of the case, and writes then when a check of the case failed while it lived or an exception
/// is leaving the case. A subcase that passes in a later run of the case therefore leaves the
/// evidence of one that failed before it. It never throws; a write that fails is
/// reported on std::cerr.
///
/// ```cpp
/// kinetra::Log log;
/// const auto &ring = log.add_sink<kinetra::RingLogSink>(std::size_t{256});
/// kinetra::testing::FailureArtifacts evidence;
/// evidence.seed(seed);
/// evidence.log(ring);
/// ```
class FailureArtifacts {
  public:
    /// Writes into `$KINETRA_ARTIFACTS/<artifact_folder_name(file, case)>`, the current doctest
    /// case; inactive when the variable is unset or empty, or outside a test case.
    FailureArtifacts();
    /// Writes into `root / folder` on failure, whatever the environment says. A `folder` that is
    /// empty, `.` or `..`, or holds a byte other than `A-Z a-z 0-9 - _ .`, leaves the object
    /// inactive, reported on std::cerr.
    FailureArtifacts(std::filesystem::path root, std::string folder);
    ~FailureArtifacts();
    FailureArtifacts(const FailureArtifacts &) = delete;
    FailureArtifacts &operator=(const FailureArtifacts &) = delete;

    /// The seed the test runs with.
    void seed(std::uint64_t value) { evidence_.seed = value; }
    /// The ring to copy on failure; borrowed, so it must outlive this object.
    void log(const RingLogSink &ring) { ring_ = &ring; }
    /// The inspector trace to keep; each call replaces the one before, so call it whenever the
    /// inspector changes and the last one is written.
    void inspector(const InspectorSnapshot &snapshot) { evidence_.inspector = inspector_text(snapshot); }
    /// A further file to write on failure, by name; a later call with the same name replaces it.
    void file(std::string name, std::string content);
    /// A file on disk to copy in on failure under its own name, such as a run log the test
    /// wrote, each byte outside `A-Z a-z 0-9 - _ .` of the name made `_`. A file that is missing
    /// then is skipped; one with a reserved name (write_evidence())
    /// makes the write fail, reported on std::cerr.
    void copy(std::filesystem::path source);

    /// Whether this object writes on failure.
    bool active() const { return folder_.has_value(); }
    /// The folder it writes into, when active.
    const std::optional<std::filesystem::path> &folder() const { return folder_; }

  private:
    std::optional<std::filesystem::path> folder_;
    FailureEvidence evidence_;
    const RingLogSink *ring_ = nullptr;
    std::vector<std::filesystem::path> copies_;
    int exceptions_at_start_;
    int failed_checks_at_start_;
};

/// How many checks of the current doctest case have failed so far, over all its subcases:
/// every failed CHECK, REQUIRE and their kin, but no WARN. 0 outside a test case.
int failed_checks_in_current_test();

} // namespace kinetra::testing
