#include <kinetra/runtime/ui/explain_mode.h>

#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/actions.h>
#include <kinetra/view/scene_camera.h>
#include <kinetra/view/solid_picker.h>
#include <kinetra/view/ui/touch_target.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <vector>

namespace kinetra::ui {
namespace {

float segment_distance_squared(Vec2 point, Vec2 a, Vec2 b) {
    const Vec2 edge = b - a;
    const float length_squared = edge.x * edge.x + edge.y * edge.y;
    float along = 0;
    if (length_squared > 0)
        along = std::clamp(((point.x - a.x) * edge.x + (point.y - a.y) * edge.y) / length_squared, 0.f, 1.f);
    const Vec2 nearest = a + edge * along;
    const Vec2 delta = point - nearest;
    return delta.x * delta.x + delta.y * delta.y;
}

bool contains(std::span<const Vec2> core, float radius, Vec2 point) {
    if (core.size() >= 3) {
        bool left = true, right = true;
        for (std::size_t i = 0; i < core.size() && (left || right); ++i) {
            const Vec2 a = core[i];
            const Vec2 b = core[(i + 1) % core.size()];
            const float cross = (b.x - a.x) * (point.y - a.y) - (b.y - a.y) * (point.x - a.x);
            left = left && cross >= 0;
            right = right && cross <= 0;
        }
        if (left || right)
            return true;
    }
    float nearest = std::numeric_limits<float>::infinity();
    for (std::size_t i = 0; i < core.size(); ++i)
        nearest = std::min(nearest, segment_distance_squared(point, core[i], core[(i + 1) % core.size()]));
    return nearest <= radius * radius;
}

Vec2 viewport_of(const Camera2D &camera) {
    return camera.viewport;
}
Vec2 viewport_of(const SceneCamera &eye) {
    return eye.camera().viewport;
}

class FloorLook {
  public:
    FloorLook(const Camera2D &camera, Vec2 pointer) : camera_(camera), pointer_(pointer) {}
    std::optional<double> distance(std::span<const Vec2> core, const ExplainEntry &entry) const {
        if (!kinetra::detail::in_window(pointer_, camera_.viewport) ||
            !contains(core, entry.radius, camera_.screen_to_world(pointer_)))
            return std::nullopt;
        return 0;
    }
    double undecided() const { return 0; }

  private:
    const Camera2D &camera_;
    Vec2 pointer_;
};

class SceneLook {
  public:
    SceneLook(const SceneCamera &eye, Vec2 pointer)
        : sight_(eye, pointer), floor_(eye.ground(pointer)),
          in_window_(kinetra::detail::in_window(pointer, eye.camera().viewport)) {}
    std::optional<double> distance(std::span<const Vec2> core, const ExplainEntry &entry) const {
        if (!in_window_)
            return std::nullopt;
        if (entry.rise && !sight_.flat())
            return sight_.extruded(core, entry.radius, *entry.rise);
        if (!contains(core, entry.radius, floor_))
            return std::nullopt;
        return sight_.distance_at(0);
    }
    double undecided() const { return sight_.undecided(); }

