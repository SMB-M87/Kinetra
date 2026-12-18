#include <kinetra/testing/failure_artifacts.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>
#include <mutex>
#include <stdexcept>

namespace kinetra::testing {
namespace {

// What the listener knows of the case that runs now. Checks may fail on other threads, so the
// count is atomic and the names sit behind a mutex.
struct CurrentCase {
    std::atomic<int> failed_checks{0};
    std::mutex mutex;
    std::string file, name;
    bool running = false;
};

CurrentCase &current_case() {
    static CurrentCase state;
    return state;
}

// A doctest listener: it reports nothing and only follows the current case and its failures.
struct FailureListener : doctest::IReporter {
    explicit FailureListener(const doctest::ContextOptions &) {}

    void report_query(const doctest::QueryData &) override {}
    void test_run_start() override {}
    void test_run_end(const doctest::TestRunStats &) override {}
    void test_case_start(const doctest::TestCaseData &data) override {
        CurrentCase &state = current_case();
        state.failed_checks = 0;
        const std::scoped_lock lock(state.mutex);
        state.file = data.m_file.c_str();
        state.name = data.m_name;
        state.running = true;
    }
    void test_case_reenter(const doctest::TestCaseData &) override {}
    void test_case_end(const doctest::CurrentTestCaseStats &) override {
        CurrentCase &state = current_case();
        const std::scoped_lock lock(state.mutex);
        state.running = false;
    }
    void test_case_exception(const doctest::TestCaseException &) override {}
    void subcase_start(const doctest::SubcaseSignature &) override {}
    void subcase_end() override {}
    void log_assert(const doctest::AssertData &data) override {
        if (data.m_failed && (data.m_at & doctest::assertType::is_warn) == 0)
            ++current_case().failed_checks;
    }
    // FAIL_CHECK and ADD_FAIL_CHECK arrive here, not in log_assert; MESSAGE and WARN carry is_warn.
    void log_message(const doctest::MessageData &data) override {
        if ((data.m_severity & doctest::assertType::is_warn) == 0)
            ++current_case().failed_checks;
    }
    void test_case_skipped(const doctest::TestCaseData &) override {}
};

// The listener registers itself when this file is linked, which FailureArtifacts makes sure of.
REGISTER_LISTENER("kinetra_failure_artifacts", 1, FailureListener);

void write_file(const std::filesystem::path &path, std::string_view content) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out.exceptions(std::ios::failbit | std::ios::badbit);
    out.write(content.data(), static_cast<std::streamsize>(content.size()));
    out.close();
}

bool plain(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' ||
           c == '_' || c == '.';
}

// Only the bytes of a folder name: actions/upload-artifact refuses `: * ? " < > |` and fails the
// whole upload, and on Windows `C:x` would leave the folder.
void check_file_name(const std::string &name) {
    if (name.empty() || name == "." || name == ".." || !std::all_of(name.begin(), name.end(), plain))
        throw std::invalid_argument(
            "failure evidence file name must be letters, digits, '-', '_' and '.': \"" + name + "\"");
    for (const char *reserved : {"evidence.json", "seed.txt", "log.jsonl", "inspector.txt"}) {
        if (name == reserved)
            throw std::invalid_argument("failure evidence file name is reserved: \"" + name + "\"");
    }
}

} // namespace

std::optional<std::filesystem::path> artifacts_root() {
    const char *value = std::getenv(std::string(artifacts_variable).c_str());
    if (value == nullptr || *value == '\0')
        return std::nullopt;
    return std::filesystem::path(value);
}

std::string artifact_folder_name(std::string_view source, std::string_view test) {
    // By hand rather than through std::filesystem, so that a Windows path reads the same on
    // every platform.
    const std::size_t slash = source.find_last_of("/\\");
    std::string_view name = slash == std::string_view::npos ? source : source.substr(slash + 1);
    const std::size_t dot = name.find_last_of('.');
    if (dot != std::string_view::npos && dot > 0)
        name = name.substr(0, dot);
    const std::string stem(name);
    std::string raw = stem.empty() ? std::string(test) : stem + "." + std::string(test);
    std::string out;
    out.reserve(raw.size());
    for (const char c : raw) {
        const char kept = plain(c) ? c : '_';
        if (kept == '_' && !out.empty() && out.back() == '_')
            continue;
        out += kept;
    }
    constexpr std::size_t limit = 120;
    if (out.size() > limit) {
        // Names that share their first bytes stay apart: the cut name ends in a hash (64-bit
        // FNV-1a) of the whole name.
        std::uint64_t hash = 14695981039346656037ULL;
        for (const char c : raw) {
            hash ^= static_cast<unsigned char>(c);
            hash *= 1099511628211ULL;
        }
        constexpr char digits[] = "0123456789abcdef";
        std::string suffix = "-";
        for (int shift = 60; shift >= 32; shift -= 4)
            suffix += digits[(hash >> shift) & 0xF];
        out.resize(limit - suffix.size());
        out += suffix;
    }
    if (out.empty() || out == "." || out == "..")
        out = "test";
    return out;
}

std::string inspector_text(const InspectorSnapshot &snapshot) {
    std::string out = snapshot.title;
    if (snapshot.lock)
        out += *snapshot.lock ? " [locked]" : " [unlocked]";
    out += '\n';
    for (const InspectorGroup &group : snapshot.groups) {
        if (!group.heading.empty())
            out += "## " + group.heading + '\n';
        for (const InspectorRow &row : group.rows)
            out += row.label + ": " + row.value + '\n';
    }
    return out;
}

