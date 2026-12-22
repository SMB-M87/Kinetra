# Game sessions and their host

A game starts from a menu, runs, and brings the player back to the menu. The next game may start only when the first is really gone. A *session* is one such game while it runs, and its *host* is what starts it, keeps it going and cleans it up. This page describes what each may expect from the other.

## Table of contents

- [What a session is](#what-a-session-is)
- [Asking to leave](#asking-to-leave)
- [Running one session](#running-one-session)
- [Running many](#running-many)
- [A live preview on the card](#a-live-preview-on-the-card)
- [Choices that change while the program runs](#choices-that-change-while-the-program-runs)
- [Limits](#limits)

[Launcher, sessions and overlays](Engine-launcher-overlays) · [Documentation index](Home)

## What a session is

An application writes a class with three functions ([session.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/session.h)):

```cpp
class Pong final : public kinetra::Session {
  public:
    void advance(double elapsed, const Input &input, Camera2D &camera) override; // compute
    void render(Runtime &runtime) override;                                      // draw
    std::string title() override { return "Pong"; }
};
```

`advance` gets the seconds since the previous frame and what the player did. `render` draws a whole frame, from `begin` to `end`. The title is only the name; "paused" or a score belongs inside the window.

Two more functions have a default. `close_on_escape()` says whether Escape closes the window. It is true unless you change it, so return false when your game uses Escape itself. `request()` is the way out, described next.

## Asking to leave

A session cannot destroy itself. It *asks*, and the host reads that question after every `advance`:

| `request()` | Run alone | Run from the launcher |
| --- | --- | --- |
| `none` | Draw and go on | Draw and go on |
| `menu` | Stop | Back to the menu |
| `configurations` | Stop | Back to the page on which this game was chosen, with its variant selected |
| `exit` | Stop | The program ends |

*Takeaway:* after any request except `none` the session is not drawn any more, so it never has to draw a half-cleaned state.

`configurations` exists so that a game can offer "choose another scenario" without knowing anything about the menu. Demo does that from its settings panel. A game that has a screen of its own for this choice handles the wish itself and never passes it on.

The request stays set until the host has acted on it. There is no need to reset it. [Decision 0014](https://github.com/SMB-M87/Kinetra/wiki/2026-11-18-decision-0014-session-navigation-requests) tells why it is a question and not an event.

## Running one session

`run_session(runtime, session)` runs a single session without a menu, until the window closes or it makes a request. The return value is the number of frames shown. A frame limit as the third argument is useful in tests; zero means no limit. What the request *was* does not matter to this function: read it yourself afterwards if you want to act on it.

In a [browser](Engine-runtime-web#what-that-asks-of-you) this call never returns.

## Running many

`SessionHost` ([launcher.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/launcher.h)) holds a list of applications and at most one running session. An application is registered with its card for the menu and a function that makes a session:

```cpp
kinetra::ApplicationRegistration pong{
    .choice = {"PONG", "Two paddles and a ball.", {"EASY", "HARD"}},
    .create = [](Camera2D &camera, std::size_t variant) { return make_pong(camera, variant); }};
```

`start(selection, camera)` calls that function. If it throws or returns nothing, everything stays as it was: the old session, its choice and the camera. The first frame of a new session gets no elapsed time and no input. Otherwise the click on the menu card would also be the first shot in the game, and the loading time would count as playing time.

`step()` does one frame of the running session and carries out its request. The answer is `running`, `menu` or `exit`. Most programs leave all this to [`run_launcher`](Engine-launcher-overlays-loop). Call it yourself only for a loop of your own, such as a tool that records frames.

## A live preview on the card

When the player rests on a card, the game runs in small on it. That is a session as well, made by the same function, or by a separate `preview` function if the game should then start without sound or hints. It gets time but no input, and its requests are ignored.

There is never more than one, and it is gone before a real session starts. So a game may count on being the only one of its kind in the program.

A preview is decoration. If making it fails, the card keeps its still picture, and the error shows only when the player really starts the game. A `preview` function that returns nothing says "keep the picture"; Evo does that for worlds that take seconds to build.

## Choices that change while the program runs

A game may offer the player's own files as scenarios. A file that is saved during the game should be on the list afterwards. For this an application gives a `refresh` function that returns its card anew. The launcher calls it when a session returns to the menu and when the player opens the page of that application.

The name must stay the same; the list may grow and shrink. If the choice that was selected no longer exists, the last one is taken. If the new card is not valid, neither the host nor the menu changes.

## Limits

- `start` throws `std::out_of_range` for a choice that does not exist and `std::runtime_error` when the function returns nothing. Exceptions from your function are passed on.
- The host refuses an empty list, an empty name and a registration without `create`.
- A session refers to the window, so it has to be destroyed before it.
