#pragma once

#include <kinetra/runtime/session.h>
#include <kinetra/view/accessibility.h>
#include <kinetra/view/camera.h>
#include <kinetra/view/input.h>
#include <kinetra/view/ui/layout.h>
#include <kinetra/view/ui/theme.h>

#include <cstddef>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace kinetra {

struct AttractScene {
    std::string caption{};
    std::function<std::unique_ptr<Session>(Camera2D &)> create{};
    std::optional<ui::Theme> theme{};
};

struct AttractSettings {
    std::vector<AttractScene> scenes{};
    double idle_seconds{60};
    double scene_seconds{20};
};

enum class AttractStep {
    waiting,
    started,
    playing,
    changed,
    stopped,
    settling,
};

inline constexpr double longest_attract_frame = 1;

[[nodiscard]] bool presses_anything(const Input &input);

struct AttractLayout {
    explicit AttractLayout(Vec2 viewport);
    float scale{};
    ui::Rect picture{}, bar{};
};

class AttractMode {
  public:
    explicit AttractMode(AttractSettings settings);

    AttractStep step(double real_seconds, const Input &input, Vec2 viewport);
    void rest();
    void draw(Runtime &runtime, const Accessibility &accessibility = {});

    Session *session() const { return session_.get(); }
    std::optional<std::size_t> scene() const {
        return session_ ? std::optional<std::size_t>(scene_) : std::nullopt;
    }
    double idle() const { return idle_; }

  private:
    AttractSettings settings_;
    std::unique_ptr<Session> session_;
    Camera2D camera_;
    std::size_t scene_{}, ended_early_{};
    double idle_{}, played_{};
    std::optional<Vec2> mouse_;
    bool settling_{}, drawing_failed_{};

    bool untouched(const Input &input);
    bool play_from(std::size_t scene, Vec2 viewport);
    bool plays_on(double seconds);
};

}
