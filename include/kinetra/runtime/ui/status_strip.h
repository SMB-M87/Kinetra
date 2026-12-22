#pragma once

#include <kinetra/view/ui/layout.h>
#include <kinetra/view/ui/theme.h>

#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra {
class Runtime;
}

namespace kinetra::ui {

struct StatusItem {
    std::string name;
    std::string value;
    std::optional<Color> dot{};
    std::optional<double> meter{};
};

using StatusRow = std::vector<StatusItem>;

using TextMeasure = std::function<float(std::string_view)>;

std::string elided(std::string_view text, float width, const TextMeasure &measure);

struct StatusMeter {
    Rect track{};
    float filled{};
};

struct StatusPlace {
    Rect item{};
    Rect value{};
    std::optional<Rect> dot{};
    std::optional<StatusMeter> meter{};
};

struct StatusStripLayout {
    Rect panel{};
    std::vector<std::vector<StatusPlace>> rows;
};

StatusStripLayout status_strip_layout(const Theme &theme, const std::vector<StatusRow> &rows,
                                      Vec2 bottom_left, float max_width, float scale);

struct StatusTexts {
    std::string name;
    Vec2 name_origin{};
    std::string value;
    Vec2 value_origin{};
};

StatusTexts status_item_texts(const StatusItem &item, const StatusPlace &place, float scale,
                              const TextMeasure &measure);

void draw_status_strip(Runtime &runtime, const Theme &theme, const std::vector<StatusRow> &rows,
                       const StatusStripLayout &layout, float scale);

struct StatusMessage {
    std::string title;
    std::string detail;
};

struct MessageLine {
    std::string text;
    Vec2 origin{};
    bool title{};
};

struct MessageCardLayout {
    Rect card{};
    Rect mark{};
    std::vector<MessageLine> lines;
};

struct MessageFade {
    double hold{3};
    double fade{1};
};

MessageCardLayout message_card_layout(const Theme &theme, const StatusMessage &message, Rect area,
                                      float scale, float max_width = 420);

float message_opacity(double age, const Motion &motion = {}, const MessageFade &fade = {});

Vec2 message_mark_origin(const Theme &theme, Rect mark, const TextMeasure &measure);

void draw_message_mark(Runtime &runtime, const Theme &theme, Rect mark);

void draw_message_card(Runtime &runtime, const Theme &theme, const MessageCardLayout &layout, float scale,
                       float opacity);

}
