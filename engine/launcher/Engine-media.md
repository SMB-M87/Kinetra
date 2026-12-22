# Filming the shared menu and panels

Five short films show the menu and the panels that all applications share. This page is for whoever has to make them again after a change. It tells which film a change makes out of date, how to record it, and what to look at before you commit it.

## Table of contents

- [Where they are](#where-they-are)
- [Which GIFs a change makes stale](#which-gifs-a-change-makes-stale)
- [Refreshing the GIFs](#refreshing-the-gifs)
- [How they are recorded](#how-they-are-recorded)

[Documentation index](Home) · [Project overview](Project-overview#shared-ui)

## Where they are

The films are in [docs/media](https://github.com/SMB-M87/Kinetra/tree/main/docs/media): `ui-launcher.gif`, `ui-settings.gif`, `ui-debug-menu.gif`, `ui-debug-layers.gif` and `ui-inspector.gif`. The [README](Project-overview#shared-ui) shows them all, and each also stands on the page that explains its part, below [launcher, sessions and overlays](Engine-launcher-overlays). Keep the names the same: a test in Kinetra-Lab checks them.

Kinetra has no game of its own. The films therefore show Kinetra-Lab's Demo, recorded by Lab's [capture tool](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-capture).

## Which GIFs a change makes stale

GIFs are made again only when the user asks ([rule](Work-agent-guide#repository-documentation)), not after every change that alters what they show. If they are, take the ones for which a row below applies, and commit no others: on another computer a few pixels can differ for no reason.

| A change to | Makes stale |
| --- | --- |
| The menu, the launcher's loop or the requests of a session | `ui-launcher` |
| The settings panel or the toolbar | `ui-settings`, `ui-inspector` |
| The debug menu or its rows | `ui-debug-menu`, `ui-debug-layers` |
| The inspector or the graph of the frame times | `ui-inspector` |
| The font, the theme, or how the window draws | All five, and [Lab's own pictures](https://github.com/SMB-M87/Kinetra-Lab/wiki/Media#which-captures-a-change-makes-stale) |

*Takeaway:* a change to the look touches everything, a change to one panel only the films in which that panel appears.

A change that alters only Demo, such as its scene or its colors, does not need new films here. They are about the shared parts and catch up the next time.

## Refreshing the GIFs

Record in Kinetra-Lab, with the Kinetra branch of your change in `external/Kinetra`. The films then show the engine as your branch makes it:

```sh
# In Kinetra-Lab, with external/Kinetra checked out at the Kinetra branch
cmake --preset graphics
cmake --build --preset graphics --target kinetra_capture
tools/capture/capture_media.sh build-graphics ui-settings ui-inspector   # the stale GIFs
```

The script needs ffmpeg and writes into `external/Kinetra/docs/media`. **Look at every film before you commit it.** A script that clicks in the wrong place still makes a film, only of the wrong thing. Commit them in the pull request for Kinetra; Lab needs none of its own for them.

The scripts find a row by its label. When a label is renamed, the recording stops, so change the script in Lab along with it.

## How they are recorded

- **A scripted player** drives the real launcher and the real Demo. The pointer, the rings of a click and the pictures of keys are drawn over the frames afterwards.
- **The size** is 960 by 540 at 15 frames per second, every fourth frame of a run at 60. Each film is about 1 MB or less.
- **Always the same.** The seed is 42 and the steps are fixed, so two recordings on one computer are equal.
- **The frame times are not real.** The recording counts every frame as [1/60 second](Engine-runtime-pacing#seeing-the-frame-times), so the graph is always flat. A real run shows its own.
