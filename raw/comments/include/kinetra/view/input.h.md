# Comments of include/kinetra/view/input.h

Raw material, not published: the comments removed from `include/kinetra/view/input.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
// Plain input and color types shared by the runtime and headless application logic. They
````

Before: `namespace kinetra {`

## Line 13

````cpp
// need no window: Runtime::poll() fills an Input from the window's events, and a test or a
````

Before: `namespace kinetra {`

## Line 14

````cpp
// capture tool gets one per frame from a SyntheticInput (synthetic_input.h).
````

Before: `namespace kinetra {`

## Line 17

````cpp
/// Keyboard keys the runtime reports; other keys are ignored. Both Shift and both Ctrl keys
````

Before: `enum class Key {`

## Line 18

````cpp
/// map to `shift` and `control`. `count` is the number of keys, not a key.
````

Before: `enum class Key {`

## Line 19

````cpp
///
````

Before: `enum class Key {`

## Line 20

````cpp
/// The `pad_` keys are a game controller's: its A and B buttons, and its directional pad, which
````

Before: `enum class Key {`

## Line 21

````cpp
/// the left stick also presses while it leans more than half way in a direction. Any connected
````

Before: `enum class Key {`

## Line 22

````cpp
/// controller presses them; they follow the keys' rules for held and pressed.
````

Before: `enum class Key {`

## Line 65

````cpp
/// A mouse button: what a SyntheticInput presses and an action binding names.
````

Before: `enum class MouseButton { left, right };`

## Line 68

````cpp
/// One finger on a touch screen in one frame. Positions are logical window pixels, Y down,
````

Before: `struct Finger {`

## Line 69

````cpp
/// as the mouse's.
````

Before: `struct Finger {`

## Line 70

````cpp
///
````

Before: `struct Finger {`

## Line 71

````cpp
/// A finger is in Input::fingers from the frame it goes down (`started`) to the frame it goes
````

Before: `struct Finger {`

## Line 72

````cpp
/// up (`ended`, no longer `down`), both included; a touch within one frame is both. Losing
````

Before: `struct Finger {`

## Line 73

````cpp
/// window focus cancels every finger: it leaves without an `ended` frame, so a cancelled touch
````

Before: `struct Finger {`

## Line 74

````cpp
/// is never a tap.
````

Before: `struct Finger {`

## Line 76

````cpp
/// Names the finger while it touches; another finger may reuse it later.
````

Before: `std::int64_t id{};`

## Line 78

````cpp
/// Where it is now, where it went down, and where it was in the previous frame (where it
````

Before: `Vec2 position{}, start{}, previous{};`

## Line 79

````cpp
/// went down, in its first frame).
````

Before: `Vec2 position{}, start{}, previous{};`

## Line 81

````cpp
/// The largest distance from `start` it reached so far, in logical pixels: a finger that
````

Before: `float farthest{};`

## Line 82

````cpp
/// moved away and came back is not a tap.
````

Before: `float farthest{};`

## Line 84

````cpp
/// The most other fingers that were down together with it so far: a finger that shared the
````

Before: `std::size_t company{};`

## Line 85

````cpp
/// screen is not a tap.
````

Before: `std::size_t company{};`

## Line 87

````cpp
/// Touching now; went down this frame; went up this frame.
````

Before: `bool down{}, started{}, ended{};`

## Line 89

````cpp
/// The numbers of the touch events it went down and up at (Input::touch_events), 0 while it
````

Before: `std::uint64_t went_down{}, went_up{};`

## Line 90

````cpp
/// is down: the order of fingers within one frame. Two fingers shared the screen when each
````

Before: `std::uint64_t went_down{}, went_up{};`

## Line 91

````cpp
/// went down before the other went up.
````

Before: `std::uint64_t went_down{}, went_up{};`

## Line 95

````cpp
/// Whether fingers `a` and `b`, both of one frame, were ever down together.
````

Before: `inline bool overlapped(const Finger &a, const Finger &b) {`

## Line 100

````cpp
/// Input state of one frame, filled by Runtime::poll().
````

Before: `struct Input {`

## Line 101

````cpp
///
````

Before: `struct Input {`

## Line 102

````cpp
/// "Pressed" and "clicked" flags and the wheel describe events since the previous poll;
````

Before: `struct Input {`

## Line 103

````cpp
/// "held" and "down" flags describe the current state. Losing window focus releases every
````

Before: `struct Input {`

## Line 104

````cpp
/// held key and button. Mouse positions are logical window pixels, Y down.
````

Before: `struct Input {`

## Line 106

````cpp
/// `held`: keys currently down. `pressed`: keys that went down this frame (key repeat
````

Before: `std::array<bool, static_cast<std::size_t>(Key::count)> held{}, pressed{};`

## Line 107

````cpp
/// excluded). Indexed by Key; prefer down() and hit().
````

Before: `std::array<bool, static_cast<std::size_t>(Key::count)> held{}, pressed{};`

## Line 109

````cpp
/// Pointer position in logical window pixels.
````

Before: `Vec2 mouse{};`

## Line 111

````cpp
/// Left button: pressed this frame, and currently held.
````

Before: `bool clicked{}, mouse_down{};`

## Line 113

````cpp
/// Right button: pressed this frame, and currently held.
````

Before: `bool right_clicked{}, right_mouse_down{};`

## Line 115

````cpp
/// Wheel notches this frame; positive scrolls away from the user. Can be fractional.
````

Before: `float wheel{};`

## Line 117

````cpp
/// Text typed since the previous poll, in order, as UTF-8: what the keys produce with the
````

Before: `std::string text;`

## Line 118

````cpp
/// keyboard layout and Shift applied, keypad digits included. Keys that produce no text,
````

Before: `std::string text;`

## Line 119

````cpp
/// such as Enter and Backspace, are reported only through `pressed`.
````

Before: `std::string text;`

## Line 121

````cpp
/// The window lost focus since the previous poll. The keys and buttons that are no longer
````

Before: `bool focus_lost{};`

## Line 122

````cpp
/// held were released by that, not by the user.
````

Before: `bool focus_lost{};`

## Line 124

````cpp
/// The fingers on a touch screen, in the order they went down (Finger). Touch does not move
````

Before: `std::vector<Finger> fingers{};`

## Line 125

````cpp
/// the mouse or press its buttons.
````

Before: `std::vector<Finger> fingers{};`

## Line 127

````cpp
/// How many touch events went down or up so far: numbers Finger::went_down and went_up.
````

Before: `std::uint64_t touch_events{};`

## Line 129

````cpp
/// Whether `key` is held. Throws std::out_of_range for Key::count.
````

Before: `bool down(Key key) const { return held.at(static_cast<std::size_t>(key)); }`

## Line 131

````cpp
/// Whether `key` went down this frame. Throws std::out_of_range for Key::count.
````

Before: `bool hit(Key key) const { return pressed.at(static_cast<std::size_t>(key)); }`

## Line 134

````cpp
/// The finger of `input` with `id` that is down; null if none is.
````

Before: `inline Finger *finger_down(Input &input, std::int64_t id) {`

## Line 142

````cpp
/// Touch events into `input`, as Runtime::poll() and SyntheticInput record them. A finger goes
````

Before: `inline bool touch_down(Input &input, std::int64_t id, Vec2 position) {`

## Line 143

````cpp
/// down at `position`; false, and no change, if the finger with `id` is down already.
````

Before: `inline bool touch_down(Input &input, std::int64_t id, Vec2 position) {`

## Line 157

````cpp
/// The finger with `id` moves to `position`; false, and no change, if it is not down.
````

Before: `inline bool touch_move(Input &input, std::int64_t id, Vec2 position) {`

## Line 166

````cpp
/// The finger with `id` goes up at `position`; false, and no change, if it is not down.
````

Before: `inline bool touch_up(Input &input, std::int64_t id, Vec2 position) {`

## Line 176

````cpp
/// Starts a new frame of `input`'s fingers: those that went up leave, the others are no
````

Before: `inline void next_touch_frame(Input &input) {`

## Line 177

````cpp
/// longer `started` and remember where they are as `previous`.
````

Before: `inline void next_touch_frame(Input &input) {`

## Line 186

````cpp
/// `input` without its keys and typed text, the pointer kept: what an application gets on a
````

Before: `inline Input without_keys(Input input) {`

## Line 187

````cpp
/// frame whose keys an overlay took, such as a debug menu taking a typed number
````

Before: `inline Input without_keys(Input input) {`

## Line 188

````cpp
/// (DebugMenu::keys_captured), so a digit, Enter or Escape typed there does not also act in
````

Before: `inline Input without_keys(Input input) {`

## Line 189

````cpp
/// the application. Held keys count as released for that frame.
````

Before: `inline Input without_keys(Input input) {`

## Line 197

````cpp
/// RGBA color, each channel in [0, 1]; alpha 1 is opaque.
````

Before: `struct Color {`

## Line 202

````cpp
// namespace kinetra
````
