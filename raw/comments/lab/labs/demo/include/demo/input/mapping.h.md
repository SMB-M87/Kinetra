# Comments of labs/demo/include/demo/input/mapping.h

Raw material, not published: the comments removed from `labs/demo/include/demo/input/mapping.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// Demo's own actions, beyond the Lab's move.
````

Before: `enum class Action {`

## Line 11

````cpp
/// Turn the player left or right while held: Q or E, or Shift with Left or Right, or the
````

Before: `turn_left,`

## Line 12

````cpp
/// on-screen buttons on a touch screen.
````

Before: `turn_left,`

## Line 15

````cpp
/// A and D, which still move the player sideways while Shift turns the arrows into turning.
````

Before: `strafe_left,`

## Line 18

````cpp
/// Shift: a click with it walks the player, and with it only A and D move sideways.
````

Before: `shift,`

## Line 23

````cpp
/// Demo's bindings: the Lab's move (WASD or the arrow keys, kinetra_lab::bindings()) and the
````

Before: `const kinetra::Bindings<Action> &bindings();`

## Line 24

````cpp
/// keys of Action, written out so they do not follow Kinetra's defaults.
````

Before: `const kinetra::Bindings<Action> &bindings();`

## Line 27

````cpp
/// Adapt a frame's actions (read through bindings(), with the touch controls or without) to
````

Before: `FrameCommands read_commands(const Actions &actions);`

## Line 28

````cpp
/// application-owned commands: the move keys or stick move the player and the ghost camera,
````

Before: `FrameCommands read_commands(const Actions &actions);`

## Line 29

````cpp
/// the turn actions rotate, and the pointer's start (a left click or a tap) selects an agent
````

Before: `FrameCommands read_commands(const Actions &actions);`

## Line 30

````cpp
/// or sets a destination, or walks the player with Shift. The wheel's zoom is the session's
````

Before: `FrameCommands read_commands(const Actions &actions);`

## Line 31

````cpp
/// (DebugChoices::apply). The inspector's close button clears the selection.
````

Before: `FrameCommands read_commands(const Actions &actions);`

## Line 33

````cpp
/// The commands of `input` alone: read_commands() over its actions through bindings().
````

Before: `FrameCommands read_commands(const kinetra::Input &input);`

## Line 36

````cpp
// namespace demo
````
