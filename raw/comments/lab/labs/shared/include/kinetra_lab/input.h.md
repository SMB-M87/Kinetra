# Comments of labs/shared/include/kinetra_lab/input.h

Raw material, not published: the comments removed from `labs/shared/include/kinetra_lab/input.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 7

````cpp
/// The actions shared by the Lab applications, over Kinetra's action layer (view/actions.h).
````

Before: `namespace kinetra_lab {`

## Line 8

````cpp
/// Headless: it uses only Kinetra's input types, so the rule is testable without a window. The
````

Before: `namespace kinetra_lab {`

## Line 9

````cpp
/// input mechanisms are Kinetra's: kinetra::without_keys (view/input.h) and kinetra::ModalPause
````

Before: `namespace kinetra_lab {`

## Line 10

````cpp
/// (view/modal_pause.h).
````

Before: `namespace kinetra_lab {`

## Line 13

````cpp
/// The actions every lab shares, beyond those Kinetra defines (move, point, pan, zoom and its
````

Before: `enum class LabAction {`

## Line 14

````cpp
/// overlay actions): an action every lab needs goes here, before `count`, with its keys in
````

Before: `enum class LabAction {`

## Line 15

````cpp
/// bindings(). The time actions act on the lab's kinetra::TimeControl (apply_time_actions()),
````

Before: `enum class LabAction {`

## Line 16

````cpp
/// in debug mode only (read_time_keys()): they are debug controls, with no toolbar buttons
````

Before: `enum class LabAction {`

## Line 17

````cpp
/// (SMB-M87/Kinetra-Lab#939).
````

Before: `enum class LabAction {`

## Line 19

````cpp
/// Space: pauses a running simulation and resumes a paused one.
````

Before: `pause,`

## Line 21

````cpp
/// T: runs one tick and leaves the simulation paused.
````

Before: `step,`

## Line 23

````cpp
/// V: slow motion, the next speed of 1, 1/2, 1/4 and 1/8 and from 1/8 back to 1.
````

Before: `slow_motion,`

## Line 28

````cpp
/// The bindings and the frame's actions of a Lab application.
````

Before: `using Bindings = kinetra::Bindings<LabAction>;`

## Line 32

````cpp
/// The Lab's bindings: move is WASD or the arrow keys, written out here so the Lab's keys do
````

Before: `inline const Bindings &bindings() {`

## Line 33

````cpp
/// not change with Kinetra's defaults; the pointer, pan and zoom are Kinetra's.
````

Before: `inline const Bindings &bindings() {`

## Line 42

````cpp
// Keys the browser keeps (Escape, Tab, the F-keys) stay unbound: the web build has the
````

Before: `result[LabAction::pause] = {{{Key::space}}, {}};`

## Line 43

````cpp
// same keys as the desktop.
````

Before: `result[LabAction::pause] = {{{Key::space}}, {}};`

## Line 52

````cpp
/// The actions of the frame `input`, through bindings(); `previous` is the frame before's, for
````

Before: `inline Actions actions(const kinetra::Input &input, const Actions &previous = {}) {`

## Line 53

````cpp
/// the pan and the last device (kinetra::read_actions()).
````

Before: `inline Actions actions(const kinetra::Input &input, const Actions &previous = {}) {`

## Line 58

````cpp
/// Applies the time actions that start in `actions` to `time`, in the order pause, step and
````

Before: `inline void apply_time_actions(const Actions &actions, kinetra::TimeControl &time) {`

## Line 59

````cpp
/// slow motion, so a step in the same frame as a pause still runs one tick.
````

Before: `inline void apply_time_actions(const Actions &actions, kinetra::TimeControl &time) {`

## Line 69

````cpp
/// Applies the time keys of the frame `input` (bindings()) to `time` while `debug`, the lab's
````

Before: `inline void read_time_keys(const kinetra::Input &input, kinetra::TimeControl &time, bool debug) {`

## Line 70

````cpp
/// debug mode, is on; with it off they change nothing. Pass the input the lab's own keys see:
````

Before: `inline void read_time_keys(const kinetra::Input &input, kinetra::TimeControl &time, bool debug) {`

## Line 71

````cpp
/// none behind the open settings panel, none while the debug menu takes typed keys.
````

Before: `inline void read_time_keys(const kinetra::Input &input, kinetra::TimeControl &time, bool debug) {`

## Line 77

````cpp
/// Movement direction, the `move` action of bindings(): x is right minus left, y is up minus
````

Before: `inline kinetra::Vec2 direction(const kinetra::Input &input) {`

## Line 78

````cpp
/// down (world axes, Y up). Opposite keys cancel; diagonals are not normalized.
````

Before: `inline kinetra::Vec2 direction(const kinetra::Input &input) {`

## Line 83

````cpp
// namespace kinetra_lab
````
