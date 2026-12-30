# The launcher's menu

The start menu shows a card with a picture for each game. Rest on a card and it grows, shows what the game is about and plays a small preview. Click it, and the game starts or shows its scenarios. The menu works alike with a mouse, a keyboard, a controller and a finger, and applications can use it for their own choices too.

## Table of contents

- [A shelf of cards](#a-shelf-of-cards)
- [The selected card](#the-selected-card)
- [Pages within pages](#pages-within-pages)
- [The top bar](#the-top-bar)
- [A panel of your own over the menu](#a-panel-of-your-own-over-the-menu)
- [Showing an error](#showing-an-error)
- [Where things are](#where-things-are)
- [Picture cards](#picture-cards)
- [Limits](#limits)

[Launcher, sessions and overlays](Engine-launcher-overlays) · [Documentation index](Home)

## A shelf of cards

![The launcher: cards, an application's page, a scenario started and the way back](https://github.com/SMB-M87/Kinetra/raw/main/docs/media/ui-launcher.gif)

*The GIF:* the pointer rests on each card; DEMO opens its page of scenarios; DOORWAY starts; SCENARIOS in the settings panel leads back to Demo's page; LAUNCHER returns to the first page.

`LaunchMenu` ([launcher.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/launcher.h)) gets one `LaunchChoice` per game: a name, a description, a picture, and the names of its *configurations*. Those are its scenarios, levels or difficulties. To the menu they are only names; the game decides what number two means.

A game without configurations starts from its card. A game that has them first opens a page with a card for each.

There are four cards to a page. More cards give more pages, with arrows at the sides. The menu takes as many columns as fit while a card stays at least 100 panel pixels wide: one row of four in a wide window, two by two in a tall one. Three stand in one row, because four columns would leave a hole and two would leave one alone.

## The selected card

One card has the focus. The arrows or the controller move it, also across to the next page, and Enter, Space or A starts it.

The selected card is covered by a larger one, the *overlay*, with the whole text and the running preview. It follows the pointer and the focus. A mouse that just lies still does not take the focus back from the keyboard; only a mouse that moves does.

When there are more pages, the overlay opens between the page arrows: that of the first card a little further to the right, that of the last a little further to the left. It never covers an arrow, so both stay whole and clickable.

On a touch screen there is no resting pointer. The first tap shows the overlay, a tap on it starts the game, and a tap beside it closes it.

The overlay fades and slides in over 0.18 seconds, but it can be clicked from the first moment, at its final place. In [calm mode](Engine-ui-theme#calm-mode) it is there at once. If you run the menu in a loop of your own, call `advance` every frame, otherwise it does not move either.

## Pages within pages

A long list of scenarios is easier to choose from in groups. `LaunchChoice::entries` replaces the simple list by cards that you arrange. Each card does one of three things: it starts a configuration, opens a page with more cards, or only tells something.

```mermaid
flowchart LR
    List["The games"] -->|EVO| Page["Evo's page"]
    Page -->|HABITATS| Habitats["Cards that start a world"]
    Page -->|SCHOOLS| Schools["Cards that only inform"]
    Page -->|OPEN WORLD| Start((start))
    Habitats --> Start
```

*Takeaway:* every page is the same kind of shelf, and only a card that starts something leaves the menu.

The menu remembers per game what was chosen last and along which pages. `show_configurations` opens that page again, with the right card selected.

## The top bar

At the left is `< LAUNCHER`, back to the games. In the middle is the name of the page. At the right is EXIT, which only sets `exit_requested()`; the loop around the menu has to act on it. Hide it with `show_exit(false)` where a program cannot end, as in a browser. The M key goes up one page.

An application can show a menu of its own inside the game, for example to choose a map. With `LauncherButton::every_page` the button LAUNCHER then shows on every page and only sets `launcher_requested()`. Your game decides what happens.

## A panel of your own over the menu

An application may want more than cards: a panel in which the player types a name, for example. Give `draw` a function as its last argument, and it draws in the menu's own frame:

```cpp
menu.draw(runtime, message, {}, [&](Runtime &open) { name_panel.draw(open); });
```

The panel lies over the cards, the overlay and the page arrows, and only an error is drawn over it, so an error can always be read. The frame is already open, so the function calls no `begin` or `end`. What it draws belongs to the frame and shows up in a [saved film](Engine-runtime-history), unlike a note drawn with `draw_over`.

The menu only draws the panel and knows nothing of its place. While the panel is open, keep the clicks and keys meant for it away from `update`, or the cards below answer them too.

## Showing an error

A file that cannot be opened has to be reported where the player is. Pass the text to `update` *and* to `draw`. The menu then shows it in an [error panel](Engine-ui-messages#error-panel) at the bottom. If only `draw` knows it, clicks go right through the panel to the cards below. `error_closed()` says that the player clicked it away; then remove your message.

## Where things are

`layout(viewport)` gives the place of every card, arrow and button, and `overlay(viewport)` that of the overlay. The menu draws and picks with the same places. Let tests and tools click there too, and they keep working when the menu changes. A finger gets [larger areas](Engine-ui-sizing#touch-targets) around the same rectangles.

The sizes come from Kinetra's default theme and the colors from the theme of the window. So the menu can be laid out without a window.

## Picture cards

The cards are ordinary widgets of the [UI kit](Engine-ui), in [cards.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/cards.h), so any screen can use them. `picture_card` draws a picture of 16 by 9 with a name and two lines of text, and says whether it was pressed. A name or text that does not fit ends in `...`, so it never runs into the next card. The text is cut at a word and the name [at a letter](Engine-ui-drawing#text-by-its-role), which keeps more of it: two names that differ only near the end are then easier to tell apart.

`card_overlay` draws the larger card over it, one and a half times as wide, with a START button. It stays inside the window; if there is little room, the picture shrinks first. Its name is larger and is cut in the same way, so the menu shows a very long name nowhere in full. It lies on top, so [cover its place](Engine-ui-frame#when-something-lies-on-top) at the beginning of the next frame. To put something of your own in the picture, such as a running preview, pass no picture and draw in the slot that stays free.

## Limits

- The menu throws `std::invalid_argument` for an empty list or name, for a starting choice that does not exist, and for a page that is empty or a card that does nothing at all.
- `show_configurations` and the functions that read a card throw `std::out_of_range` for something that does not exist, and change nothing.
- `exit_requested()` and `launcher_requested()` are never reset. Make a new menu or remember that you handled them.
