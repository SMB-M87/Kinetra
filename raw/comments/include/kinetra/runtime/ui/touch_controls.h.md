# Comments of include/kinetra/runtime/ui/touch_controls.h

Raw material, not published: the comments removed from `include/kinetra/runtime/ui/touch_controls.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// On-screen controls for touch: a virtual stick for a direction and a round button for an
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 3

````cpp
// action, drawn by Kinetra in the theme's style, the same in every application. An
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 4

````cpp
// application only says which of its actions it shows and in which bottom corner
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 5

````cpp
// (TouchControl); TouchControls reads them with the rest of its actions and draws them while
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 6

````cpp
// touch is the last device used (Actions::device), so keyboard and mouse players never see
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 7

````cpp
// them.
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 8

````cpp
//
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 9

````cpp
// A finger that goes down on a shown control belongs to it until it lifts: the controls take
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 10

````cpp
// it out of the Input that read_actions() sees, so a stick never pans the view, never taps and
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 11

````cpp
// never pinches. Two sticks held by two fingers at once (move and aim) each read their own
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 12

````cpp
// finger. Kinetra's own overlays read the window's Input and see every finger; the controls
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 13

````cpp
// sit in the bottom corners, clear of the toolbar.
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 14

````cpp
//
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 15

````cpp
// Headless: TouchControls::read() is a function of the frame's Input, the frame before's
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 16

````cpp
// Actions and the fingers each control holds, so a SyntheticInput drives every test without
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 17

````cpp
// a window. Only draw() needs a Runtime.
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 36

````cpp
/// The two kinds of on-screen control.
````

Before: `enum class TouchControlKind {`

## Line 38

````cpp
/// A virtual stick: its direction is where the finger is from the stick's middle.
````

Before: `stick,`

## Line 40

````cpp
/// A button: held while its finger is down.
````

Before: `button,`

## Line 44

````cpp
/// The bottom corner a control sits in. The first control of a corner sits in the corner; each
````

Before: `enum class TouchCorner { bottom_left, bottom_right };`

## Line 45

````cpp
/// further one sits above the one before.
````

Before: `enum class TouchCorner { bottom_left, bottom_right };`

## Line 48

````cpp
/// Sizes and feel of the controls, in panel pixels (times touch_scale()).
````

Before: `struct TouchStyle {`

## Line 50

````cpp
/// Radius of a stick's ring; draw_touch_controls() draws its knob 0.45 of it.
````

Before: `float stick_radius{48};`

## Line 52

````cpp
/// Radius of a button.
````

Before: `float button_radius{26};`

## Line 54

````cpp
/// Space from the window's edges, and between two controls of one corner.
````

Before: `float margin{24};`

## Line 57

````cpp
/// A finger that goes down within this many radii of a control's middle takes it: a little
````

Before: `float reach{1.25f};`

## Line 58

````cpp
/// more than the drawn control, as fingers are wide.
````

Before: `float reach{1.25f};`

## Line 60

````cpp
/// Part of a stick's radius around its middle that reads as no direction.
````

Before: `float dead_zone{0.15f};`

## Line 64

````cpp
/// Screen pixels per panel pixel of the controls in a window of `viewport` logical pixels: 1
````

Before: `inline float touch_scale(Vec2 viewport) {`

## Line 65

````cpp
/// for a window 400 pixels on its short side, between 0.6 and 1.5.
````

Before: `inline float touch_scale(Vec2 viewport) {`

## Line 70

````cpp
/// One control as it is this frame: where it is, what its finger does, and what draw() needs.
````

Before: `struct TouchControlState {`

## Line 74

````cpp
/// Its middle and radius in logical window pixels (Y down).
````

Before: `Vec2 center{};`

## Line 77

````cpp
/// The finger that holds it; none while no finger does.
````

Before: `std::optional<std::int64_t> finger{};`

## Line 79

````cpp
/// A stick's knob: its offset from the middle in logical window pixels (Y down), at most
````

Before: `Vec2 knob{};`

## Line 80

````cpp
/// the radius; zero for a button and for a stick without a finger.
````

Before: `Vec2 knob{};`

## Line 82

````cpp
/// A stick's direction, each axis in [-1, 1] and its length at most 1, Y up: zero within
````

Before: `Vec2 direction{};`

## Line 83

````cpp
/// the dead zone and without a finger, then growing from zero at the dead zone's edge to
````

Before: `Vec2 direction{};`

## Line 84

````cpp
/// one at the ring.
````

Before: `Vec2 direction{};`

## Line 86

````cpp
/// A button: held while its finger is down. A stick: held while it points (direction not
````

Before: `bool held{}, started{};`

## Line 87

````cpp
/// zero). Started in the frame it becomes held.
````

Before: `bool held{}, started{};`

## Line 91

````cpp
/// Draws `controls` in `theme`'s control style, `scale` screen pixels per panel pixel: a stick
````

Before: `void draw_touch_controls(Runtime &runtime, const Theme &theme, std::span<const TouchControlState> controls,`

## Line 92

````cpp
/// as a ring with its knob, a button with its label. Round in a theme with rounded corners,
````

Before: `void draw_touch_controls(Runtime &runtime, const Theme &theme, std::span<const TouchControlState> controls,`

## Line 93

````cpp
/// square in one without (a pixel theme). A held control is lit.
````

Before: `void draw_touch_controls(Runtime &runtime, const Theme &theme, std::span<const TouchControlState> controls,`

## Line 97

````cpp
/// One on-screen control an application shows, for its actions `A`.
````

Before: `template <typename A = NoAction>`

## Line 103

````cpp
/// A stick without an action is movement: it adds to Actions::move. A stick with an action
````

Before: `std::optional<A> action{};`

## Line 104

````cpp
/// holds that action while it points and sets the action's Actions::stick (an aim stick
````

Before: `std::optional<A> action{};`

## Line 105

````cpp
/// that fires while held). A button holds its action while its finger is down; a button
````

Before: `std::optional<A> action{};`

## Line 106

````cpp
/// without an action does nothing.
````

Before: `std::optional<A> action{};`

## Line 108

````cpp
/// Drawn on a button, and over a stick.
````

Before: `std::string label{};`

## Line 112

````cpp
/// A stick for movement (Actions::move) in `corner`.
````

Before: `template <typename A = NoAction>`

## Line 119

````cpp
/// A stick that holds `action` while it points and sets its Actions::stick.
````

Before: `template <typename A>`

## Line 127

````cpp
/// A button that holds `action` while its finger is down.
````

Before: `template <typename A>`

## Line 134

````cpp
/// The on-screen controls of one application: read them each frame in place of read_actions(),
````

Before: `template <typename A = NoAction>`

## Line 135

````cpp
/// draw them after the scene. Keeps which finger holds which control from frame to frame.
````

Before: `template <typename A = NoAction>`

## Line 149

````cpp
/// The actions of the frame `input` in a window of `viewport` logical pixels, as
````

Before: `Actions<A> read(const Input &input, const Bindings<A> &bindings, const Actions<A> &previous,`

## Line 150

````cpp
/// read_actions(input, bindings, previous) reads them, with the controls added. While the
````

Before: `Actions<A> read(const Input &input, const Bindings<A> &bindings, const Actions<A> &previous,`

## Line 151

````cpp
/// controls are shown (the frame before's device was touch), a finger that goes down on one
````

Before: `Actions<A> read(const Input &input, const Bindings<A> &bindings, const Actions<A> &previous,`

## Line 152

````cpp
/// takes it until it lifts or the window loses focus; read_actions() never sees that finger,
````

Before: `Actions<A> read(const Input &input, const Bindings<A> &bindings, const Actions<A> &previous,`

## Line 153

````cpp
/// and the other fingers read as if it were not there: a tap beside a held stick is a tap.
````

Before: `Actions<A> read(const Input &input, const Bindings<A> &bindings, const Actions<A> &previous,`

## Line 154

````cpp
/// A movement stick adds to Actions::move (each axis then clamped to [-1, 1]); an action's
````

Before: `Actions<A> read(const Input &input, const Bindings<A> &bindings, const Actions<A> &previous,`

## Line 155

````cpp
/// stick or button holds and starts the action, as its keys do. A held control's finger
````

Before: `Actions<A> read(const Input &input, const Bindings<A> &bindings, const Actions<A> &previous,`

## Line 156

````cpp
/// that goes down, moves or lifts makes the device touch. A control keeps its finger while
````

Before: `Actions<A> read(const Input &input, const Bindings<A> &bindings, const Actions<A> &previous,`

## Line 157

````cpp
/// a key or the mouse hides the controls: a stick held still goes on moving or firing
````

Before: `Actions<A> read(const Input &input, const Bindings<A> &bindings, const Actions<A> &previous,`

## Line 158

````cpp
/// until its finger lifts.
````

Before: `Actions<A> read(const Input &input, const Bindings<A> &bindings, const Actions<A> &previous,`

## Line 163

````cpp
// A finger gone without lifting (focus lost) frees its control.
````

Before: `for (TouchControlState &state : states_)`

## Line 189

````cpp
// a tap within one frame presses it once
````

Before: `}`

## Line 201

````cpp
/// Whether the controls are shown this frame: touch is the device of the last read().
````

Before: `bool shown() const { return shown_; }`

## Line 203

````cpp
/// Each control as the last read() left it, in the order of the constructor.
````

Before: `std::span<const TouchControlState> states() const { return states_; }`

## Line 205

````cpp
/// Whether the finger `id` holds a control.
````

Before: `bool holds(std::int64_t id) const {`

## Line 211

````cpp
/// Draws the controls in `theme` while they are shown (shown()); nothing otherwise.
````

Before: `void draw(Runtime &runtime, const Theme &theme) const {`

## Line 225

````cpp
/// Counts the company of `free`'s fingers among themselves: a finger on a control is no
````

Before: `void alone_among_free(Input &free) {`

## Line 226

````cpp
/// one's company, so a tap beside a held control is a tap. A free finger that shared the
````

Before: `void alone_among_free(Input &free) {`

## Line 227

````cpp
/// screen with another free finger is remembered as shared until it leaves; one that never
````

Before: `void alone_among_free(Input &free) {`

## Line 228

````cpp
/// did gets no company. A finger first seen after the frame it went down keeps its own. Two
````

Before: `void alone_among_free(Input &free) {`

## Line 229

````cpp
/// fingers that were down together are both in some frame, where their event numbers
````

Before: `void alone_among_free(Input &free) {`

## Line 230

````cpp
/// (Finger::went_down, went_up) show it.
````

Before: `void alone_among_free(Input &free) {`

## Line 245

````cpp
// A finger first seen after the frame it went down (read() skipped frames) may have met
````

Before: `for (const Finger &finger : free.fingers)`

## Line 246

````cpp
// free fingers these controls never saw: it keeps the company it has.
````

Before: `for (const Finger &finger : free.fingers)`

## Line 264

````cpp
/// Places every control for a window of `viewport` logical pixels.
````

Before: `void layout(Vec2 viewport) {`

## Line 285

````cpp
/// Gives `finger` the nearest free control within its reach, if any.
````

Before: `void claim(const Finger &finger) {`

## Line 302

````cpp
/// What `finger`, down, does to its control this frame.
````

Before: `void follow(TouchControlState &state, const Finger &finger, bool was_held) const {`

## Line 324

````cpp
/// Adds what `state` reads to `actions`, as `control` says.
````

Before: `static void apply(const TouchControl<A> &control, const TouchControlState &state, Actions<A> &actions) {`

## Line 344

````cpp
/// The free fingers that shared the screen with another free finger, by Finger::went_down.
````

Before: `std::vector<std::uint64_t> shared_;`

## Line 346

````cpp
/// The free fingers of the last read(), by Finger::went_down.
````

Before: `std::vector<std::uint64_t> seen_;`

## Line 352

````cpp
// namespace kinetra::ui
````
