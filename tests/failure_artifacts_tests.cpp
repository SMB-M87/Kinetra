#include <kinetra/testing/failure_artifacts.h>

#include <doctest/doctest.h>

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

namespace fs = std::filesystem;
using kinetra::testing::FailureArtifacts;
using kinetra::testing::FailureEvidence;

// A fresh, empty folder under the system's temporary folder, removed again at the end.
struct TempFolder {
    fs::path path;
    explicit TempFolder(const std::string &name)
        : path(fs::temp_directory_path() / ("kinetra_failure_artifacts_" + name)) {
        fs::remove_all(path);
        fs::create_directories(path);
    }
    ~TempFolder() {
        std::error_code ignored;
        fs::remove_all(path, ignored);
    }
    TempFolder(const TempFolder &) = delete;
    TempFolder &operator=(const TempFolder &) = delete;
};

std::string read(const fs::path &path) {
    std::ifstream in(path, std::ios::binary);
    REQUIRE(in);
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

kinetra::LogRecord record(std::uint64_t tick, std::string message) {
    return {{tick, 0}, kinetra::LogLevel::warn, "test.evidence", std::move(message), {{"seed", 7}}};
}

kinetra::InspectorSnapshot snapshot(std::string title) {
    return {std::move(title), {{"Motion", {{"speed", "2.5 m/s"}}}, {"", {{"id", "4"}}}}, true};
}

} // namespace

TEST_CASE("a folder name keeps the file's stem and the case, with plain characters only") {
    using kinetra::testing::artifact_folder_name;
    CHECK(artifact_folder_name("tests/log_tests.cpp", "a ring keeps the last records") ==
          "log_tests.a_ring_keeps_the_last_records");
    CHECK(artifact_folder_name("C:\\src\\lab_tests.cpp", "x/y: \"z\"") == "lab_tests.x_y_z_");
    CHECK(artifact_folder_name("", "case") == "case");
    CHECK(artifact_folder_name("", "") == "test");
    CHECK(artifact_folder_name("", "..") == "test");
    CHECK(artifact_folder_name("a.cpp", std::string(500, 'x')).size() == 120);
}

TEST_CASE("an inspector trace is its title, its headings and one line per row") {
    CHECK(kinetra::testing::inspector_text(snapshot("Agent 4")) ==
          "Agent 4 [locked]\n## Motion\nspeed: 2.5 m/s\nid: 4\n");
    CHECK(kinetra::testing::inspector_text({"Empty", {}, std::nullopt}) == "Empty\n");
}

TEST_CASE("the evidence holds the seed, the log as JSON lines, the trace and the further files") {
    TempFolder temp("write");
    FailureEvidence evidence;
    evidence.test = "a case";
    evidence.seed = 18446744073709551615ULL;
    evidence.log = {record(3, "first"), record(4, "second")};
    evidence.log_dropped = 5;
    evidence.inspector = "Agent\n";
    evidence.files = {{"run.jsonl", "{}\n"}};
    const fs::path folder = temp.path / "nested" / "case";
    kinetra::testing::write_evidence(folder, evidence);

    CHECK(read(folder / "seed.txt") == "18446744073709551615\n");
    CHECK(read(folder / "log.jsonl") ==
          kinetra::to_json_line(evidence.log[0]) + "\n" + kinetra::to_json_line(evidence.log[1]) + "\n");
    CHECK(read(folder / "inspector.txt") == "Agent\n");
    CHECK(read(folder / "run.jsonl") == "{}\n");
    CHECK(read(folder / "evidence.json") ==
          "{\"test\":\"a case\",\"seed\":18446744073709551615,\"log_records\":2,\"log_dropped\":5,"
          "\"files\":[\"seed.txt\",\"log.jsonl\",\"inspector.txt\",\"run.jsonl\"]}\n");
}

