#pragma once
// The tour and the `?` button of the UI kit (SMB-M87/Kinetra-Lab#701). A lab's tour is a
// sequence of TourStep (view/ui/explain.h): each step outlines the element that registered its
// card this frame and shows that card with Back, Next and Skip. It shows once per run, at the
// first start of a lab, until SMB-M87/Kinetra-Lab#475 can remember it; the `?` button brings it
// back and turns explain mode over (runtime/ui/explain_mode.h). Presentation only: a step's
// on_enter changes view state, never the simulation.
//
// A frame calls, in this order: its widgets and world objects (help_button() among them), then
// tour(), then explain_mode(). The tour reads the registry of what the frame drew to find each
// step's target, so it comes after everything it may point at.
#include <kinetra/runtime/ui/explain_mode.h>
#include <kinetra/runtime/ui/frame.h>
#include <kinetra/view/camera.h>
#include <kinetra/view/ui/explain.h>

#include <cstddef>
#include <limits>
#include <span>
#include <string_view>

namespace kinetra::ui {

/// TourState::entered before the tour has entered any step.
inline constexpr std::size_t tour_not_entered = std::numeric_limits<std::size_t>::max();

/// What lasts of a tour from frame to frame; the caller keeps one per lab. A new one runs from
/// the first step: the tour shows at the first start of a lab.
struct TourState {
    /// Whether the tour is shown; Skip and Next on the last step end it.
    bool running{true};
    /// The step shown.
    std::size_t step{};
    /// The step whose on_enter was called last; tour_not_entered when none since the start.
    std::size_t entered{tour_not_entered};
    /// Where tour() drew its card last frame, buttons included; empty while it shows nothing.
    /// Widgets drawn before the tour read it through beside_tour().
    Rect card{};
};

/// What a press in the tour did this frame.
enum class TourAction {
    none,
    back,
    next,
    /// Next on the last step: the tour ends.
    finish,
    skip,
};

/// Where tour() draws and picks this frame; tests and capture tools click its buttons here.
struct TourLayout {
    /// The card, buttons included; empty (zero size) when the tour shows nothing.
    Rect card{};
    /// The outline around the step's target; empty when no element registered its card.
    Rect target{};
    /// Empty on the first step, which has no Back.
    Rect back{};
    Rect next{};
    Rect skip{};
};

/// `input` for the world drawn before the tour: without the presses, button
/// holds and wheel while the pointer lies on the card the tour drew last frame (`state.card`),
/// unchanged otherwise.
Input beside_tour(const TourState &state, Input input);

/// Starts `state` again from the first step.
void restart_tour(TourState &state);

/// The screen rectangle of the first element in `frame`'s registry with card id `card`: a
/// widget's rectangle, or a world object's bounds where `camera` shows it. Empty for none.
Rect explained_rect(const Frame &frame, std::string_view card, const Camera2D &camera);

/// Where tour() would draw this frame; call it before tour(), which may move to another step
/// and registers its own card. The card is explain_card_width wide, to the right of its target
/// and level with its top where it fits, else to its left, else below it, else above it, else
/// at the bottom of `camera.viewport`; it is kept inside the viewport.
TourLayout tour_layout(const Frame &frame, std::span<const TourStep> steps, const TourState &state,
                       const CardCatalog &catalog, const Camera2D &camera);

/// The tour for one frame; call it after every widget and world object, before explain_mode().
/// While `state.running`, enters the shown step (calling its on_enter once per entry: on the
/// press that moves to it, so its view changes are in place for the next frame, or here on the
/// first frame of the tour and after restart_tour()), outlines
/// its target, draws its card with Back (not on the first step), Next (DONE on the last) and
/// Skip, and acts on a press of one of them. The card's title comes from `catalog`, or is the
/// card id when the catalog has no such card. Its buttons register the step's card. A tour
/// with no steps, or past its last, stops running.
///
/// Like every widget, the tour sees the frame's press after the widgets drawn before it, which
/// would take a press meant for its buttons. So a frame starts with `frame.cover(state.card)`,
/// the card the tour drew last frame, which keeps those widgets from the pointer there, and
/// hands the world the input of beside_tour(). The tour uncovers (`frame.cover({})`) before its
/// buttons, and stores the card it drew in `state.card`.
TourAction tour(Frame &frame, std::span<const TourStep> steps, TourState &state, const CardCatalog &catalog,
                const Camera2D &camera);

/// The `?` button over `rect`: the help icon, lit while the pointer is over it or explain mode
/// is on. A press turns explain mode over; turning it on also starts `tour` again from its
/// first step, and turning it off ends the tour. Returns true on the frame of the press.
/// Goes with the tour (SMB-M87/Kinetra-Lab#938, step 3); new code calls the help_button() of
/// explain_mode.h, without a tour.
bool help_button(Frame &frame, Rect rect, ExplainModeState &explain, TourState &tour, std::string_view card);

} // namespace kinetra::ui
