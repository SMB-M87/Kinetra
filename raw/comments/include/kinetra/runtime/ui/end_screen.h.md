# Comments of include/kinetra/runtime/ui/end_screen.h

Raw material, not published: the comments removed from `include/kinetra/runtime/ui/end_screen.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The end screen of the UI kit (SMB-M87/Kinetra-Lab#476): a card centered over the frozen
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 3

````cpp
// picture that says how a run ended (a title, a line under it, an optional badge such as NEW
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 4

````cpp
// RECORD), shows its sections (figures, a graph of one series, lines of notes) and offers one
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 5

````cpp
// action to go on. One description and one immediate-mode call, as the other widgets
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 6

````cpp
// (runtime/ui/widgets.h); what lasts between frames is the caller's EndScreenState. The
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 7

````cpp
// application fills the description, with its own words and numbers: a game's round over or a
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 8

````cpp
// simulation's end report.
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 20

````cpp
/// Whether a figure's comparison is good or bad news: it colors the comparison line.
````

Before: `enum class Trend {`

## Line 22

````cpp
/// Shown in the dim color.
````

Before: `none,`

## Line 24

````cpp
/// Shown in the theme's `on` color.
````

Before: `better,`

## Line 26

````cpp
/// Shown in the theme's `danger` color.
````

Before: `worse,`

## Line 30

````cpp
/// One figure: a label over a value, and an optional comparison line under it, such as
````

Before: `struct EndFigure {`

## Line 31

````cpp
/// `best 1:42`.
````

Before: `struct EndFigure {`

## Line 34

````cpp
/// Already formatted by the caller, units included.
````

Before: `std::string value;`

## Line 36

````cpp
/// Empty for none.
````

Before: `std::string comparison;`

## Line 41

````cpp
/// A row of figures: side by side, at most `columns` of them, and two by two when the card is
````

Before: `struct EndFigures {`

## Line 42

````cpp
/// narrow (EndScreen::narrow_width).
````

Before: `struct EndFigures {`

## Line 48

````cpp
/// A graph of one series: `label` above a line through `samples`, evenly spaced from left to
````

Before: `struct EndSeries {`

## Line 49

````cpp
/// right, with `low` at the bottom and `high` at the top (samples outside are clamped). Fewer
````

Before: `struct EndSeries {`

## Line 50

````cpp
/// than two samples draw no line; `high` not above `low` draws every sample at the bottom.
````

Before: `struct EndSeries {`

## Line 58

````cpp
/// Lines of notes in the small role and the dim color, each wrapped to the card's width.
````

Before: `struct EndNotes {`

## Line 63

````cpp
/// One section of the card, drawn in the order of EndScreen::sections.
````

Before: `using EndSection = std::variant<EndFigures, EndSeries, EndNotes>;`

## Line 66

````cpp
/// What an end screen shows. Every text is the caller's: the component adds no word of its own.
````

Before: `struct EndScreen {`

## Line 68

````cpp
/// In the title role, at the card's top left.
````

Before: `std::string title;`

## Line 70

````cpp
/// A line under the title, wrapped; empty for none.
````

Before: `std::string subtitle;`

## Line 72

````cpp
/// A tag at the title row's right in the accent color, such as `NEW RECORD`; empty for none.
````

Before: `std::string badge;`

## Line 75

````cpp
/// The label of the action's button, centered at the bottom.
````

Before: `std::string action;`

## Line 77

````cpp
/// A line under the button saying how to take the action, such as `Space, Enter or click`;
````

Before: `std::string hint;`

## Line 78

````cpp
/// empty for none.
````

Before: `std::string hint;`

## Line 80

````cpp
/// The explain card of the whole screen, registered with the card's rectangle and its parts.
````

Before: `std::string card;`

## Line 82

````cpp
/// The widest the card grows, in panel pixels (times the frame's scale).
````

Before: `float max_width{560};`

## Line 84

````cpp
/// Below this card width in logical screen pixels, figures stand two by two.
````

Before: `float narrow_width{480};`

## Line 86

````cpp
/// How much the picture behind the card darkens over the whole area: the alpha of a black
````

Before: `float backdrop{0.55f};`

## Line 87

````cpp
/// fill, 0 for none. 0.55 leaves the picture at about 45 % of its brightness.
````

Before: `float backdrop{0.55f};`

## Line 91

````cpp
/// What an end screen keeps from frame to frame; the caller owns it. Make a new one (or call
````

Before: `struct EndScreenState {`

## Line 92

````cpp
/// reset()) when the screen shows, and advance() it by each frame's real seconds.
````

Before: `struct EndScreenState {`

## Line 94

````cpp
/// Seconds after the screen shows during which no input takes the action, so a player who
````

Before: `double lock{0.5};`

## Line 95

````cpp
/// ended the run with a key or button down does not skip the screen unseen.
````

Before: `double lock{0.5};`

## Line 97

````cpp
/// Seconds over which the screen fades in from transparent; 0 shows it at once (calm mode).
````

Before: `double fade{0.25};`

## Line 99

````cpp
/// Real seconds since the screen showed.
````

Before: `double shown{0};`

## Line 101

````cpp
/// The fingers that touched the screen during the lock, by Finger::id, until they lift: their
````

Before: `std::vector<std::int64_t> locked_fingers{};`

## Line 102

````cpp
/// tap is not a fresh press. end_screen() keeps it.
````

Before: `std::vector<std::int64_t> locked_fingers{};`

## Line 105

````cpp
/// Adds `real_seconds` to `shown`; a negative or non-finite amount adds nothing.
````

Before: `void advance(double real_seconds);`

## Line 107

````cpp
/// Starts the screen over: `shown` back to zero, no finger remembered.
````

Before: `void reset() {`

## Line 112

````cpp
/// Whether the lock is over: input can take the action.
````

Before: `bool unlocked() const { return shown >= lock; }`

## Line 114

````cpp
/// The screen's opacity, 0 to 1: `shown / fade`, 1 without a fade.
````

Before: `float opacity() const;`

## Line 118

````cpp
/// Where end_screen() draws each part of `screen` in `area` at the frame's scale, in logical
````

Before: `struct EndScreenLayout {`

## Line 119

````cpp
/// screen pixels. The card is centered in `area`, as wide as max_width allows within it and as
````

Before: `struct EndScreenLayout {`

## Line 120

````cpp
/// high as its content, never larger than `area`; parts that do not fit are clipped away at the
````

Before: `struct EndScreenLayout {`

## Line 121

````cpp
/// bottom of the card's content, the action always kept.
````

Before: `struct EndScreenLayout {`

## Line 125

````cpp
/// Empty without a badge.
````

Before: `Rect badge;`

## Line 127

````cpp
/// Empty without a subtitle.
````

Before: `Rect subtitle;`

## Line 129

````cpp
/// One per section, in order; a section that did not fit has zero height.
````

Before: `std::vector<Rect> sections;`

## Line 132

````cpp
/// Zero height without a hint, or when the card is too short for it.
````

Before: `Rect hint;`

## Line 134

````cpp
/// Columns the figures stand in: their `columns`, or at most two when the card is narrow.
````

Before: `std::size_t figure_columns{};`

## Line 138

````cpp
/// The layout end_screen() uses for `screen` in `area`: tests and capture tools find the parts
````

Before: `EndScreenLayout end_screen_layout(const Frame &frame, Rect area, const EndScreen &screen);`

## Line 139

````cpp
/// here.
````

Before: `EndScreenLayout end_screen_layout(const Frame &frame, Rect area, const EndScreen &screen);`

## Line 142

````cpp
/// Draws `screen` over `area` (the backdrop darkening all of it, the card centered) faded in by
````

Before: `bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state);`

## Line 143

````cpp
/// `state`, registers its card, and returns true on the frame the action is taken: once the lock
````

Before: `bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state);`

## Line 144

````cpp
/// is over, a fresh press of the confirm keys (Space, Enter, a controller's A), a press on the
````

Before: `bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state);`

## Line 145

````cpp
/// action's button, or a click or tap anywhere in `area` that no other widget holds. A key, button
````

Before: `bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state);`

## Line 146

````cpp
/// or finger already down when the lock ends counts only when pressed again. Escape and every
````

Before: `bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state);`

## Line 147

````cpp
/// other key stay the caller's.
````

Before: `bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state);`

## Line 148

````cpp
///
````

Before: `bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state);`

## Line 149

````cpp
/// A press in `area` is the end screen's against every widget called after it, also during the
````

Before: `bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state);`

## Line 150

````cpp
/// lock, but not against one called before it. So while the screen shows, the caller calls none
````

Before: `bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state);`

## Line 151

````cpp
/// of its own widgets inside `area` before it: a HUD button or toolbar under the backdrop would
````

Before: `bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state);`

## Line 152

````cpp
/// take the click first and act on the frozen run. An overlay that stays usable over the screen,
````

Before: `bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state);`

## Line 153

````cpp
/// such as the cards' panel, covers its rectangle with Frame::cover() as usual, and the end
````

Before: `bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state);`

## Line 154

````cpp
/// screen leaves a press there to it.
````

Before: `bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state);`

## Line 157

````cpp
// namespace kinetra::ui
````