TEST_CASE("evidence without parts writes only its summary, and a second write replaces the first") {
    TempFolder temp("empty");
    FailureEvidence evidence;
    evidence.seed = 1;
    evidence.files = {{"note.txt", "x"}};
    kinetra::testing::write_evidence(temp.path, evidence);
    evidence.seed.reset();
    evidence.files.clear();
    kinetra::testing::write_evidence(temp.path, evidence);
    CHECK_FALSE(fs::exists(temp.path / "seed.txt"));
    CHECK_FALSE(fs::exists(temp.path / "note.txt"));
    CHECK(read(temp.path / "evidence.json") ==
          "{\"test\":\"\",\"seed\":null,\"log_records\":0,\"log_dropped\":0,\"files\":[]}\n");
}

TEST_CASE(
    "a file name that is not one plain component, or is reserved, is refused before anything is written") {
    TempFolder temp("names");
    for (const std::string name :
         {"", ".", "..", "a/b", "a\\b", "../escape", "evidence.json", "seed.txt", "log.jsonl",
          "inspector.txt", "C:x", "a:b", "a*b", "a?b", "a\"b", "a<b", "a>b", "a|b", "a b"}) {
        FailureEvidence evidence;
        evidence.files = {{"ok.txt", "x"}, {name, "y"}};
        CHECK_THROWS_AS(kinetra::testing::write_evidence(temp.path / "out", evidence), std::invalid_argument);
        CHECK_FALSE(fs::exists(temp.path / "out"));
    }
}

TEST_CASE("a test that passes leaves nothing") {
    TempFolder temp("pass");
    kinetra::RingLogSink ring{4};
    ring.write(record(1, "fine"));
    {
        FailureArtifacts evidence(temp.path, "case");
        evidence.seed(3);
        evidence.log(ring);
        CHECK(evidence.active());
    }
    CHECK_FALSE(fs::exists(temp.path / "case"));
}

TEST_CASE("an exception leaving the scope writes the ring as it is then, the last trace and the copies") {
    TempFolder temp("throw");
    const fs::path run_log = temp.path / "demo-7-120000.jsonl";
    std::ofstream(run_log, std::ios::binary) << "{\"tick\":1}\n";
    kinetra::RingLogSink ring{2};
    try {
        FailureArtifacts evidence(temp.path, "case");
        evidence.seed(7);
        evidence.log(ring);
        evidence.inspector(snapshot("first"));
        evidence.inspector(snapshot("last"));
        evidence.file("note.txt", "old");
        evidence.file("note.txt", "new");
        evidence.copy(run_log);
        evidence.copy(temp.path / "missing.jsonl");
        ring.write(record(1, "dropped"));
        ring.write(record(2, "kept"));
        ring.write(record(3, "kept too"));
        throw std::runtime_error("the run went wrong");
    } catch (const std::runtime_error &) {
    }
    const fs::path folder = temp.path / "case";
    CHECK(read(folder / "seed.txt") == "7\n");
    CHECK(read(folder / "log.jsonl") == kinetra::to_json_line(record(2, "kept")) + "\n" +
                                            kinetra::to_json_line(record(3, "kept too")) + "\n");
    CHECK(read(folder / "inspector.txt").rfind("last [locked]\n", 0) == 0);
    CHECK(read(folder / "note.txt") == "new");
    CHECK(read(folder / "demo-7-120000.jsonl") == "{\"tick\":1}\n");
    CHECK_FALSE(fs::exists(folder / "missing.jsonl"));
    CHECK(read(folder / "evidence.json").find("\"log_records\":2,\"log_dropped\":1") != std::string::npos);
}

// The case must fail to show that a failed check is seen: expected_failures(1) passes it with
// exactly that failure, so any check after the scope that fails turns it red.
TEST_CASE("a failed check is counted once and makes the evidence be written" *
          doctest::expected_failures(1)) {
    TempFolder temp("check");
    CHECK(kinetra::testing::failed_checks_in_current_test() == 0);
    {
        FailureArtifacts evidence(temp.path, "case");
        evidence.seed(11);
        CHECK_MESSAGE(false, "failed on purpose, to see the evidence written");
    }
    CHECK(kinetra::testing::failed_checks_in_current_test() == 1);
    WARN(false);
    CHECK(kinetra::testing::failed_checks_in_current_test() == 1);
    CHECK(read(temp.path / "case" / "seed.txt") == "11\n");
}

