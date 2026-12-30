#pragma once

#include <kinetra/runtime/ui/frame.h>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <variant>
#include <vector>

namespace kinetra::ui {

enum class Trend {
    none,
    better,
    worse,
};

struct EndFigure {
    std::string label;
    std::string value;
    std::string comparison;
    Trend trend{Trend::none};
};

struct EndFigures {
    std::vector<EndFigure> figures;
    std::size_t columns{4};
};

struct EndView {
    std::string label;
    float share{0.5f};
    float aspect{16.f / 9.f};
};

struct EndSeries {
    std::string label;
    std::vector<float> samples;
    float low{0};
    float high{1};
    std::optional<float> marker{};
    std::optional<EndView> view{};
};

struct EndNotes {
    std::vector<std::string> lines;
};

struct EndTableRow {
    std::vector<std::string> cells;
    bool dim{false};
};

struct EndTable {
    std::string label;
    std::vector<EndTableRow> rows;
    std::optional<EndView> view{};
};

using EndSection = std::variant<EndFigures, EndSeries, EndNotes, EndTable>;

struct EndRow {
    std::vector<float> widths;
    std::size_t action{0};
};

struct EndTitleControl {
    Vec2 size{};
    bool refusal{false};
};

struct EndScreen {
    std::string title;
    std::string subtitle;
    std::string badge;
    std::vector<EndSection> sections;
    std::string action;
    std::string hint;
    std::string card;
    float max_width{560};
    float narrow_width{480};
    float backdrop{0.55f};
    std::optional<EndRow> row{};
    std::optional<EndTitleControl> title_control{};
};

struct EndScreenState {
    double lock{0.5};
    double fade{0.25};
    double shown{0};
    std::vector<std::int64_t> locked_fingers{};

    void advance(double real_seconds);
    void reset() {
        shown = 0;
        locked_fingers.clear();
    }
    bool unlocked() const { return shown >= lock; }
    float opacity(const Motion &motion = {}) const;
};

struct EndTableLayout {
    Rect table{};
    std::vector<Rect> rows{};
    std::vector<Rect> columns{};
    Rect view_frame{};
};

struct EndScreenLayout {
    Rect card;
    Rect title;
    Rect badge;
    Rect subtitle;
    std::vector<Rect> sections;
    std::vector<Rect> views;
    Rect action;
    Rect hint;
    std::size_t figure_columns{};
    std::vector<Rect> row{};
    std::vector<EndTableLayout> tables{};
    Rect title_control{};
    Rect refusal{};
};

EndScreenLayout end_screen_layout(const Frame &frame, Rect area, const EndScreen &screen);

bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state,
                std::span<const Rect> above = {});

}
