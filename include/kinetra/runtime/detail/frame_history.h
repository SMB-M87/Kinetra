#pragma once

#include <kinetra/runtime/detail/frame_ring.h>
#include <kinetra/runtime/frame_history.h>

#include <array>
#include <deque>
#include <optional>
#include <string>

namespace kinetra {
class Log;
}

namespace kinetra::detail {
class FrameHistory {
  public:
    explicit FrameHistory(Log &log) : log_(log) {}
    ~FrameHistory();
    FrameHistory(const FrameHistory &) = delete;
    FrameHistory &operator=(const FrameHistory &) = delete;

    void keep(const std::optional<FrameHistorySettings> &settings);
    bool keeping() const { return ring_.has_value(); }
    void drawn(int frame_width, int frame_height);
    void presented(double seconds);
    KeptFrames frames() const { return ring_ ? ring_->frames() : KeptFrames{}; }

  private:
    struct Reading {
        unsigned int buffer{};
        void *fence{};
        FrameRing::Slot slot{};
    };
    static constexpr std::size_t most_readings = 3;

    bool ready(int frame_width, int frame_height);
    std::string make_buffers();
    void free_buffers();
    void copy();
    void shrink();
    void start_reading(FrameRing::Slot slot);
    void collect();

    Log &log_;
    std::optional<FrameRing> ring_;
    int frame_width_{}, frame_height_{};
    bool fresh_{};
    Shrink shrink_;
    unsigned int program_{}, vao_{};
    int rows_{}, block_{};
    unsigned int copy_{}, copied_{}, small_{}, shrunk_{};
    std::array<unsigned int, most_readings> buffers_{};
    std::deque<unsigned int> free_;
    std::deque<Reading> readings_;
    std::vector<std::uint8_t> pixels_;
    bool refused_{};
};
}
