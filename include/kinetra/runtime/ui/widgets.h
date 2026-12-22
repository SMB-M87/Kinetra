#pragma once

#include <kinetra/runtime/ui/frame.h>
#include <kinetra/view/camera.h>

#include <cstddef>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra {
class SceneCamera;
struct Vec3;
}

namespace kinetra::ui {

Rect panel(Frame &frame, Rect rect, std::string_view title, std::string_view card);

bool button(Frame &frame, Rect rect, std::string_view label, std::string_view card);

struct SliderRange {
    float min{0};
    float max{1};
    float step{0};
};

bool slider(Frame &frame, Rect rect, std::string_view label, float &value, SliderRange range,
            std::string_view card);

float slider_value(float value, SliderRange range);

void draw_slider(Runtime &runtime, const Theme &theme, Rect rect, std::string_view label, float value,
                 SliderRange range, float scale, bool lit);

std::string slider_text(float value, SliderRange range);

struct ListState {
    std::size_t selected{0};
    float scroll{0};
    bool focused{false};
    float dragged{0};
};

bool list(Frame &frame, Rect rect, std::span<const std::string> items, ListState &state,
          std::string_view card, std::size_t lines = 1);

std::size_t visible_rows(const Frame &frame, Rect rect, std::size_t lines = 1);

Rect list_row(const Frame &frame, Rect rect, const ListState &state, std::size_t row, std::size_t lines = 1);

struct TextFieldState {
    std::string text;
    std::size_t caret{0};
    std::size_t max_length{64};
    bool focused{false};
};

enum class TextFieldEvent {
    none,
    changed,
    submitted,
    cancelled,
};

TextFieldEvent text_field(Frame &frame, Rect rect, std::string_view hint, TextFieldState &state,
                          std::string_view card);

std::vector<std::string> wrap_text(const Theme &theme, TextRole role, std::string_view text, float width);

float card_height(const Frame &frame, float width, std::string_view title, std::string_view body);

void card(Frame &frame, Rect rect, std::string_view title, std::string_view body, std::string_view card);

struct LegendRow {
    Color swatch{};
    std::string label;
    std::string card;
    bool on{true};
    std::string nothing;
};

struct LegendState {
    bool open{true};
};

std::string legend_note(const LegendRow &row);

float legend_height(const Frame &frame, std::size_t count, const LegendState &state);

Rect legend_row(const Frame &frame, Rect rect, const LegendState &state, std::size_t row);

bool legend(Frame &frame, Rect rect, std::string_view title, std::span<LegendRow> rows, LegendState &state,
            std::string_view card);

inline constexpr double named_bar_half_life = 0.08;

std::string named_bar_text(std::string_view label, float value, std::string_view unit);

void named_bar(Frame &frame, Rect rect, std::string_view label, float value, float maximum,
               std::string_view unit, Color color, std::string_view card);

Rect tag_rect(const Frame &frame, const Camera2D &camera, Vec2 point, float radius, std::string_view text);
std::optional<Rect> tag_rect(const Frame &frame, const SceneCamera &eye, Vec3 point, float radius,
                             std::string_view text);

Rect tag(Frame &frame, const Camera2D &camera, Vec2 point, float radius, std::string_view text, Color color,
         std::string_view card);
std::optional<Rect> tag(Frame &frame, const SceneCamera &eye, Vec3 point, float radius, std::string_view text,
                        Color color, std::string_view card);

}
