# Comments of include/kinetra/view/actions.h

Raw material, not published: the comments removed from `include/kinetra/view/actions.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Actions: what the user wants this frame, read from the frame's Input through bindings. The
````

Before: `#include <kinetra/simulation/math.h>`

## Line 3

````cpp
// device layer (input.h) says which keys, buttons and fingers are down; this layer says
````

Before: `#include <kinetra/simulation/math.h>`

## Line 4

````cpp
// "confirm", "back" or "move", so a view reads an action and a later device (a gamepad) only
````

Before: `#include <kinetra/simulation/math.h>`

## Line 5

````cpp
// adds bindings. Touch comes in through the gestures of gestures.h: a tap is the pointer
````

Before: `#include <kinetra/simulation/math.h>`

## Line 6

````cpp
// pressed, a one-finger drag pans and a pinch zooms. Headless: read_actions() is a pure
````

Before: `#include <kinetra/simulation/math.h>`

## Line 7

````cpp
// function of one frame's Input, so a SyntheticInput drives every test without a window.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 22

````cpp
/// The actions Kinetra's own overlays read (the launcher, the UI widgets, the settings panel,
````

Before: `enum class UiAction {`

## Line 23

````cpp
/// the debug menu and the help panel). Their bindings are default_ui_bindings(); an
````

Before: `enum class UiAction {`

## Line 24

````cpp
/// application cannot rebind them. `count` is the number of actions, not an action.
````

Before: `enum class UiAction {`

## Line 26

````cpp
///< Enter, Space or a controller's A: choose the selected item, accept a typed value
````

Before: `back,`

## Line 27

````cpp
///< Escape or a controller's B: close, cancel, leave
````

Before: `up,`

## Line 28

````cpp
///< Up arrow, or a controller's pad or stick up: the item above
````

Before: `down,`

## Line 29

````cpp
///< Down arrow, or a controller's pad or stick down: the item below
````

Before: `left,`

## Line 30

````cpp
///< Left arrow, or a controller's pad or stick left: the caret or value to the left
````

Before: `right,`

## Line 31

````cpp
///< Right arrow, or a controller's pad or stick right: the caret or value to the right
````

Before: `menu,`

## Line 32

````cpp
///< M: back to the launcher's menu
````

Before: `help,`

## Line 33

````cpp
///< H: the help panel
````

Before: `settings,`

## Line 34

````cpp
///< Ctrl: the settings panel opens on a tap of it, alone
````

Before: `debug_menu,`

## Line 35

````cpp
///< Ctrl+Shift, in either order: the debug menu
````

Before: `erase,`

## Line 36

````cpp
///< Backspace: erase the character before the caret
````

Before: `count`

## Line 40

````cpp
/// The device kind an action came from. `none` until the first event.
````

Before: `enum class Device { none, keyboard, mouse, touch };`

## Line 43

````cpp
/// An application's own actions: an enum whose last enumerator `count` is the number of
````

Before: `template <typename A>`

## Line 44

````cpp
/// actions. An application without actions of its own uses NoAction.
````

Before: `template <typename A>`

## Line 48

````cpp
/// No application actions: Runtime::actions() and an application with only Kinetra's actions.
````

Before: `enum class NoAction { count };`

## Line 51

````cpp
/// The number of actions of `A`.
````

Before: `template <typename A> inline constexpr std::size_t action_count = static_cast<std::size_t>(A::count);`

## Line 54

````cpp
/// What triggers one button action: any of its key chords or mouse buttons.
````

Before: `struct ButtonBinding {`

## Line 55

````cpp
///
````

Before: `struct ButtonBinding {`

## Line 56

````cpp
/// A chord is one or more keys held together: it starts in the frame its last key goes down
````

Before: `struct ButtonBinding {`

## Line 57

````cpp
/// while the others are down or go down too, and it is held while all of them are. A chord
````

Before: `struct ButtonBinding {`

## Line 58

````cpp
/// of one key is that key. An empty chord never triggers. A chord that names Key::count
````

Before: `struct ButtonBinding {`

## Line 59

````cpp
/// makes read_button() throw std::out_of_range, as Input::down() does.
````

Before: `struct ButtonBinding {`

## Line 65

````cpp
/// Four buttons that make a direction: x is right minus left, y is up minus down (world
````

Before: `struct DirectionBinding {`

## Line 66

````cpp
/// axes, Y up).
````

Before: `struct DirectionBinding {`

## Line 71

