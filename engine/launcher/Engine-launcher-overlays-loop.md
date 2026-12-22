# The launcher's loop

The menu, the games and the way between them have to work together: one closes, the next opens, the look changes, a fade covers the switch. One function does all of it. This page explains the order in which it works, what you can set, and how the menu can play by itself when nobody is there.

## Table of contents

- [One call](#one-call)
- [What happens in a frame](#what-happens-in-a-frame)
- [What you can set](#what-you-can-set)
- [When nobody touches the menu](#when-nobody-touches-the-menu)
- [The fade between two screens](#the-fade-between-two-screens)
- [Sounds, themes and the window title](#sounds-themes-and-the-window-title)
- [Limits](#limits)

[Launcher, sessions and overlays](Engine-launcher-overlays) · [Documentation index](Home)

## One call

```cpp
kinetra::Runtime runtime("My games");
kinetra::run_launcher(runtime, {pong, snake});
```

`run_launcher` ([launcher.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/launcher.h)) joins the [menu](Engine-launcher-overlays-menu) and the [host of the sessions](Engine-launcher-overlays-sessions). It returns when the player leaves, with the number of frames shown; in a [browser](Engine-runtime-web#what-that-asks-of-you) it never does. A third argument starts one game at once instead of the menu.

```mermaid
stateDiagram-v2
    direction LR
    [*] --> Menu
    [*] --> Running: a game to start with
    Menu --> Running: a card is started
    Running --> Menu: the game asks for the menu,<br/>or the menu key
    Running --> Shutdown: the game asks to exit,<br/>or Escape
    Menu --> Shutdown: EXIT, or Escape
    Shutdown --> [*]
```

*Takeaway:* closing the window always ends it; every other way out can be set or belongs to the game.

## What happens in a frame

1. Read the window. If it was closed, stop.
2. If a game runs and the menu key was pressed, end the game.
3. In the menu: if a [scene plays by itself](#when-nobody-touches-the-menu), move that on. Otherwise handle the input. If a card was started, start its game; if not, move the preview.
4. If EXIT was clicked, stop.
5. If a game runs, compute its frame and carry out its request.
6. If the screen changed, set the theme and start the fade.
7. Draw the game or the menu, and update the title of the window.

A game that asks for the menu is thus replaced by it in the *same* frame, so there is never an empty picture. After a switch the clock starts anew: the time it took to build a world does not count as playing time.

## What you can set

`LauncherBindings` holds four switches and the scenes for an untouched menu:

- **`menu_action`**: the M key returns to the menu. Switch it off if your games have their own way back.
- **`escape_closes_menu`**: Escape in the menu ends the program. Inside a game, `close_on_escape()` of the session decides.
- **`exits`**: whether the program can end itself. It is false in a browser; EXIT is hidden there, and a game that wants to exit returns to the menu.
- **`accessibility`**: the player's settings. Pass them and calm mode works in the launcher as well, also when it is switched during a game.
- **`attract`**: the scenes that play [when nobody touches the menu](#when-nobody-touches-the-menu). There are none by default, and then the menu simply waits.

Kinetra-Lab switches the first two off. There only the buttons in a game's settings panel, and closing the window, lead out of a game.

## When nobody touches the menu

A screen at a meeting shows a menu, and people walk past it. An arcade cabinet solved that long ago: left alone, it plays by itself until somebody presses a button. That is called *attract mode*, and the launcher has one too.

```mermaid
stateDiagram-v2
    direction LR
    [*] --> Menu
    Menu --> Scene: a minute without input
    Scene --> Scene: 20 seconds passed,<br/>or the scene broke
    Scene --> Menu: a key, a click,<br/>the wheel or a tap
```

*Takeaway:* the scenes play in turn and start over after the last, until somebody presses something.

You give it a list of `AttractScene`s ([attract.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/attract.h)). Each has a caption for the bar under the picture, a function that makes a [session](Engine-launcher-overlays-sessions), and a theme if it wants its own. `idle_seconds` and `scene_seconds` set the two times.

```cpp
kinetra::LauncherBindings bindings;
bindings.attract.scenes.push_back({"PONG  -  PRESS ANY KEY", [](kinetra::Camera2D &) { return demo_of_pong(); }});
```

- **Any input restarts the wait,** also a pointer that moves, a dropped file or the answer of a file dialog. A key or button that is held down keeps the scenes away, and so does a running game.
- **A moving pointer does not stop a scene,** because a nudged table should not end it.
- **The press that stops a scene does nothing else.** The menu takes no input until the button or finger is up; otherwise a tap would start the card under it. After the next quiet wait, the next scene plays.
- **A scene gets no input,** so it has to play itself. It must also be silent and save nothing: the launcher does not see to that.
- **A broken scene makes way for the next,** whether it cannot start, throws, or asks to leave. After a whole round in which no scene played its time, the menu comes back and tries again after its next wait.

`AttractMode` is the class behind it. A program with a loop of its own can call its `step` every frame, `draw` while it has a `session()`, and `rest` while something else runs.

## The fade between two screens

A new screen appears from its background color in a quarter of a second. Only the picture fades. The new screen takes input from its first frame, so a quick player never has to wait for an effect. In [calm mode](Engine-ui-theme#calm-mode) there is no fade.

The fade is a value of its own, `ScreenFade`. A tool that drives the menu and the host itself, such as one that records a video, can show the same: call `start` at a switch, `advance` every frame, and draw under a `ScopedOpacity` with its `opacity()`.

While it lasts, see-through panels that overlap show through each other. That comes from how [opacity](Engine-runtime-drawing#fading-a-whole-element) works and is over quickly.

## Sounds, themes and the window title

**Sounds.** The menu plays a soft sound when a card grows, when something is clicked and when a game starts; at most one per frame. How loud, and whether at all, follows from the [sound settings](Engine-runtime-sound#settings). Clicks inside a game are the game's own.

**Themes.** An application can bring its own [theme](Engine-ui-theme) in its registration. The loop sets it when the game starts and puts back the launcher's afterwards, also when something throws. It does so only at a switch, so a game may change the theme while it runs. On the first page the name of each game is drawn in the accent color of its theme, so you recognize it. `LaunchChoice::accent` sets another color.

**The title** of the window is "Launcher" in the menu and the name of the game while one runs. It is refreshed twice per second, because asking the desktop in every frame is wasteful.

## Limits

- A negative frame limit throws `std::invalid_argument`; zero means no limit.
- A wait or scene time that is not above zero, or a scene without a function that makes it, throws `std::invalid_argument`.
- A frame counts as at most one second of a wait or a scene, so a scene does not start at once when you return to a hidden browser tab.
- Exceptions from the functions that make a game reach the caller. In a browser only those from before the first frame do.
