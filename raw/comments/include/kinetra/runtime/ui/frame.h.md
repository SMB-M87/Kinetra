# Comments of include/kinetra/runtime/ui/frame.h

Raw material, not published: the comments removed from `include/kinetra/runtime/ui/frame.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// One frame of the UI kit (SMB-M87/Kinetra-Lab#701), the immediate mode it works in: each
````

Before: `#include <kinetra/view/actions.h>`

## Line 3

````cpp
// frame the application makes a Frame from that frame's input and calls the widgets
````

Before: `#include <kinetra/view/actions.h>`

## Line 4

````cpp
// (runtime/ui/widgets.h) in drawing order, `if (ui::button(frame, rect, "RUN", "demo.run"))`.
````

Before: `#include <kinetra/view/actions.h>`

## Line 5

````cpp
// A widget draws itself, answers its input and registers its card in the same call, so it is
````

Before: `#include <kinetra/view/actions.h>`

## Line 6

````cpp
// picked exactly where it is drawn. Widgets keep no state of their own: what lasts from frame
````

Before: `#include <kinetra/view/actions.h>`

## Line 7

````cpp
// to frame is the caller's, in FrameState and in small values such as a list's ListState.
````

Before: `#include <kinetra/view/actions.h>`

## Line 8

````cpp
//
````

Before: `#include <kinetra/view/actions.h>`

## Line 9

````cpp
// A Frame without a Runtime draws nothing and still answers input and registers cards, so
````

Before: `#include <kinetra/view/actions.h>`

## Line 10

````cpp
// tests drive widgets with a SyntheticInput and no window.
````

Before: `#include <kinetra/view/actions.h>`

## Line 30

````cpp
/// Names one widget across frames. Frame::id() makes one from what the caller passes the
````

Before: `using WidgetId = std::uint64_t;`

## Line 31

````cpp
/// widget; zero names none.
````

Before: `using WidgetId = std::uint64_t;`

## Line 34

````cpp
/// What lasts from one frame to the next: the widget the left button went down on, which
````

Before: `struct FrameState {`

## Line 35

````cpp
/// keeps the pointer while the button is held (a slider being dragged). Keep one per screen
````

Before: `struct FrameState {`

## Line 36

````cpp
/// of widgets and pass it to every Frame. Starts with no widget.
````

Before: `struct FrameState {`

## Line 41

````cpp
/// One frame's input, look and scale, and what its widgets registered. Make one per frame,
````

Before: `class Frame {`

## Line 42

````cpp
/// call the widgets, then read explained(). Holds references to its arguments: they must
````

Before: `class Frame {`

## Line 43

````cpp
/// outlive it.
````

Before: `class Frame {`

## Line 46

````cpp
/// `scale` is screen pixels per panel pixel, which every theme metric and text size is
````

Before: `Frame(const Input &input, const Theme &theme, float scale, FrameState &state, Runtime *runtime = nullptr)`

## Line 47

````cpp
/// multiplied by; rectangles passed to widgets are logical screen pixels already. Without
````

Before: `Frame(const Input &input, const Theme &theme, float scale, FrameState &state, Runtime *runtime = nullptr)`

## Line 48

````cpp
/// `runtime`, widgets draw nothing. A left button that is up, or that went down since the
````

Before: `Frame(const Input &input, const Theme &theme, float scale, FrameState &state, Runtime *runtime = nullptr)`

## Line 49

````cpp
/// previous frame, releases the active widget: a new press always starts a new hold, also
````

Before: `Frame(const Input &input, const Theme &theme, float scale, FrameState &state, Runtime *runtime = nullptr)`

## Line 50

````cpp
/// when the release of the previous one fell in the same poll.
````

Before: `Frame(const Input &input, const Theme &theme, float scale, FrameState &state, Runtime *runtime = nullptr)`

## Line 63

````cpp
/// Where widgets draw; null when they draw nothing.
````

Before: `Runtime *runtime() const { return runtime_; }`

## Line 66

````cpp
/// The id of a widget shown with `label` and `card`. Widgets that share both get ids by
````

Before: `WidgetId id(std::string_view label, std::string_view card) {`

## Line 67

````cpp
/// the order of their calls this frame, so each keeps its own id while that order stays.
````

Before: `WidgetId id(std::string_view label, std::string_view card) {`

## Line 69

````cpp
// FNV-1a
````

Before: `const auto mix = [&hash](std::string_view text) {`

## Line 73

````cpp
// Ends the field: ("a", "b") is not ("ab", "").
````

Before: `};`

## Line 89

````cpp
/// The widget holding the pointer, zero for none.
````

Before: `WidgetId active() const { return state_.active; }`

## Line 91

````cpp
/// Gives the pointer to `widget` until the left button goes up.
````

Before: `void activate(WidgetId widget) { state_.active = widget; }`

## Line 93

````cpp
/// Whether the pointer lies in `rect`, outside the covered rectangle, and no other widget
````

Before: `bool hovered(Rect rect, WidgetId widget) const {`

## Line 94

````cpp
/// holds it: the look under the pointer, and where a press acts.
````

Before: `bool hovered(Rect rect, WidgetId widget) const {`

## Line 100

````cpp
/// Keeps the widgets called after this from taking the pointer inside `rect`, until the next
````

Before: `void cover(Rect rect) { covered_ = rect; }`

## Line 101

````cpp
/// cover(); an empty `rect` covers nothing. For an overlay drawn late in the frame over the
````

Before: `void cover(Rect rect) { covered_ = rect; }`

## Line 102

````cpp
/// widgets, such as the cards' panel (runtime/ui/cards.h): cover its place of last frame
````

Before: `void cover(Rect rect) { covered_ = rect; }`

## Line 103

````cpp
/// first thing, and the overlay uncovers it before its own controls.
````

Before: `void cover(Rect rect) { covered_ = rect; }`

## Line 105

````cpp
/// Whether `point` lies in the covered rectangle: for a widget that picks by a finger's
````

Before: `bool covered(Vec2 point) const { return covered_.contains(point); }`

## Line 106

````cpp
/// position rather than the pointer, as hovered() does for the pointer.
````

Before: `bool covered(Vec2 point) const { return covered_.contains(point); }`

## Line 109

````cpp
/// Records that `rect` shows what `card` explains; every widget calls this.
````

Before: `void explain(Rect rect, std::string_view card) { explained_.add(rect, card); }`

## Line 111

````cpp
/// Records a world object for `card`; see ExplainRegistry::add_world(). Applications call
````

Before: `void explain_world(std::span<const Vec2> core, float radius, std::string_view card) {`

## Line 112

````cpp
/// ui::explain() of runtime/ui/explain_mode.h, which takes the object's shape.
````

Before: `void explain_world(std::span<const Vec2> core, float radius, std::string_view card) {`

## Line 116

````cpp
/// What this frame's widgets registered, in drawing order.
````

Before: `const ExplainRegistry &explained() const { return explained_; }`

## Line 127

````cpp
/// Hashes of (label, card) used this frame, with how often each came again.
````

Before: `std::vector<std::pair<std::uint64_t, std::uint64_t>> seen_;`

## Line 131

````cpp
// namespace kinetra::ui
````
