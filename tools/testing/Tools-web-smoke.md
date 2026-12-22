# The browser smoke test

Kinetra also runs in a browser. That something compiles for the web does not mean that a page opens, that its sound stops with its tab, that the picture fits a phone, or that two thumbs work at once. This test opens the built page in a real browser, without a screen, and tries exactly those things.

## Table of contents

- [Does it start](#does-it-start)
- [Does the sound start and pause](#does-the-sound-start-and-pause)
- [Does it fit the screen](#does-it-fit-the-screen)
- [Do two fingers work at once](#do-two-fingers-work-at-once)
- [Running it](#running-it)

[Tools](Tools) · [Documentation index](Home)

## Does it start

[web_smoke.mjs](https://github.com/SMB-M87/Kinetra/blob/main/tools/web_smoke.mjs) serves the folder of a [web build](Engine-runtime-web), opens a small [test page](https://github.com/SMB-M87/Kinetra/blob/main/tests/web_smoke.cpp) in Chromium and waits. The page runs once as a single game and once with the launcher around it. Each must print its `ok` line, and the launcher must show that it cleaned up the game it started. An error in the browser's console fails the test.

The game draws two solids in a [tilted view](Engine-ui-camera-views-drawing), and the near one must hide the far one. In a [lit scene](Engine-ui-camera-views-lit) no face may be black, a block must cast a shadow, the ground must run into the sky without a line, and a [mural](Engine-ui-camera-views-lit-materials#painting-a-mural) on wood must show its colors. The game also keeps its [last frames](Engine-runtime-history), and a kept one must have the color that was drawn.

The drawing runs on a software version of WebGL 2, so the test needs no graphics card. It prints which WebGL version it got.

## Does the sound start and pause

A browser keeps a page silent until the user does something, and the page itself [pauses its sound in a hidden tab](Engine-runtime-web#sound-in-a-tab). The test checks that the sound waits, that hiding and showing the page does not wake it, and that a key does. After that, hiding the page must pause the sound and showing it must bring it back.

Playwright, which drives the browser, keeps its own pages visible. Most of these checks therefore only tell the page that it is hidden. That also allows turns faster than a person can make: the check `visibility` hides and shows the page at once, and also before there is any sound. The check `hidden tab` does it for real. It starts a second, full Chromium, puts another tab in front, and measures that the frames and the sound both stand still, twice.

## Does it fit the screen

On a phone the browser's bars slide in and out, and the visible part of the page changes size. A canvas that takes the wrong one of the two sizes disappears behind the address bar. The test imitates a Pixel 7, upright and on its side, with the bars shown and hidden. Each time the canvas must lie inside the visible part, centered, with as many pixels as it shows and nothing to scroll. On desktop sizes it must fill the window.

An imitated phone has one shortcoming: it changes both sizes together, while a real phone lets them differ. So the test also pretends that gap, with a visible part that is smaller than the page and scrolled, as when a keyboard is open. The canvas must then cover exactly the visible part. And without the browser's `visualViewport`, which tells that part, it must fill the window. A real phone remains the final check.

## Do two fingers work at once

A game on a phone is played with two thumbs: one holds the stick, the other taps. The test puts one finger on the move stick and lets another tap, and then holds the PLACE button while a third taps. Every touch must have its effect within three frames after the page received it. How long the browser itself took to deliver a touch is printed but not judged, because the page has no say in that.

Two more things must hold. No pretend mouse click may reach the page beside a touch, or one tap would count twice. And the canvas must keep every touch to itself, so that no browser gesture starts, such as zooming, refreshing or a long-press menu. The tap beside a held stick runs a second time on a processor slowed down four times, to see the numbers of a slower phone.

## Running it

```sh
node tools/web_smoke.mjs build-web
```

One run does all four parts on the folder you name. It needs the `playwright` package and its Chromium. CI installs them at a fixed version, in the `web` job; on your own machine, run it from a folder where `playwright` can be found.