````cpp
/// A button action in one frame, with the edge rules of Input: `started` in the frame one of
````

Before: `struct ButtonState {`

## Line 72

````cpp
/// its chords or buttons goes down (a tap within the frame included), `held` while one stays
````

Before: `struct ButtonState {`

## Line 73

````cpp
/// down. Each binding starts it on its own, so a second binding going down while the first is
````

Before: `struct ButtonState {`

## Line 74

````cpp
/// held starts it again: Space while Enter is held starts `confirm` twice, as today's readers
````

Before: `struct ButtonState {`

## Line 75

````cpp
/// of `hit(enter) || hit(space)` do. Losing window focus releases it, as it releases the keys
````

Before: `struct ButtonState {`

## Line 76

````cpp
/// and buttons.
````

Before: `struct ButtonState {`

## Line 81

````cpp
/// The pointer: its position in logical window pixels (Y down), and its button as a
````

Before: `struct PointState {`

## Line 82

````cpp
/// ButtonState. A tap of a finger is the button started and not held, at the tap.
````

Before: `struct PointState {`

## Line 88

````cpp
/// Today's keys of Kinetra's overlays, one binding per UiAction, indexed by it.
````

Before: `inline std::array<ButtonBinding, action_count<UiAction>> default_ui_bindings() {`

## Line 108

````cpp
/// The bindings an application chooses: its own actions, and those Kinetra defines for every
````

Before: `template <typename A = NoAction>`

## Line 109

````cpp
/// application. Kinetra's overlay actions are not here: they always use
````

Before: `template <typename A = NoAction>`

## Line 110

````cpp
/// default_ui_bindings().
````

Before: `template <typename A = NoAction>`

## Line 114

````cpp
/// The application's actions, indexed by `A`; empty bindings until it sets them.
````

Before: `std::array<ButtonBinding, action_count<A>> actions{};`

## Line 116

````cpp
/// Movement: WASD or the arrow keys.
````

Before: `DirectionBinding move{{{{Key::w}, {Key::up}}, {}},`

## Line 121

````cpp
/// The pointer's button: the left mouse button.
````

Before: `ButtonBinding point{{}, {MouseButton::left}};`

## Line 123

````cpp
/// Dragging pans: the right mouse button.
````

Before: `ButtonBinding pan{{}, {MouseButton::right}};`

## Line 126

````cpp
/// The binding of `action`, to set or read.
````

Before: `ButtonBinding &operator[](A action) { return actions.at(static_cast<std::size_t>(action)); }`

## Line 131

````cpp
/// The actions of one frame: Kinetra's overlay actions, the application's, and those Kinetra
````

Before: `template <typename A = NoAction>`

## Line 132

````cpp
/// defines for every application.
````

Before: `template <typename A = NoAction>`

## Line 136

````cpp
/// Kinetra's overlay actions, indexed by UiAction; prefer operator[].
````

Before: `std::array<ButtonState, action_count<UiAction>> ui{};`

## Line 138

````cpp
/// The application's actions, indexed by `A`; prefer operator[].
````

Before: `std::array<ButtonState, action_count<A>> app{};`

## Line 140

````cpp
/// Movement from Bindings::move, each axis in [-1, 1]; opposite buttons cancel, diagonals
````

Before: `Vec2 move{};`

## Line 141

````cpp
/// are not normalized.
````

Before: `Vec2 move{};`

## Line 143

````cpp
/// The direction of the on-screen stick that holds each application action, indexed by `A`
````

Before: `std::array<Vec2, action_count<A>> stick{};`

## Line 144

````cpp
/// (ui::TouchControls, runtime/ui/touch_controls.h): each axis in [-1, 1], Y up; zero
````

Before: `std::array<Vec2, action_count<A>> stick{};`

## Line 145

````cpp
/// without such a stick and while it does not point. read_actions() leaves it zero.
````

Before: `std::array<Vec2, action_count<A>> stick{};`

## Line 147

````cpp
/// The pointer, and whether Bindings::point holds it down: the mouse, or where a finger
````

Before: `PointState point{};`

## Line 148

````cpp
/// touches (Gestures::at), started by a tap.
````

Before: `PointState point{};`

## Line 150

````cpp
/// A finger at rest that would tap if it lifted now (Gestures::press): what a long press is
````

Before: `std::optional<Press> press{};`

## Line 151

````cpp
/// timed from. Beside a held on-screen control too (ui::TouchControls). None without one.
````

Before: `std::optional<Press> press{};`

## Line 153

