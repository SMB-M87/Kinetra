# Showing statistics, messages and errors

A running game has things to say: how fast it runs, that a file was saved, that something went wrong. Each kind needs its own place and its own voice. A number must be there without shouting, a message must go away by itself, and an error must stay until someone has read it.

## Table of contents

- [Which one to use](#which-one-to-use)
- [Status strip](#status-strip)
- [Message card](#message-card)
- [Lines of text over the world](#lines-of-text-over-the-world)
- [Error panel](#error-panel)
- [Limits](#limits)

[UI kit](Engine-ui) · [Documentation index](Home)

## Which one to use

| You want to show | Use | It goes away |
| --- | --- | --- |
| Numbers that keep running | The status strip | Never |
| Something that just happened | The message card | By itself, after 4 seconds |
| An error, on a screen with text lines | Error lines | When you stop drawing it |
| An error, on a screen without room | The error panel | When the player closes it |

*Takeaway:* the strip and the card are the newer, calmer style; plain text lines are still used by Demo, Dotio and Evo.

## Status strip

The strip is one panel at the bottom left with counters, such as `Throughput 201 / 200`. You give it rows of items, each with a name, a value and, if you like, a colored dot for a state such as "Running". Every row starts a new line. When a line gets wider than allowed, it wraps, so a phone shows more lines instead of smaller letters.

It works in two steps, in [status_strip.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/status_strip.h). `status_strip_layout` computes where everything goes, without a window. `draw_status_strip` draws that. Between the two you can use the places yourself: i4sim hangs a small meter under one of its values, and explain cards over the items.

A name and a value that do not fit beside each other are shortened with `...`; the name keeps at least half of the room.

## Message card

A message such as "Saved" with a line of detail appears at the top center, with an exclamation mark in a circle. It stays for 3 seconds and then fades in 1. In [calm mode](Engine-ui-theme#calm-mode) it disappears without fading.

You keep the moment at which the message came. Each frame, `message_opacity(age, motion)` says how visible it still is, `message_card_layout` where it goes, and `draw_message_card` draws it.

## Lines of text over the world

The simplest way to say something is a line of text over the picture. [hud_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/hud_text.h) holds one style for it, so that all applications do it alike: yellow numbers on the lowest lines of the window, and red errors directly above them.

`draw_line` draws one line, counted from the bottom. `draw_error` wraps a long message to the width of the window and returns how many lines it took, so you know where the next text can go. If the message needs more lines than you allow, it ends in `...`.

Use these functions and their colors rather than your own red. An error should look the same everywhere.

## Error panel

The launcher's menu has no free lines, so an error there gets a panel at the bottom of the window ([error_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/error_view.h)). It is as high as the message needs, up to the whole window. A longer message scrolls with the wheel, so no part of it is out of reach.

You keep the message and how far it is scrolled. In every frame `error_panel::update` tells you three things: the new scroll position, whether the pointer is on the panel, and whether the player clicked the cross. While the pointer is on it, keep clicks away from what lies below. When the cross was clicked, remove your message.

If something at the bottom must stay in reach, such as a row of buttons, name that rectangle in every call. The panel then sits above it, unless the message is too long for that.

## Limits

- An empty message draws nothing, and so does a window too small for a title bar and one line.
- Wrapping throws `std::invalid_argument` for a width that is not positive. A word longer than a line is cut between two letters.
- The lines of text over the world and the text in the error panel have fixed colors, outside the theme.