void write_evidence(const std::filesystem::path &folder, const FailureEvidence &evidence) {
    for (const auto &[name, content] : evidence.files)
        check_file_name(name);
    std::filesystem::create_directories(folder);
    // Files left by an earlier write would sit beside an evidence.json that does not list them.
    // Only files directly in the folder go, never a folder below it: a folder given by mistake,
    // such as the evidence root, loses no other test's evidence.
    std::vector<std::filesystem::path> stale;
    for (const std::filesystem::directory_entry &entry : std::filesystem::directory_iterator(folder)) {
        if (entry.is_regular_file())
            stale.push_back(entry.path());
    }
    for (const std::filesystem::path &path : stale)
        std::filesystem::remove(path);

    std::vector<std::string> written;
    if (evidence.seed) {
        write_file(folder / "seed.txt", std::to_string(*evidence.seed) + '\n');
        written.emplace_back("seed.txt");
    }
    if (!evidence.log.empty() || evidence.log_dropped > 0) {
        std::string lines;
        for (const LogRecord &record : evidence.log)
            lines += to_json_line(record) + '\n';
        write_file(folder / "log.jsonl", lines);
        written.emplace_back("log.jsonl");
    }
    if (evidence.inspector) {
        write_file(folder / "inspector.txt", *evidence.inspector);
        written.emplace_back("inspector.txt");
    }
    for (const auto &[name, content] : evidence.files) {
        write_file(folder / name, content);
        written.push_back(name);
    }

    std::string json = "{\"test\":";
    detail::append_json_string(json, evidence.test);
    json += ",\"seed\":";
    if (evidence.seed)
        detail::append_json_value(json, *evidence.seed);
    else
        json += "null";
    json += ",\"log_records\":";
    detail::append_json_value(json, static_cast<std::uint64_t>(evidence.log.size()));
    json += ",\"log_dropped\":";
    detail::append_json_value(json, evidence.log_dropped);
    json += ",\"files\":[";
    for (std::size_t i = 0; i < written.size(); ++i) {
        if (i > 0)
            json += ',';
        detail::append_json_string(json, written[i]);
    }
    json += "]}\n";
    write_file(folder / "evidence.json", json);
}

int failed_checks_in_current_test() {
    CurrentCase &state = current_case();
    {
        const std::scoped_lock lock(state.mutex);
        if (!state.running)
            return 0;
    }
    return state.failed_checks.load();
}

FailureArtifacts::FailureArtifacts()
    : exceptions_at_start_(std::uncaught_exceptions()),
      failed_checks_at_start_(failed_checks_in_current_test()) {
    const std::optional<std::filesystem::path> root = artifacts_root();
    CurrentCase &state = current_case();
    const std::scoped_lock lock(state.mutex);
    if (!root || !state.running)
        return;
    evidence_.test = state.name;
    folder_ = *root / artifact_folder_name(state.file, state.name);
}

FailureArtifacts::FailureArtifacts(std::filesystem::path root, std::string folder)
    : exceptions_at_start_(std::uncaught_exceptions()),
      failed_checks_at_start_(failed_checks_in_current_test()) {
    if (folder.empty() || folder == "." || folder == ".." ||
        !std::all_of(folder.begin(), folder.end(), plain)) {
        std::cerr << "kinetra: failure evidence folder must be letters, digits, '-', '_' and '.': \""
                  << folder << "\"; nothing will be written\n";
        return;
    }
    folder_ = std::move(root) / folder;
    evidence_.test = std::move(folder);
}

void FailureArtifacts::file(std::string name, std::string content) {
    for (auto &[existing, text] : evidence_.files) {
        if (existing == name) {
            text = std::move(content);
            return;
        }
    }
    evidence_.files.emplace_back(std::move(name), std::move(content));
}

void FailureArtifacts::copy(std::filesystem::path source) {
    copies_.push_back(std::move(source));
}

FailureArtifacts::~FailureArtifacts() {
    if (!folder_)
        return;
    const bool failed = failed_checks_in_current_test() > failed_checks_at_start_ ||
                        std::uncaught_exceptions() > exceptions_at_start_;
    if (!failed)
        return;
    try {
        if (ring_ != nullptr) {
            evidence_.log.assign(ring_->records().begin(), ring_->records().end());
            evidence_.log_dropped = ring_->dropped();
        }
        for (const std::filesystem::path &source : copies_) {
            std::ifstream in(source, std::ios::binary);
            if (!in)
                continue;
            std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
            std::string name = source.filename().string();
            std::replace_if(name.begin(), name.end(), [](char c) { return !plain(c); }, '_');
            file(std::move(name), std::move(content));
        }
        write_evidence(*folder_, evidence_);
        std::cerr << "kinetra: failure evidence written to " << folder_->string() << '\n';
    } catch (const std::exception &error) {
        std::cerr << "kinetra: could not write failure evidence to " << folder_->string() << ": "
                  << error.what() << '\n';
    } catch (...) {
        std::cerr << "kinetra: could not write failure evidence to " << folder_->string() << '\n';
    }
}

} // namespace kinetra::testing
