#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <vector>

namespace kinetra {
namespace detail {
class FrameHistory;
}

struct FrameHistorySettings {
    double seconds{10};
    double frames_per_second{12.5};
    int longest_side{640};
    std::size_t bytes{std::size_t{100} << 20U};
    friend bool operator==(const FrameHistorySettings &, const FrameHistorySettings &) = default;
};

class KeptFrame {
  public:
    static constexpr std::size_t bytes_per_pixel = 3;

    KeptFrame(int width, int height, std::span<const std::uint8_t> rgba);
    int width() const { return width_; }
    int height() const { return height_; }
    std::size_t bytes() const { return rgb_.size(); }
    std::vector<std::uint8_t> rgba() const;

  private:
    int width_, height_;
    std::vector<std::uint8_t> rgb_;
};

using KeptFrames = std::vector<std::shared_ptr<const KeptFrame>>;

class FrameHistory {
  public:
    FrameHistory(const FrameHistory &) = delete;
    FrameHistory &operator=(const FrameHistory &) = delete;

    void keep(const std::optional<FrameHistorySettings> &settings);
    bool keeping() const;
    KeptFrames frames() const;

  private:
    friend class Runtime;
    explicit FrameHistory(detail::FrameHistory &history) : history_(history) {}

    detail::FrameHistory &history_;
};
}
