#include <kinetra/runtime/detail/frame_ring.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace kinetra {
KeptFrame::KeptFrame(int width, int height, std::span<const std::uint8_t> rgba)
    : width_(width), height_(height) {
    if (width < 1 || height < 1)
        throw std::invalid_argument("A kept frame needs a size");
    const auto pixels = static_cast<std::size_t>(width) * static_cast<std::size_t>(height);
    if (rgba.size() != pixels * 4)
        throw std::invalid_argument("A kept frame needs four bytes per pixel");
    rgb_.resize(pixels * bytes_per_pixel);
    for (std::size_t pixel = 0; pixel < pixels; ++pixel)
        std::copy_n(rgba.data() + pixel * 4, bytes_per_pixel, rgb_.data() + pixel * bytes_per_pixel);
}

std::vector<std::uint8_t> KeptFrame::rgba() const {
    const std::size_t pixels = rgb_.size() / bytes_per_pixel;
    std::vector<std::uint8_t> result(pixels * 4, 255);
    for (std::size_t pixel = 0; pixel < pixels; ++pixel)
        std::copy_n(rgb_.data() + pixel * bytes_per_pixel, bytes_per_pixel, result.data() + pixel * 4);
    return result;
}
}

namespace kinetra::detail {
namespace {
constexpr double most_seconds = 600, most_frames_per_second = 100;
constexpr double slot_rounding = 1e-6;

FrameHistorySettings checked(const FrameHistorySettings &settings) {
    const auto within = [](double value, double most) { return value > 0 && value <= most; };
    if (!within(settings.seconds, most_seconds) ||
        !within(settings.frames_per_second, most_frames_per_second) || settings.longest_side < 1)
        throw std::invalid_argument("A frame history needs a length, a rate and a size");
    if (settings.bytes / KeptFrame::bytes_per_pixel < kept_frame_count(settings))
        throw std::invalid_argument("A frame history needs bytes for one pixel of every frame");
    return settings;
}
}

std::size_t kept_frame_count(const FrameHistorySettings &settings) {
    return static_cast<std::size_t>(
        std::max(1LL, std::llround(settings.seconds * settings.frames_per_second)));
}

Shrink shrink_for(const FrameHistorySettings &settings, int width, int height) {
    if (width < 1 || height < 1)
        throw std::invalid_argument("A frame needs a size");
    const std::size_t pixels = settings.bytes / KeptFrame::bytes_per_pixel / kept_frame_count(settings);
    const int longest = std::max(width, height);
    for (int factor = 1 + (longest - 1) / settings.longest_side;; ++factor) {
        Shrink shrink{std::min(factor, width), std::min(factor, height)};
        shrink.width = width / shrink.columns;
        shrink.height = height / shrink.rows;
        if (factor >= longest ||
            static_cast<std::size_t>(shrink.width) * static_cast<std::size_t>(shrink.height) <= pixels)
            return shrink;
    }
}

FrameRing::FrameRing(const FrameHistorySettings &settings)
    : settings_(checked(settings)), capacity_(kept_frame_count(settings)) {
}

void FrameRing::advance(double seconds) {
    if (!std::isfinite(seconds) || seconds < 0)
        throw std::invalid_argument("Frame time must be finite and nonnegative");
    time_ += seconds;
}

std::optional<FrameRing::Slot> FrameRing::take_due() {
    const auto slot = static_cast<Slot>(time_ * settings_.frames_per_second + slot_rounding);
    if (taken_ && slot <= *taken_)
        return std::nullopt;
    taken_ = slot;
    return slot;
}

void FrameRing::add(Slot slot, std::shared_ptr<const KeptFrame> frame) {
    if (!frame || (added_ && slot <= *added_))
        throw std::invalid_argument("Kept frames are added in order");
    if (added_ && !frames_.empty()) {
        const auto most = static_cast<Slot>(std::floor(longest_repeat * settings_.frames_per_second));
        for (Slot missed = std::min(slot - *added_ - 1, most); missed > 0; --missed)
            push(frames_.back());
    }
    added_ = slot;
    push(std::move(frame));
}

void FrameRing::forget() {
    frames_.clear();
}

void FrameRing::push(std::shared_ptr<const KeptFrame> frame) {
    if (frames_.size() == capacity_)
        frames_.pop_front();
    frames_.push_back(std::move(frame));
}
}
