#include <kinetra/testing/failure_artifacts.h>

#include <doctest/doctest.h>

#include <filesystem>
#include <fstream>
#include <iterator>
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
    kinetra::testing::write_evidence(temp.path, evidence);
    evidence.seed.reset();
    kinetra::testing::write_evidence(temp.path, evidence);
    CHECK(read(temp.path / "evidence.json") ==
          "{\"test\":\"\",\"seed\":null,\"log_records\":0,\"log_dropped\":0,\"files\":[]}\n");
}

TEST_CASE("a file name that is not one plain component is refused before anything is written") {
    TempFolder temp("names");
    for (const std::string name : {"", ".", "..", "a/b", "a\\b", "../escape"}) {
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
    std::ofstream(run_log) << "{\"tick\":1}\n";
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

// The case must fail to show that a failed check is seen: should_fail turns its failure into a
// pass, and its own checks run after the scope, where they can only fail it further.
TEST_CASE("a failed check makes the evidence be written" * doctest::should_fail()) {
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

// THROWAWAY (SMB-M87/Kinetra#423): fails on purpose to prove the artifact in CI. Never merged.
TEST_CASE("throwaway: a run that fails leaves its evidence") {
    kinetra::Log log;
    const auto &ring = log.add_sink<kinetra::RingLogSink>(std::size_t{8});
    FailureArtifacts evidence;
    evidence.seed(424242);
    evidence.log(ring);
    log.set_time({17, 0});
    log.write(kinetra::LogLevel::warn, "test.throwaway", "speed above the limit", {{"speed", 3.5}});
    evidence.inspector(snapshot("Agent 4"));
    CHECK_MESSAGE(false, "failed on purpose");
}
