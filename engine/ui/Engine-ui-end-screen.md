# The end screen after a round

A round is over. The player wants to know what happened and how to go on. The end screen shows both on a card over the frozen picture: a title, some figures, perhaps a graph, and one button. A game uses it for its result, a simulation for its report.

## Table of contents

- [What is on it](#what-is-on-it)
- [Showing it](#showing-it)
- [Why it does not react at once](#why-it-does-not-react-at-once)
- [Who gets the click](#who-gets-the-click)
- [More buttons beside the action](#more-buttons-beside-the-action)
- [Drawing in the reserved places](#drawing-in-the-reserved-places)
- [Limits](#limits)

[UI kit](Engine-ui) · [Documentation index](Home)

## What is on it

```mermaid
flowchart TD
    Title["Title, with a badge such as NEW RECORD"] --> Subtitle["Subtitle"]
    Subtitle --> Figures["Figures: TIME 1:42, best 1:30"]
    Figures --> Series["Series: a graph, with a picture beside it"]
    Series --> Notes["Notes: small lines of text"]
    Notes --> Action["The action: one button"]
    Action --> Hint["Hint: how to take it"]
```

*Takeaway:* from top to bottom; only the title and the action are always there, and the sections between them may come in any order and number.

You describe the card with an `EndScreen` ([end_screen.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/end_screen.h)). Every word on it is yours. Its sections are of three kinds:

- **`EndFigures`** is a row of numbers with a label. Each can have a line below it that compares, such as "best 1:30", colored for better or worse. On a narrow screen two stand beside each other instead of four.
- **`EndSeries`** is a graph of something over the run, such as health. A `marker` draws a line at one moment. A `view` keeps a frame free beside the graph, in which you draw a picture yourself, such as a replay of the last seconds.
- **`EndNotes`** is small text.

## Showing it

Keep an `EndScreenState`, make a fresh one when the run ends, and call these in every frame:

```cpp
state.advance(real_seconds);
if (ui::end_screen(frame, area, screen, state))
    start_next_round();
```

It returns true when the player takes the action: with Space, Enter or the A button of a controller, by pressing the button, or by clicking anywhere else in the area. Escape and all other keys are left to you.

The rest of the screen gets dark, so the card stands out while you can still see how the run ended. Set `backdrop` to change how dark. The card fades in over a quarter of a second, or at once in [calm mode](Engine-ui-theme#calm-mode).

## Why it does not react at once

A player who dies is usually still pressing something. If the first key counted, the result would be gone before anyone saw it. So for the first half second nothing works. After that only a *fresh* press counts: a key, button or finger that was already down has to come up first. Calm mode does not shorten this lock, because it is a protection and not a decoration.

## Who gets the click

While the screen shows, a click in its area belongs to it, also during the lock. But widgets answer in the order in which you call them. A button that you call *before* the end screen still takes its click first, and would act on the frozen run behind it. So call none of your own widgets inside the area before it.

A panel that must stay usable on top of the end screen covers its place with [`Frame::cover`](Engine-ui-frame#when-something-lies-on-top); the end screen leaves clicks there alone.

## More buttons beside the action

A game may offer "Watch again" beside "Next round". The end screen still draws only the action, but it can make room. Give it an `EndRow` with the widths of your own buttons and the place of the action among them. All of them then stand centered as one row, and `end_screen_layout(...).row` gives the rectangles in which you draw yours.

The kit never shrinks a button. A row wider than the card runs over its right edge, so check your widths on a phone.

## Drawing in the reserved places

`end_screen_layout(frame, area, screen)` gives the place of every part. You need it for your own buttons and pictures, and a test needs it to click.

On a small screen not everything may fit. The button and the hint keep the bottom of the card, and sections that do not fit are left out. Their rectangle then has no size: draw in it only when it has one. On the smallest screens the hint goes too, but the button always stays.

## Limits

- A graph with fewer than two samples draws no line. Samples outside its limits are drawn at the edge.
- A picture beside a graph with a share or proportion that is not a positive number is left out; the rest of the card stays as it is.
- Below 480 logical pixels of width the picture stands above the graph instead of beside it.
