#pragma once

#include <kinetra/runtime/renderer.h>
#include <kinetra/runtime/ui/frame.h>
#include <kinetra/runtime/ui/widgets.h>

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra::ui {

struct PictureCardLayout {
    Rect picture{};
    Rect name{};
    Rect summary{};
};

float picture_card_height(const Frame &frame, float width);

PictureCardLayout picture_card_layout(const Frame &frame, Rect rect);

std::vector<std::string> clipped_lines(const Theme &theme, TextRole role, std::string_view text, float width,
                                       std::size_t max_lines);

std::string clipped_name(const Theme &theme, TextRole role, std::string_view name, float width);

struct PictureCardEvent {
    bool lit{false};
    bool pressed{false};
};

PictureCardEvent picture_card(Frame &frame, Rect rect, const std::shared_ptr<const RgbaImage> &picture,
                              std::string_view name, std::string_view summary, Color accent, bool lit,
                              std::string_view card);

struct CardOverlayLayout {
    Rect panel{};
    Rect picture{};
    Rect title{};
    Rect text{};
    Rect start{};
    Rect hint{};
};

inline constexpr float card_overlay_growth = 1.5f;

CardOverlayLayout card_overlay_layout(const Frame &frame, Rect anchor, Vec2 viewport, std::string_view text);

CardOverlayLayout shifted(const CardOverlayLayout &layout, Vec2 offset);

bool card_overlay(Frame &frame, const CardOverlayLayout &layout,
                  const std::shared_ptr<const RgbaImage> &picture, std::string_view name,
                  std::string_view text, Color accent, std::string_view hint, std::string_view card);

bool card_overlay(Frame &frame, Rect anchor, Vec2 viewport, const std::shared_ptr<const RgbaImage> &picture,
                  std::string_view name, std::string_view text, Color accent, std::string_view hint,
                  std::string_view card);

}
