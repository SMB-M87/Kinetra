#include <kinetra/runtime/attract.h>

#include <kinetra/runtime/debug_menu.h>
#include <kinetra/runtime/ui/draw.h>

#include <algorithm>
#include <cmath>
#include <exception>
#include <stdexcept>
#include <utility>

namespace kinetra {
namespace {
constexpr float bar_rows = 1.6f;

bool pointer_down(const Input &input) {
    return input.mouse_down || input.right_mouse_down || !input.fingers.empty();
}

Input scene_input() {
    Input input;
    input.mouse = {-1, -1};
    return input;
}

double frame_seconds(double real_seconds) {
    return std::isfinite(real_seconds) ? std::clamp(real_seconds, 0.0, longest_attract_frame) : 0;
}

struct ThemeRestore {
    Runtime &runtime;
    const ui::Theme theme;
    ~ThemeRestore() { runtime.set_theme(theme); }
};
}

bool presses_anything(const Input &input) {
    return input.other_pressed || input.clicked || input.right_clicked || input.wheel != 0 ||
           !input.text.empty() || std::ranges::find(input.pressed, true) != input.pressed.end() ||
           std::ranges::any_of(input.fingers, &Finger::started);
}

AttractLayout::AttractLayout(Vec2 viewport) {
    if (!finite(viewport) || viewport.x <= 0 || viewport.y <= 0)
        throw std::invalid_argument("Invalid attract viewport");
    scale = DebugMenu::scale(viewport);
    const float rows = std::round(bar_rows * ui::default_theme().metrics.row_height * scale);
    const float height = std::min(std::max(rows, 1.f), viewport.y / 2);
    picture = {{}, {viewport.x, viewport.y - height}};
    bar = {{0, picture.bottom()}, {viewport.x, height}};
}

AttractMode::AttractMode(AttractSettings settings) : settings_(std::move(settings)) {
    if (!(settings_.idle_seconds > 0) || !(settings_.scene_seconds > 0))
        throw std::invalid_argument("AttractMode: idle_seconds and scene_seconds must be more than zero");
    if (!std::ranges::all_of(settings_.scenes, [](const AttractScene &scene) { return bool(scene.create); }))
        throw std::invalid_argument("AttractMode: a scene has no factory");
}

bool AttractMode::untouched(const Input &input) {
    const bool moved = mouse_ != input.mouse;
    mouse_ = input.mouse;
    return !moved && !presses_anything(input) && !pointer_down(input) && input.dropped.empty() &&
           !input.file && std::ranges::find(input.held, true) == input.held.end();
}

bool AttractMode::play_from(std::size_t scene, Vec2 viewport) {
    session_.reset();
    played_ = 0;
    drawing_failed_ = false;
    const std::size_t count = settings_.scenes.size();
    for (std::size_t tried = 0; tried < count; ++tried) {
        scene_ = (scene + tried) % count;
        camera_ = {};
        camera_.viewport = AttractLayout(viewport).picture.size;
        try {
            session_ = settings_.scenes[scene_].create(camera_);
            if (session_) {
                session_->advance(0, scene_input(), camera_);
                return true;
            }
        } catch (const std::exception &) {
            session_.reset();
        }
    }
    return false;
}

bool AttractMode::plays_on(double seconds) {
    if (drawing_failed_)
        return false;
    try {
        session_->advance(seconds, scene_input(), camera_);
        return session_->request() == SessionRequest::none;
    } catch (const std::exception &) {
        return false;
    }
}

AttractStep AttractMode::step(double real_seconds, const Input &input, Vec2 viewport) {
    const bool untouched = this->untouched(input);
    const double seconds = frame_seconds(real_seconds);
    if (session_) {
        if (presses_anything(input)) {
            rest();
            scene_ = (scene_ + 1) % settings_.scenes.size();
            settling_ = true;
            return AttractStep::stopped;
        }
        played_ += seconds;
        if (played_ < settings_.scene_seconds) {
            camera_.viewport = AttractLayout(viewport).picture.size;
            if (plays_on(seconds))
                return AttractStep::playing;
            ++ended_early_;
        } else
            ended_early_ = 0;
        if (ended_early_ < settings_.scenes.size() && play_from(scene_ + 1, viewport))
            return AttractStep::changed;
        rest();
        return AttractStep::stopped;
    }
    if (settling_) {
        settling_ = pointer_down(input);
        if (settling_)
            return AttractStep::settling;
    }
    idle_ = untouched ? idle_ + seconds : 0;
    if (settings_.scenes.empty() || idle_ < settings_.idle_seconds)
        return AttractStep::waiting;
    idle_ = 0;
    return play_from(scene_, viewport) ? AttractStep::started : AttractStep::waiting;
}

void AttractMode::rest() {
    session_.reset();
    idle_ = 0;
    played_ = 0;
    ended_early_ = 0;
    drawing_failed_ = false;
    settling_ = false;
}

void AttractMode::draw(Runtime &runtime, const Accessibility &accessibility) {
    if (!session_)
        return;
    const AttractScene &scene = settings_.scenes[scene_];
    const AttractLayout layout(runtime.camera.viewport);
    const ui::Theme look = runtime.theme();
    runtime.begin();
    {
        const ThemeRestore restore{runtime, look};
        if (scene.theme)
            runtime.set_theme(ui::theme_for(accessibility, *scene.theme));
        try {
            runtime.draw_into(layout.picture, camera_, [&] { session_->render(runtime); });
        } catch (const std::exception &) {
            drawing_failed_ = true;
        }
    }
    ui::draw_frame(runtime, layout.bar, {.fill = look.colors.title_bar}, layout.scale);
    constexpr auto role = ui::TextRole::heading;
    const float width = ui::drawn_text_width(runtime, look, role, scene.caption);
    const float room = layout.bar.size.x - 2 * look.metrics.padding * layout.scale;
    const float scale = width > 0 ? std::min(layout.scale, std::max(room, 1.f) / width) : layout.scale;
    ui::draw_text(runtime, look, role, scene.caption,
                  layout.bar.center() - Vec2{width, ui::text_height(look, role)} * scale / 2, scale,
                  look.colors.bright);
    runtime.end();
}
}
