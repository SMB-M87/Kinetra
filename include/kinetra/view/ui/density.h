#pragma once

#include <kinetra/simulation/math.h>

#include <algorithm>
#include <cmath>
#include <optional>
#include <string_view>

namespace kinetra::ui {

inline constexpr float reference_dpi = 96;
inline constexpr float max_density = 4;

constexpr float density_from_dpi(float dpi) {
    const float density = dpi / reference_dpi;
    return density >= 1 ? std::min(density, max_density) : 1.f;
}

inline std::optional<float> xft_dpi(std::string_view resources) {
    constexpr std::string_view key = "Xft.dpi:";
    std::size_t at = 0;
    while ((at = resources.find(key, at)) != std::string_view::npos) {
        if (at == 0 || resources[at - 1] == '\n') {
            std::string_view value = resources.substr(at + key.size());
            value = value.substr(0, value.find('\n'));
            const auto first = value.find_first_not_of(" \t");
            if (first == std::string_view::npos)
                return std::nullopt;
            value.remove_prefix(first);
            float dpi = 0, step = 1;
            bool digits = false, fraction = false;
            for (const char c : value) {
                if (c == '.' && !fraction) {
                    fraction = true;
                } else if (c >= '0' && c <= '9') {
                    const auto digit = static_cast<float>(c - '0');
                    digits = true;
                    if (!fraction) {
                        dpi = dpi * 10 + digit;
                    } else {
                        step /= 10;
                        dpi += digit * step;
                    }
                } else if (c == ' ' || c == '\t' || c == '\r') {
                    break;
                } else {
                    return std::nullopt;
                }
            }
            if (!digits || !std::isfinite(dpi) || dpi <= 0)
                return std::nullopt;
            return dpi;
        }
        at += key.size();
    }
    return std::nullopt;
}

constexpr float display_density(std::string_view video_driver, std::optional<float> xft) {
    return video_driver == "x11" && xft ? density_from_dpi(*xft) : 1.f;
}

inline float fit_scale(Vec2 viewport, Vec2 fits, float cap, float density = 1) {
    const float lift = density >= 1 ? std::min(density, max_density) : 1.f;
    return std::min({cap * lift, viewport.x / fits.x, viewport.y / fits.y});
}

}
