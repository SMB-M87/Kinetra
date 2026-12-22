#pragma once
#include <kinetra/runtime/ui/frame.h>
#include <kinetra/simulation/geometry.h>
#include <kinetra/view/actions.h>
#include <kinetra/view/camera.h>
#include <kinetra/view/ui/explain.h>

#include <array>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra {
class SceneCamera;
}

namespace kinetra::ui {

inline constexpr double explain_delay = 0.4;
inline constexpr float explain_card_width = 260;
inline constexpr float explain_card_offset = 16;
inline constexpr float explain_border_width = 2;
inline constexpr float explain_mark_size = 14;
inline constexpr Vec2 explain_mark_offset{10, 14};

struct ExplainModeState {
    bool on{};
    std::string resting{};
    double rested{};
    Actions<> actions{};
};

struct ExplainIndicator {
    std::array<Rect, 4> border{};
    Rect mark{};
};

ExplainIndicator explain_indicator(Vec2 viewport, Vec2 pointer, float scale, Device device);

struct ExplainShown {
    const ExplainCard *card{};
    Rect rect{};
};

inline void explain(Frame &frame, const ConvexShape &shape, std::string_view card) {
    frame.explain_world(shape.core(), shape.radius, card);
}

inline void explain(Frame &frame, const ConvexShape &shape, SolidHeight rise, std::string_view card) {
    frame.explain_world(shape.core(), shape.radius, rise, card);
}

bool explains_point(const ExplainRegistry &registry, const ExplainEntry &entry, Vec2 pointer,
                    const Camera2D &camera);
bool explains_point(const ExplainRegistry &registry, const ExplainEntry &entry, Vec2 pointer,
                    const SceneCamera &eye);

const ExplainEntry *explained_at(const ExplainRegistry &registry, Vec2 pointer, const Camera2D &camera);
const ExplainEntry *explained_at(const ExplainRegistry &registry, Vec2 pointer, const SceneCamera &eye);

std::vector<ExplainEntry> unexplained(const ExplainRegistry &registry, const CardCatalog &catalog);

std::string card_body(const ExplainCard &card);

ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,
                          const Camera2D &camera, double elapsed, std::span<const Rect> avoid = {});
ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,
                          const SceneCamera &eye, double elapsed, std::span<const Rect> avoid = {});

bool help_button(Frame &frame, Rect rect, ExplainModeState &explain, std::string_view card,
                 std::span<const Rect> rivals = {});

}
