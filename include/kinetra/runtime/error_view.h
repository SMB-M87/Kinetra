#pragma once

#include <kinetra/view/input.h>

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra {
class Runtime;

struct ErrorPanelInput {
    bool captured{};
    bool close{};
    double first_line{};
};

namespace error_panel {
Aabb bounds(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});
Aabb close_bounds(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});
std::vector<std::string> lines(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});
std::size_t visible_lines(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});
ErrorPanelInput update(const Input &input, std::string_view message, Vec2 viewport,
                       std::optional<Aabb> keep_clear = {}, double first_line = 0);
void draw(Runtime &runtime, std::string_view message, Vec2 pointer, std::optional<Aabb> keep_clear = {},
          double first_line = 0);
}
}