TEST_CASE("the default object follows KINETRA_ARTIFACTS and the current case") {
    const auto root = kinetra::testing::artifacts_root();
    const FailureArtifacts evidence;
    CHECK(evidence.active() == root.has_value());
    if (root) {
        CHECK(
            *evidence.folder() ==
            *root /
                "failure_artifacts_tests.the_default_object_follows_KINETRA_ARTIFACTS_and_the_current_case");
    }
}

// Cases from the tester session (SMB-M87/Kinetra#455). A case that must fail to show that a
// failure is seen uses expected_failures(1) rather than should_fail: with exactly one failed
// check it passes, so every check after the deliberate one still counts.

namespace {

// Sets an environment variable for the length of a scope and puts the old value back after it.
class ScopedVariable {
  public:
    ScopedVariable(const char *name, const char *value) : name_(name) {
        if (const char *old = std::getenv(name))
            old_ = std::string(old);
        set(value);
    }
    ~ScopedVariable() { set(old_ ? old_->c_str() : nullptr); }
    ScopedVariable(const ScopedVariable &) = delete;
    ScopedVariable &operator=(const ScopedVariable &) = delete;

  private:
    void set(const char *value) const {
#ifdef _WIN32
        _putenv_s(name_, value == nullptr ? "" : value);
#else
        if (value == nullptr)
            unsetenv(name_);
        else
            setenv(name_, value, 1);
#endif
    }
    const char *name_;
    std::optional<std::string> old_;
};

// Creates and destroys a FailureArtifacts while another exception unwinds the stack.
struct WritesWhileUnwinding {
    fs::path root;
    ~WritesWhileUnwinding() {
        FailureArtifacts evidence(root, "unwinding");
        evidence.seed(1);
    }
};

} // namespace

TEST_CASE("a failed check writes the ring, seed and last trace as they are at the end of the scope" *
          doctest::expected_failures(1)) {
    TempFolder temp("tester_check");
    kinetra::RingLogSink ring{3};
    {
        FailureArtifacts evidence(temp.path, "case");
        evidence.seed(42);
        evidence.log(ring);
        evidence.inspector(snapshot("before"));
        CHECK_MESSAGE(false, "fails on purpose: the one expected failure");
        evidence.inspector(snapshot("after"));
        ring.write(record(9, "after the failure"));
    }
    const fs::path folder = temp.path / "case";
    CHECK(read(folder / "seed.txt") == "42\n");
    CHECK(read(folder / "log.jsonl") == kinetra::to_json_line(record(9, "after the failure")) + "\n");
    CHECK(read(folder / "inspector.txt") == "after [locked]\n## Motion\nspeed: 2.5 m/s\nid: 4\n");
    CHECK(read(folder / "evidence.json") ==
          "{\"test\":\"case\",\"seed\":42,\"log_records\":1,\"log_dropped\":0,"
          "\"files\":[\"seed.txt\",\"log.jsonl\",\"inspector.txt\"]}\n");
}

// Changed after the review of #455: a later subcase that passes must not overwrite the
// evidence of the one that failed, so an object writes only for failures while it lived.
TEST_CASE("a subcase that passes after one that failed keeps the failed one's evidence" *
          doctest::expected_failures(1)) {
    // Not a TempFolder: doctest runs the case once per subcase, and the folder must outlive
    // the first run.
    const fs::path root = fs::temp_directory_path() / "kinetra_failure_artifacts_tester_subcase";
    SUBCASE("the first subcase fails") {
        fs::remove_all(root);
        FailureArtifacts evidence(root, "case");
        evidence.seed(1);
        CHECK_MESSAGE(false, "fails on purpose: the one expected failure");
    }
    SUBCASE("a later subcase passes") {
        {
            FailureArtifacts evidence(root, "case");
            evidence.seed(2);
        }
        CHECK(kinetra::testing::failed_checks_in_current_test() == 1);
        CHECK(read(root / "case" / "seed.txt") == "1\n");
        fs::remove_all(root);
    }
}

