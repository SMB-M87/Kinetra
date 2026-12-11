#include <kinetra/runtime/ui/time_controls.h>

#include <kinetra/runtime/ui/draw.h>
#include <kinetra/view/actions.h>

namespace kinetra::ui {

void draw_time_button(Runtime &runtime, const Theme &theme, Rect rect, TimeButton button,
                      const TimeControl &time, float scale, bool lit) {
    switch (button) {
    case TimeButton::pause:
        draw_icon_button(runtime, theme, rect, time.paused() ? Icon::play : Icon::pause, scale, lit);
        break;
    case TimeButton::step:
        draw_icon_button(runtime, theme, rect, Icon::step, scale, lit);
        break;
    case TimeButton::speed:
        draw_text_button(runtime, theme, rect, time.speed_label(), scale, lit);
        break;
    case TimeButton::none:
        break;
    }
}

TimeButton time_controls(Frame &frame, Rect rect, TimeControl &time, const TimeControlCards &cards) {
    const auto rects = time_button_rects(rect, frame.theme().metrics.gap * frame.scale());
    // The names only tell the buttons' ids apart; nothing shows them.
    constexpr std::array<std::string_view, time_button_count> names{"PAUSE", "STEP", "SPEED"};
    const std::array<std::string_view, time_button_count> ids{cards.pause, cards.step, cards.speed};
    const bool started = ui_actions(frame.input()).point.started;
    std::array<bool, time_button_count> lit{};
    TimeButton pressed = TimeButton::none;
    for (std::size_t i = 0; i < time_button_count; ++i) {
        frame.explain(rects[i], ids[i]);
        const WidgetId id = frame.id(names[i], ids[i]);
        lit[i] = frame.hovered(rects[i], id);
        if (lit[i] && started) {
            frame.activate(id);
            pressed = static_cast<TimeButton>(i);
        }
    }
    apply(pressed, time);
    if (Runtime *runtime = frame.runtime())
        for (std::size_t i = 0; i < time_button_count; ++i)
            draw_time_button(*runtime, frame.theme(), rects[i], static_cast<TimeButton>(i), time,
                             frame.scale(), lit[i]);
    return pressed;
}

} // namespace kinetra::ui
