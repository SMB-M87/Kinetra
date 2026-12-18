# Comments of include/kinetra/view/synthetic_input.h

Raw material, not published: the comments removed from `include/kinetra/view/synthetic_input.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// An input device without a window: a test or a capture tool says which keys and buttons go
````

Before: `#include <kinetra/simulation/math.h>`

## Line 3

````cpp
// down and up, and gets the Input of each frame as Runtime::poll() would have filled it.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 15

````cpp
/// A scripted keyboard, mouse, wheel and touch screen that produces one Input per frame.
````

Before: `class SyntheticInput {`

## Line 16

````cpp
///
````

Before: `class SyntheticInput {`

## Line 17

````cpp
/// The device keeps what is down. Between two frames the caller changes it (press, release,
````

Before: `class SyntheticInput {`

## Line 18

````cpp
/// tap, press_button, release_button, click, move_to, scroll, type, touch_down, touch_move,
````

Before: `class SyntheticInput {`

## Line 19

````cpp
/// touch_up, touch_tap, lose_focus);
````

Before: `class SyntheticInput {`

## Line 20

````cpp
/// next_frame() then returns that frame's Input. What describes an event, a key or button
````

Before: `class SyntheticInput {`

## Line 21

````cpp
/// going down, the wheel, typed text and a lost focus, is in exactly one frame's Input: the
````

Before: `class SyntheticInput {`

## Line 22

````cpp
/// first next_frame() after it. What describes a state, the held keys and buttons and the
````

Before: `class SyntheticInput {`

## Line 23

````cpp
/// pointer position, stays until the caller changes it. So an edge is never reported twice
````

Before: `class SyntheticInput {`

## Line 24

````cpp
/// and never forgotten on a later frame, the two mistakes of an Input filled by hand and
````

Before: `class SyntheticInput {`

## Line 25

````cpp
/// reused.
````

Before: `class SyntheticInput {`

## Line 26

````cpp
///
````

Before: `class SyntheticInput {`

## Line 27

````cpp
/// A script says only what a keyboard, a mouse and fingers can do: a key, button or finger
````

Before: `class SyntheticInput {`

## Line 28

````cpp
/// that is down cannot go down again, and one that is up cannot go up or move. Such a call throws
````

Before: `class SyntheticInput {`

## Line 29

````cpp
/// std::logic_error and changes nothing, so a forgotten release or a release of the wrong
````

Before: `class SyntheticInput {`

## Line 30

````cpp
/// key shows where it is written. lose_focus() releases everything, so a release after it
````

Before: `class SyntheticInput {`

## Line 31

````cpp
/// throws too. Every function that takes a key throws std::out_of_range for Key::count and
````

Before: `class SyntheticInput {`

## Line 32

````cpp
/// changes nothing then.
````

Before: `class SyntheticInput {`

## Line 33

````cpp
///
````

Before: `class SyntheticInput {`

## Line 34

````cpp
/// A new device has nothing down, the pointer at the origin and no pending events. A plain
````

Before: `class SyntheticInput {`

## Line 35

````cpp
/// value: copying it copies the state and the pending events. A sequence of frames uses one
````

Before: `class SyntheticInput {`

## Line 36

````cpp
/// device; a new device for every frame knows nothing of the frame before it.
````

Before: `class SyntheticInput {`

## Line 39

````cpp
/// `key` goes down and stays down: pressed in the next frame, held from then on. Throws
````

Before: `SyntheticInput &press(Key key) {`

## Line 40

````cpp
/// std::logic_error if it is down.
````

Before: `SyntheticInput &press(Key key) {`

## Line 49

````cpp
/// `key` goes up. An edge of a press since the previous frame stays in the next frame.
````

Before: `SyntheticInput &release(Key key) {`

## Line 50

````cpp
/// Throws std::logic_error if it is up.
````

Before: `SyntheticInput &release(Key key) {`

## Line 59

````cpp
/// `key` goes down and up within one frame: pressed in the next frame and not held, what
````

Before: `SyntheticInput &tap(Key key) { return press(key).release(key); }`

## Line 60

````cpp
/// a quick tap or a scripted key gives. Throws std::logic_error if it is down.
````

Before: `SyntheticInput &tap(Key key) { return press(key).release(key); }`

