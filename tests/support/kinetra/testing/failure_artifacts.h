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

namespace kinetra::testing {

inline constexpr std::string_view artifacts_variable = "KINETRA_ARTIFACTS";

std::optional<std::filesystem::path> artifacts_root();

std::string artifact_folder_name(std::string_view source, std::string_view test);

std::string inspector_text(const InspectorSnapshot &snapshot);

struct FailureEvidence {
    std::string test{};
    std::optional<std::uint64_t> seed{};
    std::vector<LogRecord> log{};
    std::uint64_t log_dropped = 0;
    std::optional<std::string> inspector{};
    std::vector<std::pair<std::string, std::string>> files{};
};

void write_evidence(const std::filesystem::path &folder, const FailureEvidence &evidence);

class FailureArtifacts {
  public:
    FailureArtifacts();
    FailureArtifacts(std::filesystem::path root, std::string folder);
    ~FailureArtifacts();
    FailureArtifacts(const FailureArtifacts &) = delete;
    FailureArtifacts &operator=(const FailureArtifacts &) = delete;

    void seed(std::uint64_t value) { evidence_.seed = value; }
    void log(const RingLogSink &ring) { ring_ = &ring; }
    void inspector(const InspectorSnapshot &snapshot) { evidence_.inspector = inspector_text(snapshot); }
    void file(std::string name, std::string content);
    void copy(std::filesystem::path source);

    bool active() const { return folder_.has_value(); }
    const std::optional<std::filesystem::path> &folder() const { return folder_; }

  private:
    std::optional<std::filesystem::path> folder_;
    FailureEvidence evidence_;
    const RingLogSink *ring_ = nullptr;
    std::vector<std::filesystem::path> copies_;
    int exceptions_at_start_;
    int failed_checks_at_start_;
};

int failed_checks_in_current_test();

}
