#pragma once

#include <array>
#include <optional>
#include <stdexcept>
#include <string_view>

namespace kinetra {

enum class ViewMode {
    flat,
    angled,
    perspective,
};

struct ViewSettings {
    ViewMode mode{ViewMode::flat};
};

inline constexpr std::array view_modes{ViewMode::flat, ViewMode::angled, ViewMode::perspective};

constexpr std::string_view view_name(ViewMode mode) {
    switch (mode) {
    case ViewMode::flat:
        return "2D";
    case ViewMode::angled:
        return "2.5D";
    case ViewMode::perspective:
        return "3D";
    }
    throw std::invalid_argument("Unknown ViewMode value");
}

constexpr std::optional<ViewMode> view_named(std::string_view name) {
    for (const ViewMode mode : view_modes)
        if (view_name(mode) == name)
            return mode;
    return std::nullopt;
}

}
