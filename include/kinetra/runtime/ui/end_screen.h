#pragma once
// The end screen of the UI kit (SMB-M87/Kinetra-Lab#476): a card centered over the frozen
// picture that says how a run ended (a title, a line under it, an optional badge such as NEW
// RECORD), shows its sections (figures, a graph of one series, lines of notes) and offers one
// action to go on. One description and one immediate-mode call, as the other widgets
// (runtime/ui/widgets.h); what lasts between frames is the caller's EndScreenState. The
// application fills the description, with its own words and numbers: a game's round over or a
// simulation's end report.

#include <kinetra/runtime/ui/frame.h>

#include <cstddef>
#include <cstdint>
#include <string>
#include <variant>
#include <vector>

namespace kinetra::ui {

/// Whether a figure's comparison is good or bad news: it colors the comparison line.
enum class Trend {
    /// Shown in the dim color.
    none,
    /// Shown in the theme's `on` color.
    better,
    /// Shown in the theme's `danger` color.
    worse,
};

/// One figure: a label over a value, and an optional comparison line under it, such as
/// `best 1:42`.
struct EndFigure {
    std::string label;
    /// Already formatted by the caller, units included.
    std::string value;
    /// Empty for none.
    std::string comparison;
    Trend trend{Trend::none};
};

/// A row of figures: side by side, at most `columns` of them, and two by two when the card is
/// narrow (EndScreen::narrow_width).
struct EndFigures {
    std::vector<EndFigure> figures;
    std::size_t columns{4};
};

/// A graph of one series: `label` above a line through `samples`, evenly spaced from left to
/// right, with `low` at the bottom and `high` at the top (samples outside are clamped). Fewer
/// than two samples draw no line; `high` not above `low` draws every sample at the bottom.
struct EndSeries {
    std::string label;
    std::vector<float> samples;
    float low{0};
    float high{1};
};

/// Lines of notes in the small role and the dim color, each wrapped to the card's width.
struct EndNotes {
    std::vector<std::string> lines;
};

/// One section of the card, drawn in the order of EndScreen::sections.
using EndSection = std::variant<EndFigures, EndSeries, EndNotes>;

/// What an end screen shows. Every text is the caller's: the component adds no word of its own.
struct EndScreen {
    /// In the title role, at the card's top left.
    std::string title;
    /// A line under the title, wrapped; empty for none.
    std::string subtitle;
    /// A tag at the title row's right in the accent color, such as `NEW RECORD`; empty for none.
    std::string badge;
    std::vector<EndSection> sections;
    /// The label of the action's button, centered at the bottom.
    std::string action;
    /// A line under the button saying how to take the action, such as `Space, Enter or click`;
    /// empty for none.
    std::string hint;
    /// The explain card of the whole screen, registered with the card's rectangle and its parts.
    std::string card;
    /// The widest the card grows, in panel pixels (times the frame's scale).
    float max_width{560};
    /// Below this card width in logical screen pixels, figures stand two by two.
    float narrow_width{480};
    /// How much the picture behind the card darkens over the whole area: the alpha of a black
    /// fill, 0 for none. 0.55 leaves the picture at about 45 % of its brightness.
    float backdrop{0.55f};
};

/// What an end screen keeps from frame to frame; the caller owns it. Make a new one (or call
/// reset()) when the screen shows, and advance() it by each frame's real seconds.
struct EndScreenState {
    /// Seconds after the screen shows during which no input takes the action, so a player who
    /// ended the run with a key or button down does not skip the screen unseen.
    double lock{0.5};
    /// Seconds over which the screen fades in from transparent; 0 shows it at once (calm mode).
    double fade{0.25};
    /// Real seconds since the screen showed.
    double shown{0};
    /// The fingers that touched the screen during the lock, by Finger::id, until they lift: their
    /// tap is not a fresh press. end_screen() keeps it.
    std::vector<std::int64_t> locked_fingers{};

    /// Adds `real_seconds` to `shown`; a negative or non-finite amount adds nothing.
    void advance(double real_seconds);
    /// Starts the screen over: `shown` back to zero, no finger remembered.
    void reset() {
        shown = 0;
        locked_fingers.clear();
    }
    /// Whether the lock is over: input can take the action.
    bool unlocked() const { return shown >= lock; }
    /// The screen's opacity, 0 to 1: `shown / fade`, 1 without a fade.
    float opacity() const;
};

/// Where end_screen() draws each part of `screen` in `area` at the frame's scale, in logical
/// screen pixels. The card is centered in `area`, as wide as max_width allows within it and as
/// high as its content, never larger than `area`; parts that do not fit are clipped away at the
/// bottom of the card's content, the action always kept.
struct EndScreenLayout {
    Rect card;
    Rect title;
    /// Empty without a badge.
    Rect badge;
    /// Empty without a subtitle.
    Rect subtitle;
    /// One per section, in order; a section that did not fit has zero height.
    std::vector<Rect> sections;
    Rect action;
    /// Zero height without a hint, or when the card is too short for it.
    Rect hint;
    /// Columns the figures stand in: their `columns`, or at most two when the card is narrow.
    std::size_t figure_columns{};
};

/// The layout end_screen() uses for `screen` in `area`: tests and capture tools find the parts
/// here.
EndScreenLayout end_screen_layout(const Frame &frame, Rect area, const EndScreen &screen);

/// Draws `screen` over `area` (the backdrop darkening all of it, the card centered) faded in by
/// `state`, registers its card, and returns true on the frame the action is taken: once the lock
/// is over, a fresh press of the confirm keys (Space, Enter, a controller's A), a press on the
/// action's button, or a click or tap anywhere in `area` that no other widget holds. A key, button
/// or finger already down when the lock ends counts only when pressed again. Escape and every
/// other key stay the caller's.
///
/// A press in `area` is the end screen's against every widget called after it, also during the
/// lock, but not against one called before it. So while the screen shows, the caller calls none
/// of its own widgets inside `area` before it: a HUD button or toolbar under the backdrop would
/// take the click first and act on the frozen run. An overlay that stays usable over the screen,
/// such as the cards' panel, covers its rectangle with Frame::cover() as usual, and the end
/// screen leaves a press there to it.
bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state);

} // namespace kinetra::ui
