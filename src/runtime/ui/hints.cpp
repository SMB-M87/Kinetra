#include <kinetra/runtime/ui/hints.h>

#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/actions.h>

#include <algorithm>

namespace kinetra::ui {

bool hint_gone(const HintState &state, std::string_view id) {
    return std::find(state.gone.begin(), state.gone.end(), id) != state.gone.end();
}

const Hint *current_hint(std::span<const Hint> hints, const HintState &state) {
    for (const Hint &hint : hints)
        if (!hint_gone(state, hint.id))
            return &hint;
    return nullptr;
}

Rect hint_close_rect(Rect rect) {
    const float side = std::min(rect.size.x, rect.size.y);
    return {{rect.right() - side, rect.top()}, {side, side}};
}

const Hint *hints(Frame &frame, Rect rect, std::span<const Hint> hints, HintState &state, InputDevice device,
                  std::string_view card) {
    for (const Hint &hint : hints)
        if (!hint_gone(state, hint.id) && hint.done && hint.done())
            state.gone.push_back(hint.id);
    const Hint *shown = current_hint(hints, state);
    if (!shown)
        return nullptr;

    frame.explain(rect, card);
    const Rect close = hint_close_rect(rect);
    frame.explain(close, card);
    const WidgetId id = frame.id("close hint", card);
    const bool lit = frame.hovered(close, id);
    const bool dismissed = lit && ui_actions(frame.input()).point.started;
    if (dismissed)
        frame.activate(id);

    if (Runtime *runtime = frame.runtime()) {
        const Theme &theme = frame.theme();
        const float scale = frame.scale();
        draw_frame(*runtime, rect, panel_frame(theme), scale);
        // One line, cut where the close button begins: the first line of the text wrapped to the
        // room left of it.
        const float padding = theme.metrics.padding * scale;
        const float room = std::max(0.f, (close.left() - rect.left() - 2 * padding) / scale);
        const std::vector<std::string> lines =
            wrap_text(theme, TextRole::body, hint_text(*shown, device), room);
        const std::string text = lines.empty() ? std::string() : lines.front();
        const float height = text_height(theme, TextRole::body) * scale;
        draw_text(*runtime, theme, TextRole::body, text,
                  {rect.left() + padding, rect.center().y - height / 2}, scale);
        const Vec2 icon{5 * scale, 7 * scale};
        draw_icon(*runtime, theme, Icon::close, close.center() - icon * 0.5f, scale,
                  lit ? theme.colors.bright : theme.colors.text);
    }

    if (dismissed) {
        state.gone.push_back(shown->id);
        // The pointer stays on the close button: the next hint shows from the next frame.
    }
    return shown;
}

} // namespace kinetra::ui