  private:
    kinetra::detail::Sight sight_;
    Vec2 floor_;
    bool in_window_;
};

template <typename Look>
bool explains(const ExplainRegistry &registry, const ExplainEntry &entry, Vec2 pointer, const Look &look) {
    return entry.world ? look.distance(registry.core(entry), entry).has_value()
                       : entry.rect.contains(pointer);
}

template <typename Look>
const ExplainEntry *topmost_at(const ExplainRegistry &registry, Vec2 pointer, const Look &look) {
    const auto &entries = registry.entries();
    std::size_t first = entries.size();
    while (first > 0 && (entries[first - 1].world || !entries[first - 1].rect.contains(pointer)))
        --first;
    kinetra::detail::NearestSolid nearest;
    for (std::size_t i = first; i < entries.size(); ++i)
        if (entries[i].world)
            if (const auto distance = look.distance(registry.core(entries[i]), entries[i]))
                nearest.meet(i, *distance, look.undecided());
    if (nearest.index)
        return &entries[*nearest.index];
    return first > 0 ? &entries[first - 1] : nullptr;
}

}

bool explains_point(const ExplainRegistry &registry, const ExplainEntry &entry, Vec2 pointer,
                    const Camera2D &camera) {
    return explains(registry, entry, pointer, FloorLook{camera, pointer});
}

bool explains_point(const ExplainRegistry &registry, const ExplainEntry &entry, Vec2 pointer,
                    const SceneCamera &eye) {
    return explains(registry, entry, pointer, SceneLook{eye, pointer});
}

const ExplainEntry *explained_at(const ExplainRegistry &registry, Vec2 pointer, const Camera2D &camera) {
    return topmost_at(registry, pointer, FloorLook{camera, pointer});
}

const ExplainEntry *explained_at(const ExplainRegistry &registry, Vec2 pointer, const SceneCamera &eye) {
    return topmost_at(registry, pointer, SceneLook{eye, pointer});
}

std::vector<ExplainEntry> unexplained(const ExplainRegistry &registry, const CardCatalog &catalog) {
    std::vector<ExplainEntry> missing;
    for (const ExplainEntry &entry : registry.entries())
        if (entry.card.empty() || !catalog.contains(entry.card))
            missing.push_back(entry);
    return missing;
}

std::string card_body(const ExplainCard &card) {
    std::string body;
    const auto paragraph = [&body](std::string_view text) {
        if (text.empty())
            return;
        if (!body.empty())
            body += "\n\n";
        body += text;
    };
    paragraph(card.what);
    paragraph(card.why);
    if (!card.try_this.empty())
        paragraph("Try: " + card.try_this);
    return body;
}

ExplainIndicator explain_indicator(Vec2 viewport, Vec2 pointer, float scale, Device device) {
    ExplainIndicator indicator;
    const float width = std::max(1.f, std::round(explain_border_width * scale));
    const float side = std::max(0.f, viewport.y - 2 * width);
    indicator.border = {Rect{{0, 0}, {viewport.x, width}}, Rect{{0, viewport.y - width}, {viewport.x, width}},
                        Rect{{0, width}, {width, side}}, Rect{{viewport.x - width, width}, {width, side}}};
    const bool inside = pointer.x >= 0 && pointer.y >= 0 && pointer.x < viewport.x && pointer.y < viewport.y;
    if (device == Device::touch || !inside)
        return indicator;
    const float size = explain_mark_size * scale;
    const Vec2 offset = explain_mark_offset * scale;
    Vec2 corner = pointer + offset;
    if (corner.x + size > viewport.x)
        corner.x = pointer.x - offset.x - size;
    if (corner.y + size > viewport.y)
        corner.y = pointer.y - offset.y - size;
    indicator.mark = snapped(Rect{corner, {size, size}});
    return indicator;
}

namespace {

void draw_indicator(Frame &frame, const ExplainIndicator &indicator) {
    Runtime *runtime = frame.runtime();
    if (!runtime)
        return;
    const Theme &theme = frame.theme();
    const float scale = frame.scale();
    for (const Rect &edge : indicator.border)
        draw_frame(*runtime, edge, FrameStyle{.fill = theme.colors.accent}, scale);
    if (indicator.mark.size.x <= 0)
        return;
    draw_frame(*runtime, indicator.mark, control_frame(theme, true), scale);
    const Vec2 icon{5 * scale, 7 * scale};
    draw_icon(*runtime, theme, Icon::help, indicator.mark.center() - icon * 0.5f, scale, theme.colors.bright);
}

float overlap(Rect a, std::span<const Rect> areas) {
    float total = 0;
    for (const Rect &b : areas) {
        const float x = std::min(a.right(), b.right()) - std::max(a.left(), b.left());
        const float y = std::min(a.bottom(), b.bottom()) - std::max(a.top(), b.top());
        if (x >= 1 && y >= 1)
            total += x * y;
    }
    return total;
}

Vec2 card_corner(Vec2 pointer, Vec2 size, float offset, Vec2 viewport, std::span<const Rect> avoid) {
    const float right = pointer.x + offset, left = pointer.x - offset - size.x;
    const float below = pointer.y + offset, above = pointer.y - offset - size.y;
    const float side = right + size.x > viewport.x ? left : right;
    const float other_side = side == right ? left : right;
    const float first = below + size.y > viewport.y ? above : below;
    const float second = first == below ? above : below;
    const auto clamped = [&](Vec2 corner) {
        return Vec2{std::clamp(corner.x, 0.f, std::max(0.f, viewport.x - size.x)),
                    std::clamp(corner.y, 0.f, std::max(0.f, viewport.y - size.y))};
    };
    const std::array<Vec2, 4> quadrants{Vec2{side, first}, Vec2{other_side, first}, Vec2{side, second},
                                        Vec2{other_side, second}};
    const Vec2 wanted = clamped(quadrants[0]);
    if (avoid.empty())
        return wanted;
    std::vector<Rect> areas(avoid.begin(), avoid.end());
    areas.push_back({pointer - Vec2{offset, offset}, Vec2{2 * offset, 2 * offset}});
    std::vector<Vec2> candidates;
    for (Vec2 quadrant : quadrants) {
        candidates.push_back(clamped(quadrant));
        for (const Rect &area : avoid) {
            candidates.push_back(clamped({quadrant.x, area.top() - size.y}));
            candidates.push_back(clamped({quadrant.x, area.bottom()}));
            candidates.push_back(clamped({area.left() - size.x, quadrant.y}));
            candidates.push_back(clamped({area.right(), quadrant.y}));
        }
    }
    std::optional<Vec2> best;
    float least = 0, nearest = 0;
    for (Vec2 corner : candidates) {
        const float covered = overlap(Rect{corner, size}, areas);
        const float away = length(corner - wanted);
        if (!best || covered < least || (covered == least && away < nearest)) {
            best = corner;
            least = covered;
            nearest = away;
        }
    }
    return *best;
}

template <typename Eye>
ExplainShown show_card(Frame &frame, ExplainModeState &state, const CardCatalog &catalog, const Eye &eye,
                       double elapsed, Vec2 pointer, float card_offset, std::span<const Rect> avoid) {
    const Vec2 viewport = viewport_of(eye);
    const ExplainEntry *under = explained_at(frame.explained(), pointer, eye);
    const std::string card_id = under ? under->card : std::string();
    if (card_id != state.resting) {
        state.resting = card_id;
        state.rested = 0;
    }
    state.rested += elapsed;
    const ExplainCard *card = catalog.find(card_id);
    if (card_id.empty() || !card || state.rested < explain_delay)
        return {};

    const std::string body = card_body(*card);
    const float offset = card_offset * frame.scale();
    const float width = std::min(explain_card_width * frame.scale(), viewport.x);
    const float height = std::min(card_height(frame, width, card->title, body), viewport.y);
    const Vec2 corner = card_corner(pointer, {width, height}, offset, viewport, avoid);
    const Rect rect = snapped(Rect{corner, {width, height}});
    ui::card(frame, rect, card->title, body, card->id);
    return {card, rect};
}

template <typename Eye>
ExplainShown explained_frame(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,
                             const Eye &eye, double elapsed, std::span<const Rect> avoid) {
    static const Bindings<> bindings{};
    state.actions = read_actions(frame.input(), bindings, state.actions);
    if (!state.on) {
        state.resting.clear();
        state.rested = 0;
        return {};
    }
    const Vec2 pointer = state.actions.point.position;
    const ExplainIndicator indicator =
        explain_indicator(viewport_of(eye), pointer, frame.scale(), state.actions.device);
    const float card_offset = explain_card_offset + (indicator.mark.size.x > 0 ? explain_mark_size : 0.f);
    const ExplainShown shown = show_card(frame, state, catalog, eye, elapsed, pointer, card_offset, avoid);
    draw_indicator(frame, indicator);
    return shown;
}

}

ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,
                          const Camera2D &camera, double elapsed, std::span<const Rect> avoid) {
    return explained_frame(frame, state, catalog, camera, elapsed, avoid);
}

ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,
                          const SceneCamera &eye, double elapsed, std::span<const Rect> avoid) {
    return explained_frame(frame, state, catalog, eye, elapsed, avoid);
}

bool help_button(Frame &frame, Rect rect, ExplainModeState &explain, std::string_view card,
                 std::span<const Rect> rivals) {
    frame.explain(rect, card);
    const WidgetId id = frame.id("?", card);
    const Actions<> ui = ui_actions(frame.input());
    std::vector<Rect> targets{rect};
    targets.insert(targets.end(), rivals.begin(), rivals.end());
    const float minimum = touch_minimum(ui.device, frame.input().density);
    const bool aimed = touch_hit(targets, ui.point.position, minimum) == std::size_t{0};
    const bool lit = aimed && frame.hovered(touch_target(rect, minimum), id);
    const bool pressed = lit && ui.point.started;
    if (pressed) {
        frame.activate(id);
        explain.on = !explain.on;
    }
    if (Runtime *runtime = frame.runtime()) {
        const Theme &theme = frame.theme();
        const float scale = frame.scale();
        draw_frame(*runtime, rect, control_frame(theme, lit || explain.on), scale);
        const Vec2 icon{5 * scale, 7 * scale};
        draw_icon(*runtime, theme, Icon::help, rect.center() - icon * 0.5f, scale,
                  lit || explain.on ? theme.colors.bright : theme.colors.text);
    }
    return pressed;
}

}
