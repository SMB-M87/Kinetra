# On-screen sticks and buttons for touch

A game that is played with keys cannot be played on a phone, unless there are sticks and buttons on the screen. Kinetra draws them and reads them, in one style for every game. The game only says which of its actions it wants to see, and in which corner.

## Table of contents

- [Adding them to a game](#adding-them-to-a-game)
- [When they show](#when-they-show)
- [Two thumbs and a third finger](#two-thumbs-and-a-third-finger)
- [A stick that comes to the thumb](#a-stick-that-comes-to-the-thumb)
- [Keeping other things clear](#keeping-other-things-clear)
- [Size and look](#size-and-look)
- [In the browser](#in-the-browser)
- [Limits](#limits)

[Runtime and rendering](Engine-runtime) · [Documentation index](Home)

## Adding them to a game

```cpp
ui::TouchControls<Play> controls{{ui::move_stick<Play>(ui::TouchCorner::bottom_left),
                                  ui::action_stick(Play::fire, ui::TouchCorner::bottom_right, "FIRE"),
                                  ui::action_button(Play::jump, "JUMP")}};
actions = controls.read(runtime.input(), bindings, actions, runtime.camera.viewport); // each frame
controls.draw(runtime, theme);                                                         // after the scene
```

`read` takes the place of [`read_actions`](Engine-runtime-actions). The controls fill the same actions as the keys do, so the rest of the game does not notice the difference. There are three kinds, in [touch_controls.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/touch_controls.h):

- **A move stick** adds a direction to `move`. Close to its middle it does nothing, so a resting thumb does not walk.
- **An action stick** gives a direction for one action, and performs that action as long as it points: aim and fire in one.
- **An action button** starts its action when the finger goes down and holds it until it lifts.

Two controls in the same corner stand above each other, the first one in the corner itself.

## When they show

The controls show only while a finger was the last thing used. Someone with a keyboard and a mouse never sees them, and a pressed key makes them disappear. A stick that is held at that moment stops working too, so nobody walks on by accident. As soon as that finger moves again, the controls come back.

Often a menu takes the keys out of the input before the game sees it. The controls would then miss that a key was pressed. Pass the whole input of the frame as the last argument of `read` as well, and they hide after all.

## Two thumbs and a third finger

A finger that lands on a control belongs to it until it lifts, even when it slides off. Each stick follows its own finger, so walking and aiming go together.

The gestures of the game never see those fingers. While the left thumb walks, the right one can still tap an enemy, push the view, or zoom together with a third finger. A new finger takes the nearest free control within reach. If that control is already held, the finger counts as an ordinary one.

## A stick that comes to the thumb

A thumb rarely lands exactly in the middle of a stick. With a fixed stick, landing beside the middle already walks. And without looking you may miss it altogether.

A *floating* stick, `ui::floating(...)`, comes to where the thumb lands. The landing itself does nothing; only the slide after it gives a direction. When the thumb lifts, the stick goes back to its corner.

A floating stick can be reached from further away: two and a half times its radius, against one and a quarter for a fixed one. It takes only fingers on its own half of the screen, so two floating sticks never steal each other's thumb.

## Keeping other things clear

`areas(theme)` gives the rectangles that the controls cover at the moment, and nothing while they are hidden. Use it for anything that must not lie under a thumb. [Explain mode](Engine-ui-explain#where-the-card-stands) puts its card beside them this way.

A line of text at the bottom has another question: how much room is there between the left thumb and the right one? `free_span(viewport)` gives the left and right edge of that room, and its `width()`. While the controls are hidden it is the whole width of the window.

The controls can have cards of their own too. `explain(frame, cards)` takes a list of card ids in the order in which you gave the controls. A control beyond the end of the list gets no card, and hidden controls get none.

Both `free_span` and `explain` use a control's place in its corner. A floating stick that has come to a thumb may stand elsewhere at that moment; `areas(theme)` follows it.

## Size and look

A stick has a radius of 48 panel pixels and a button 26, 24 pixels away from the edge. All of it is scaled to the window: the scale is 1 for a window that is 400 pixels on its short side, and stays between 0.6 and 1.5. Change a `TouchStyle` for other sizes.

They are drawn in the [theme](Engine-ui-theme): round when its corners are rounded, square in a pixel style. The world stays visible through them, and a control that is held lights up.

## In the browser

The same controls work on a web page. A test in a real browser puts two fingers on the page at once, and checks that both arrive in the next frame, that no fake mouse click comes along, and that the browser does not scroll or zoom the page itself.

## Limits

- Kinetra's own menus still see every finger, also one that holds a control. While a panel is open, ignore what the controls give.
- Call `read` in every frame. After skipped frames a finger that was already down keeps counting as having met others, so it may not give a tap.
- A button without an action is drawn but does nothing.