TEST_CASE("a FAIL_CHECK counts as a failed check and makes evidence be written" *
          doctest::expected_failures(1)) {
    TempFolder temp("tester_fail_check");
    {
        FailureArtifacts evidence(temp.path, "case");
        evidence.seed(5);
        FAIL_CHECK("fails on purpose: the one expected failure");
    }
    CHECK(kinetra::testing::failed_checks_in_current_test() == 1);
    CHECK(fs::exists(temp.path / "case" / "seed.txt"));
}

TEST_CASE("a failed WARN and a caught exception leave nothing") {
    TempFolder temp("tester_warn");
    {
        FailureArtifacts evidence(temp.path, "case");
        evidence.seed(6);
        WARN(false);
        try {
            throw std::runtime_error("caught inside the scope");
        } catch (const std::runtime_error &) {
        }
    }
    CHECK(kinetra::testing::failed_checks_in_current_test() == 0);
    CHECK_FALSE(fs::exists(temp.path / "case"));
}

TEST_CASE("an object made while another exception unwinds writes nothing when its own scope ends well") {
    TempFolder temp("tester_unwinding");
    try {
        WritesWhileUnwinding guard{temp.path};
        throw std::runtime_error("unwinds through the guard");
    } catch (const std::runtime_error &) {
    }
    CHECK_FALSE(fs::exists(temp.path / "unwinding"));
}

TEST_CASE("a write that fails is reported on std::cerr and does not throw" * doctest::expected_failures(1)) {
    TempFolder temp("tester_cannot_write");
    const fs::path blocker = temp.path / "a_file";
    std::ofstream(blocker) << "not a folder";
    std::ostringstream captured;
    std::streambuf *const old = std::cerr.rdbuf(captured.rdbuf());
    {
        FailureArtifacts evidence(blocker, "case");
        evidence.seed(8);
        CHECK_MESSAGE(false, "fails on purpose: the one expected failure");
    }
    std::cerr.rdbuf(old);
    CHECK(captured.str().find((blocker / "case").string()) != std::string::npos);
    CHECK_FALSE(fs::exists(blocker / "case"));
}

TEST_CASE("the summary escapes a test name with quotes, a backslash and a line break") {
    TempFolder temp("tester_escape");
    FailureEvidence evidence;
    evidence.test = "say \"hi\" \\ then\nstop";
    kinetra::testing::write_evidence(temp.path, evidence);
    CHECK(read(temp.path / "evidence.json") ==
          "{\"test\":\"say \\\"hi\\\" \\\\ then\\nstop\",\"seed\":null,\"log_records\":0,\"log_dropped\":0,"
          "\"files\":[]}\n");
}

TEST_CASE("KINETRA_ARTIFACTS unset or empty gives no root, and set gives its folder") {
    {
        const ScopedVariable unset("KINETRA_ARTIFACTS", nullptr);
        CHECK_FALSE(kinetra::testing::artifacts_root().has_value());
        CHECK_FALSE(FailureArtifacts().active());
    }
    {
        const ScopedVariable empty("KINETRA_ARTIFACTS", "");
        CHECK_FALSE(kinetra::testing::artifacts_root().has_value());
    }
    const ScopedVariable set("KINETRA_ARTIFACTS", "some/where");
    REQUIRE(kinetra::testing::artifacts_root().has_value());
    CHECK(*kinetra::testing::artifacts_root() == fs::path("some/where"));
}

