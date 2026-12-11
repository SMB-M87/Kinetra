#include <kinetra/runtime/ui/tour.h>

#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/actions.h>

#include <algorithm>
#include <limits>
#include <string>

namespace kinetra::ui {
namespace {

/// The body the tour's card shows for `step`: its own text, or else the card's body.
std::string step_body(const TourStep &step, const ExplainCard *card) {
    if (!step.text.empty() || !card)
        return step.text;
    return card_body(*card);
}

/// The title the tour's card shows for `step`: the card's title, or else its id.
std::string_view step_title(const TourStep &step, const ExplainCard *card) {
    return card ? std::string_view(card->title) : std::string_view(step.card);
}

/// Whether `rect` covers anything: a target or a card that is there.
bool present(Rect rect) {
    return rect.size.x > 0 && rect.size.y > 0;
}

/// Enters the shown step of `state` once: calls its on_enter unless it is the step entered last.
void enter(std::span<const TourStep> steps, TourState &state) {
    if (!state.running || state.step >= steps.size() || state.entered == state.step)
        return;
    state.entered = state.step;
    if (steps[state.step].on_enter)
        steps[state.step].on_enter();
}

} // namespace

Input beside_tour(const TourState &state, Input input) {
    if (state.running && state.card.contains(input.mouse)) {
        input.clicked = false;
        input.mouse_down = false;
        input.right_clicked = false;
        input.right_mouse_down = false;
        input.wheel = 0;
    }
    return input;
}

void restart_tour(TourState &state) {
    state = TourState{.running = true, .step = 0, .entered = tour_not_entered, .card = {}};
}

Rect explained_rect(const Frame &frame, std::string_view card, const Camera2D &camera) {
    const ExplainRegistry &registry = frame.explained();
    for (const ExplainEntry &entry : registry.entries()) {
        if (entry.card != card)
            continue;
        if (!entry.world)
            return entry.rect;
        constexpr float far = std::numeric_limits<float>::infinity();
        Vec2 low{far, far};
        Vec2 high{-far, -far};
        for (const Vec2 point : registry.core(entry)) {
            const Vec2 screen = camera.world_to_screen(point);
            low = {std::min(low.x, screen.x), std::min(low.y, screen.y)};
            high = {std::max(high.x, screen.x), std::max(high.y, screen.y)};
        }
        if (low.x > high.x)
            return {};
        const float grow = entry.radius * camera.pixels_per_unit;
        return Rect{low - Vec2{grow, grow}, high - low + Vec2{2 * grow, 2 * grow}};
    }
    return {};
}

TourLayout tour_layout(const Frame &frame, std::span<const TourStep> steps, const TourState &state,
                       const CardCatalog &catalog, const Camera2D &camera) {
    if (!state.running || state.step >= steps.size())
        return {};
    const TourStep &step = steps[state.step];
    const ExplainCard *card = catalog.find(step.card);
    const float scale = frame.scale();
    const Metrics &metrics = frame.theme().metrics;
    const float gap = metrics.gap * scale;
    const float padding = metrics.padding * scale;
    const float row = metrics.row_height * scale;
    const Vec2 viewport = camera.viewport;

    TourLayout layout;
    layout.target = explained_rect(frame, step.card, camera);
    const bool has_target = present(layout.target);
    if (has_target)
        layout.target = inset(layout.target, -gap);

    const float width = std::min(explain_card_width * scale, viewport.x);
    const float text = card_height(frame, width, step_title(step, card), step_body(step, card));
    const float height = std::min(text + row + 2 * padding, viewport.y);
    Vec2 corner{(viewport.x - width) / 2, viewport.y - height - gap};
    if (has_target) {
        // Beside the target first, level with its top: a target is often a row of a menu, and the
        // rows a step asks to use lie below it, where a card under the target would hide them.
        corner.y = layout.target.top();
        if (layout.target.right() + gap + width <= viewport.x)
            corner.x = layout.target.right() + gap;
        else if (layout.target.left() - gap - width >= 0)
            corner.x = layout.target.left() - gap - width;
        else {
            corner.x = layout.target.left();
            if (layout.target.bottom() + gap + height <= viewport.y)
                corner.y = layout.target.bottom() + gap;
            else if (layout.target.top() - gap - height >= 0)
                corner.y = layout.target.top() - gap - height;
            else
                corner.y = viewport.y - height - gap;
        }
    }
    corner.x = std::clamp(corner.x, 0.f, std::max(0.f, viewport.x - width));
    corner.y = std::clamp(corner.y, 0.f, std::max(0.f, viewport.y - height));
    layout.card = snapped(Rect{corner, {width, height}});

    // One row of buttons along the card's bottom, inside its padding: Back, Next, then Skip at
    // the right end.
    const float button = std::max(0.f, (width - 2 * padding - 2 * gap) / 3);
    const float top = layout.card.bottom() - padding - row;
    const auto at = [&](int slot) {
        return snapped(Rect{{layout.card.left() + padding + static_cast<float>(slot) * (button + gap), top},
                            {button, row}});
    };
    if (state.step > 0)
        layout.back = at(0);
    layout.next = at(1);
    layout.skip = at(2);
    return layout;
}

TourAction tour(Frame &frame, std::span<const TourStep> steps, TourState &state, const CardCatalog &catalog,
                const Camera2D &camera) {
    if (state.running && state.step >= steps.size())
        state.running = false;
    if (!state.running) {
        state.card = {};
        return TourAction::none;
    }
    enter(steps, state);
    const TourStep &step = steps[state.step];

    const TourLayout layout = tour_layout(frame, steps, state, catalog, camera);
    state.card = layout.card;
    const ExplainCard *card = catalog.find(step.card);
    if (Runtime *runtime = frame.runtime(); runtime && present(layout.target)) {
        const Theme &theme = frame.theme();
        draw_frame(*runtime, layout.target,
                   {.fill = {0, 0, 0, 0},
                    .border = theme.colors.accent,
                    .border_width = 2 * theme.metrics.border_width,
                    .radius = theme.metrics.corner_radius},
                   frame.scale());
    }
    // The text above the row of buttons, so a card cut to the screen never runs under them; the
    // buttons sit on a panel of their own below it.
    const float strip =
        layout.card.bottom() - layout.next.top() + frame.theme().metrics.padding * frame.scale();
    const Rect text{layout.card.corner, {layout.card.size.x, std::max(0.f, layout.card.size.y - strip)}};
    ui::card(frame, text, step_title(step, card), step_body(step, card), step.card);
    panel(frame, {{text.left(), text.bottom()}, {text.size.x, layout.card.bottom() - text.bottom()}}, "",
          step.card);

    frame.cover({});
    const bool last = state.step + 1 == steps.size();
    TourAction action = TourAction::none;
    if (state.step > 0 && button(frame, layout.back, "BACK", step.card))
        action = TourAction::back;
    if (button(frame, layout.next, last ? "DONE" : "NEXT", step.card))
        action = last ? TourAction::finish : TourAction::next;
    if (button(frame, layout.skip, "SKIP", step.card))
        action = TourAction::skip;

    switch (action) {
    case TourAction::none:
        break;
    case TourAction::back:
        --state.step;
        break;
    case TourAction::next:
        ++state.step;
        break;
    case TourAction::finish:
    case TourAction::skip:
        state.running = false;
        break;
    }
    // Entered now, so its view changes are in place when the next frame draws.
    enter(steps, state);
    return action;
}

bool help_button(Frame &frame, Rect rect, ExplainModeState &explain, TourState &tour, std::string_view card) {
    frame.explain(rect, card);
    const WidgetId id = frame.id("?", card);
    const bool lit = frame.hovered(rect, id);
    const bool pressed = lit && ui_actions(frame.input()).point.started;
    if (pressed) {
        frame.activate(id);
        explain.on = !explain.on;
        if (explain.on)
            restart_tour(tour);
        else
            tour.running = false;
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

} // namespace kinetra::ui