## Line 63

````cpp
/// `button` goes down and stays down: clicked in the next frame, down from then on.
````

Before: `SyntheticInput &press_button(MouseButton button) {`

## Line 64

````cpp
/// Throws std::logic_error if it is down.
````

Before: `SyntheticInput &press_button(MouseButton button) {`

## Line 74

````cpp
/// `button` goes up. A click since the previous frame stays in the next frame. Throws
````

Before: `SyntheticInput &release_button(MouseButton button) {`

## Line 75

````cpp
/// std::logic_error if it is up.
````

Before: `SyntheticInput &release_button(MouseButton button) {`

## Line 84

````cpp
/// `button` goes down and up within one frame: clicked in the next frame and not down.
````

Before: `SyntheticInput &click(MouseButton button = MouseButton::left) {`

## Line 85

````cpp
/// Throws std::logic_error if it is down.
````

Before: `SyntheticInput &click(MouseButton button = MouseButton::left) {`

## Line 90

````cpp
/// Moves the pointer to `position`, in logical window pixels with Y down. It stays there.
````

Before: `SyntheticInput &move_to(Vec2 position) {`

## Line 96

````cpp
/// Turns the wheel by `notches`, positive away from the user; several calls before one
````

Before: `SyntheticInput &scroll(float notches) {`

## Line 97

````cpp
/// frame add up, as several wheel events in one poll do.
````

Before: `SyntheticInput &scroll(float notches) {`

## Line 103

````cpp
/// Types `text`, UTF-8, appended to what was typed since the previous frame. It sets no
````

Before: `SyntheticInput &type(std::string_view text) {`

## Line 104

````cpp
/// key: a test of a key that also produces text presses the key as well.
````

Before: `SyntheticInput &type(std::string_view text) {`

## Line 110

````cpp
/// Finger `id` touches the screen at `position`, in logical window pixels with Y down:
````

Before: `SyntheticInput &touch_down(std::int64_t id, Vec2 position) {`

## Line 111

````cpp
/// started in the next frame, down from then on. Throws std::logic_error if it is down.
````

Before: `SyntheticInput &touch_down(std::int64_t id, Vec2 position) {`

## Line 117

````cpp
/// Finger `id` slides to `position`. Throws std::logic_error if it is not down.
````

Before: `SyntheticInput &touch_move(std::int64_t id, Vec2 position) {`

## Line 123

````cpp
/// Finger `id` leaves the screen where it is: ended in the next frame. Throws
````

Before: `SyntheticInput &touch_up(std::int64_t id) {`

## Line 124

````cpp
/// std::logic_error if it is not down.
````

Before: `SyntheticInput &touch_up(std::int64_t id) {`

## Line 132

````cpp
/// Finger `id` touches `position` and leaves within one frame: a tap. Throws
````

Before: `SyntheticInput &touch_tap(std::int64_t id, Vec2 position) {`

## Line 133

````cpp
/// std::logic_error if it is down.
````

Before: `SyntheticInput &touch_tap(std::int64_t id, Vec2 position) {`

## Line 137

````cpp
/// The window loses focus: every key, button and finger goes up and the next frame reports
````

Before: `SyntheticInput &lose_focus() {`

## Line 138

````cpp
/// Input::focus_lost. Edges of presses since the previous frame stay, as in the runtime;
````

Before: `SyntheticInput &lose_focus() {`

## Line 139

````cpp
/// fingers are cancelled, so they leave without an `ended` frame. Never throws: nothing
````

Before: `SyntheticInput &lose_focus() {`

## Line 140

````cpp
/// needs to be down.
````

Before: `SyntheticInput &lose_focus() {`

## Line 149

````cpp
/// The Input of the next frame: the current state with the events since the previous
````

Before: `Input next_frame() {`

## Line 150

````cpp
/// next_frame(). The events are consumed, so a second call without changes in between
````

Before: `Input next_frame() {`

## Line 151

````cpp
/// returns the same state with no edge, no wheel, no text and no lost focus.
````

Before: `Input next_frame() {`

## Line 172

````cpp
/// The state, plus the events not yet handed out by next_frame().
````

Before: `Input input_;`

## Line 176

````cpp
// namespace kinetra
````