TEST_CASE("the default object writes into the variable's folder under the file's stem and the case" *
          doctest::expected_failures(1)) {
    TempFolder temp("tester_default");
    const ScopedVariable set("KINETRA_ARTIFACTS", temp.path.string().c_str());
    {
        FailureArtifacts evidence;
        evidence.seed(9);
        CHECK_MESSAGE(false, "fails on purpose: the one expected failure");
    }
    const fs::path folder =
        temp.path /
        "failure_artifacts_tests.the_default_object_writes_into_the_variable_s_folder_under_the_file_s_"
        "stem_and_the_case";
    CHECK(read(folder / "seed.txt") == "9\n");
    CHECK(
        read(folder / "evidence.json")
            .rfind(
                "{\"test\":\"the default object writes into the variable's folder under the file's stem and "
                "the case\",",
                0) == 0);
}

TEST_CASE(
    "a folder name makes one underscore of each run of other bytes, and one over 120 bytes ends in a hash") {
    using kinetra::testing::artifact_folder_name;
    CHECK(artifact_folder_name("dir/sub/my_tests.cpp", "a__b") == "my_tests.a_b");
    CHECK(artifact_folder_name("x.cpp", "a - b.c") == "x.a_-_b.c");
    CHECK(artifact_folder_name("x.cpp", "\xC3\xA9 \xC3\xBC!") == "x._");
    const std::string exactly(118, 'y');
    CHECK(artifact_folder_name("s.cpp", exactly) == "s." + exactly);
    // Longer than 120 bytes: the first 111 and a hash of the whole name, so that two names
    // which share their first 120 bytes get different folders (review of #455).
    const std::string longer = artifact_folder_name("s.cpp", exactly + "z");
    CHECK(longer.size() == 120);
    CHECK(longer.substr(0, 112) == ("s." + exactly).substr(0, 111) + "-");
    CHECK(longer.find_first_not_of("0123456789abcdef", 112) == std::string::npos);
    CHECK(artifact_folder_name("s.cpp", exactly + "w") != longer);
    CHECK(artifact_folder_name("s.cpp", exactly + "z") == longer);
}

// From the review of #455: a folder name that is not one plain component would make a failing
// test clear the evidence root or its parent.
TEST_CASE("a folder that is not one plain component leaves the object inactive and the root untouched" *
          doctest::expected_failures(1)) {
    TempFolder temp("bad_folder");
    const fs::path root = temp.path / "root";
    fs::create_directories(root / "other_test");
    std::ofstream(root / "sibling.txt", std::ios::binary) << "keep";
    std::ofstream(root / "other_test" / "seed.txt", std::ios::binary) << "9\n";
    {
        const FailureArtifacts empty(root, "");
        const FailureArtifacts up(root, "..");
        const FailureArtifacts dot(root, ".");
        const FailureArtifacts nested(root, "a/b");
        CHECK_FALSE(empty.active());
        CHECK_FALSE(up.active());
        CHECK_FALSE(dot.active());
        CHECK_FALSE(nested.active());
        CHECK_MESSAGE(false, "fails on purpose: the one expected failure");
    }
    CHECK(read(root / "sibling.txt") == "keep");
    CHECK(read(root / "other_test" / "seed.txt") == "9\n");
    CHECK(read(temp.path / "root" / "sibling.txt") == "keep");
}

TEST_CASE("a write into a folder that holds folders removes only its files") {
    TempFolder temp("only_files");
    fs::create_directories(temp.path / "below");
    std::ofstream(temp.path / "below" / "kept.txt", std::ios::binary) << "x";
    std::ofstream(temp.path / "stale.txt", std::ios::binary) << "y";
    kinetra::testing::write_evidence(temp.path, FailureEvidence{});
    CHECK_FALSE(fs::exists(temp.path / "stale.txt"));
    CHECK(read(temp.path / "below" / "kept.txt") == "x");
    CHECK(fs::exists(temp.path / "evidence.json"));
}
