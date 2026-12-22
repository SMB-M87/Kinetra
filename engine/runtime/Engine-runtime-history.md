# Keeping the last seconds of frames

Something funny happens in a game, and only then does the player want a film of it. By that time the frames are gone, unless the window kept them. This page explains how the window can always hold the last few seconds in memory without slowing the game down, how you turn them into a film, and how you put a note on the screen that never ends up in that film.

## Table of contents

- [Asking for it](#asking-for-it)
- [Making a film of it](#making-a-film-of-it)
- [How it stays out of the way](#how-it-stays-out-of-the-way)
- [The film keeps the game's pace](#the-film-keeps-the-games-pace)
- [How small the pictures get](#how-small-the-pictures-get)
- [A note that is not in the film](#a-note-that-is-not-in-the-film)
- [Invariants and contracts](#invariants-and-contracts)

[Runtime and rendering](Engine-runtime) · [Documentation index](Home)

## Asking for it

Keeping frames is off until you ask, because it costs memory and a little time in every frame:

```cpp
runtime.history().keep(kinetra::FrameHistorySettings{.seconds = 5});
```

From then on the window keeps the last five seconds, and forgets what is older. `keep(std::nullopt)` stops it and frees the memory. The settings are in [frame_history.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/frame_history.h):

| Setting | Means | Without a choice |
| --- | --- | --- |
| `seconds` | How far back the history goes | 10 |
| `frames_per_second` | How many pictures it keeps per second | 12.5 |
| `longest_side` | The most pixels a picture may be wide or high | 640 |
| `bytes` | The most memory all pictures may take together | 100 MB |

*Takeaway:* the history belongs to the window and not to a [session](Engine-launcher-overlays-sessions), so it goes on when a game ends. Whoever turned it on turns it off.

## Making a film of it

`frames()` gives the kept pictures, the oldest first. Each has a `width()`, a `height()` and `rgba()`, its pixels in the form that the [GIF writer](Engine-architecture-libraries#writing-a-gif) takes:

```cpp
const kinetra::KeptFrames film = runtime.history().frames();
if (film.empty())
    return;
kinetra::GifWriter gif(out, film.front()->width(), film.front()->height(), 8);
for (const auto &frame : film)
    gif.frame(frame->rgba());
gif.finish();
```

The 8 is the time a picture stays, in hundredths of a second, which is what 12.5 pictures per second come to.

Writing a long film takes longer than one frame. Call `frames()` once and spread the writing over several frames: the pictures you hold never change, while the history goes on with new ones.

## How it stays out of the way

A program can also [read every frame back](Engine-runtime-drawing#reading-a-frame-back), but then it waits for the graphics card each time, and gets the picture at its full size. That is fine for a test and too slow for a game. The history lets the card do the work and picks up the result later:

```mermaid
flowchart TD
    Drawn["The frame is drawn"] --> Copy["The card copies it"]
    Copy --> Show["The frame is shown"]
    Show --> Collect["Pictures that are ready<br/>go into memory"]
    Collect --> Due{"Time for the<br/>next picture?"}
    Due -->|yes| Shrink["The card shrinks the copy<br/>and starts sending it"]
    Due -->|no| Next["The next frame"]
    Shrink --> Next
```

*Takeaway:* a picture arrives in memory a frame or more after it was drawn, and the game never waits for it.

At most three pictures can be on their way at once. If the card is so busy that all three still are, the next one is skipped, and the picture before it fills its place.

## The film keeps the game's pace

Time is cut into equal slots, 12.5 per second, and each slot holds one picture. A fast display draws several frames per slot, of which one is kept. When the game is slow and a frame stands for several slots, that picture is repeated. So a film plays at the speed at which the player saw the game, whatever the display.

A repeat lasts one second at most. Otherwise a player who leaves the window alone for an hour would come back to a film of one still picture.

## How small the pictures get

Every picture is divided by a whole number: each block of pixels becomes one pixel with the average color. The history takes the smallest divisor that respects both `longest_side` and `bytes`. A window of 1280 by 800 becomes 640 by 400, and ten seconds of that take 96 MB.

Pixels at the right and bottom that fill no whole block are left out. The pictures in memory are the ones the budget counts. On the graphics card one copy of the window at full size comes on top, about 33 MB for a window of 3840 by 2160.

A film has one size. When the size of the window changes, the history therefore starts again.

## A note that is not in the film

After saving a film a game wants to say so on the screen. If that note were part of the frame, the next film would show it. Hand it to `draw_over` instead, anywhere between `poll` and `end`:

```cpp
runtime.draw_over([&] { draw_note(runtime); });
```

`end` calls the function after the frame was copied for the history, and before it is shown. The player sees the note, and so does a program that reads the frame back for a screenshot. Only the history does not.

The function counts for one frame, so give it again for as long as the note stands. This also means that it can never outlive the session that gave it. A second call in the same frame replaces the first.

## Invariants and contracts

- **The drawn frame is the same** with the history on or off.
- **`keep` with the settings it already has does nothing.** Other settings start the history again. It throws `std::invalid_argument` and changes nothing for a length or rate that is not above zero, more than 600 seconds, more than 100 pictures per second, a `longest_side` below one, or too few bytes for one pixel of every picture.
- **`frames()` may be empty:** when nothing is kept, right after the start, and when the driver refuses the work. In that last case the [log](Work-workbench-log#categories) gets one warning and the game goes on.
- **All pictures have one size** and no transparency, and start with the top row.
- **Inside `draw_over`** you draw, and nothing else: `begin`, `end` and another `draw_over` throw `std::logic_error`, and so does a [scene](Engine-ui-camera-views-drawing) that is left open. A [frame inside a frame](Engine-runtime-drawing#a-frame-inside-a-frame) is allowed.