````cpp
/// The mouse's position, also while a finger moves the pointer: the previous frame's is
````

Before: `Vec2 mouse{};`

## Line 154

````cpp
/// what a mouse move and a mouse pan are measured from.
````

Before: `Vec2 mouse{};`

## Line 156

````cpp
/// Whether Bindings::pan is held this frame, or one finger drags.
````

Before: `bool panning{};`

## Line 158

````cpp
/// How far the view is dragged in logical window pixels since the previous frame: the
````

Before: `Vec2 pan{};`

## Line 159

````cpp
/// mouse's movement while Bindings::pan was held in both frames, plus a one-finger drag's
````

Before: `Vec2 pan{};`

## Line 160

````cpp
/// movement (Gestures::drag); zero otherwise.
````

Before: `Vec2 pan{};`

## Line 162

````cpp
/// Zoom steps this frame: the wheel's notches, positive away from the user, plus a pinch's
````

Before: `float zoom{};`

## Line 163

````cpp
/// steps (Gestures::pinch), positive as the fingers spread.
````

Before: `float zoom{};`

## Line 165

````cpp
/// The device of the latest event: a key, typed text, a finger, a click, the wheel or a
````

Before: `Device device{Device::none};`

## Line 166

````cpp
/// mouse move. When several act in one frame, the keyboard first, then touch. A mouse move
````

Before: `Device device{Device::none};`

## Line 167

````cpp
/// is a position that differs from the previous frame's, so the first frame has none, and
````

Before: `Device device{Device::none};`

## Line 168

````cpp
/// a window moved under a still pointer counts as one. A finger acts when it goes down,
````

Before: `Device device{Device::none};`

## Line 169

````cpp
/// goes up or moves; touch never moves the mouse, so a touch is never read as a mouse move.
````

Before: `Device device{Device::none};`

## Line 171

````cpp
/// Whether these are the actions of a frame: set by read_actions(), not set in a default
````

Before: `bool read{};`

## Line 172

````cpp
/// value, which stands for "no frame before".
````

Before: `bool read{};`

## Line 175

````cpp
/// The state of a Kinetra overlay action.
````

Before: `const ButtonState &operator[](UiAction action) const { return ui.at(static_cast<std::size_t>(action)); }`

## Line 177

````cpp
/// The state of an application action.
````

Before: `const ButtonState &operator[](A action) const { return app.at(static_cast<std::size_t>(action)); }`

## Line 188

````cpp
// namespace detail
````

Before: `inline ButtonState read_button(const Input &input, const ButtonBinding &binding) {`

## Line 190

````cpp
/// The state of `binding` in `input`: held if any chord is held or any button is down,
````

Before: `inline ButtonState read_button(const Input &input, const ButtonBinding &binding) {`

## Line 191

````cpp
/// started if any chord starts or any button is clicked.
````

Before: `inline ButtonState read_button(const Input &input, const ButtonBinding &binding) {`

## Line 213

````cpp
/// The direction of `binding` in `input`, from the held buttons: x right minus left, y up
````

Before: `inline Vec2 read_direction(const Input &input, const DirectionBinding &binding) {`

## Line 214

````cpp
/// minus down.
````

Before: `inline Vec2 read_direction(const Input &input, const DirectionBinding &binding) {`

## Line 223

````cpp
/// The actions of the frame `input`, through `bindings`. `previous` is the result of the
````

Before: `template <typename A = NoAction>`

## Line 224

````cpp
/// frame before, for the mouse's pan and the last device; the first frame passes nothing.
````

Before: `template <typename A = NoAction>`

## Line 225

````cpp
/// Touch needs no frame before: its gestures are read from `input` alone (read_gestures()).
````

Before: `template <typename A = NoAction>`

## Line 263

````cpp
/// Kinetra's overlay actions of the frame `input`: read_actions() through the default
````

Before: `inline Actions<> ui_actions(const Input &input) {`

## Line 264

````cpp
/// Bindings, without the frame before, so `pan` is only a finger's drag and `device` is the
````

Before: `inline Actions<> ui_actions(const Input &input) {`

## Line 265

````cpp
/// frame's own. The overlays (launcher, widgets, settings, debug menu, help, error and
````

Before: `inline Actions<> ui_actions(const Input &input) {`

## Line 266

````cpp
/// inspector panels and explain mode) read their keys, pointer and wheel through it.
````

Before: `inline Actions<> ui_actions(const Input &input) {`

## Line 272

````cpp
// namespace kinetra
````
