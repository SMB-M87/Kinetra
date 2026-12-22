# Letting the player open a file

A player has a replay on the disk and wants to see it again. Dragging it onto the window works, but only for someone who knows that it is possible. Your program can also show the file window that the player knows from every other program. This page explains how you ask for that window, how the answer comes back while your game goes on, and what to do on a computer that has no such window.

## Table of contents

- [Asking and answering](#asking-and-answering)
- [Asking for a file](#asking-for-a-file)
- [Reading the answer](#reading-the-answer)
- [The answer has no sender](#the-answer-has-no-sender)
- [Which dialog appears](#which-dialog-appears)
- [Closing while it is open](#closing-while-it-is-open)
- [Testing it](#testing-it)

[Runtime and rendering](Engine-runtime) · [Documentation index](Home)

## Asking and answering

Somebody may look for a file for a minute. If your program waited for that, its picture would freeze. So asking and answering are two separate moments, with ordinary frames between them:

```mermaid
flowchart TD
    Can{"can_open_file?"} -->|no| Hint["Only tell the player<br/>to drop a file"]
    Can -->|yes| Button["Show a button"]
    Button -->|clicked| Open["open_file: the dialog<br/>appears"]
    Open --> Frames["Frames go on"]
    Frames -->|the player is busy| Frames
    Frames -->|the dialog is gone| Answer["One frame has the answer<br/>in input.file"]
```

*Takeaway:* the dialog never holds up a frame, and its answer arrives like any other input.

## Asking for a file

```cpp
if (runtime.can_open_file() && button_clicked)
    runtime.open_file({"OPEN A REPLAY", {{"Replays", {"txt"}}, {"Every file", {}}}});
```

`can_open_file()` is looked up once, when the window opens, so you may ask it in every frame. Where it says no, show no button and keep the hint about dropping a file.

A request ([file_dialog.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/file_dialog.h)) has a title and a list of **filters**. A filter is a name with the extensions that belong to it, and the player picks one in the dialog. Write an extension without its dot: `txt`, or `tar.gz`. It finds capitals and small letters alike, so `txt` also shows `RUN.TXT`. A filter without extensions shows every file.

`open_file()` returns `false` if a dialog is still open, or if there is none on this computer. It throws `std::invalid_argument` for a filter without a name, and for an extension that starts with a dot or has other characters than letters, digits and `. _ - +`. That is a mistake in the program, so it is reported on every computer, also where no dialog exists.

In a [session](Engine-launcher-overlays-sessions) you have the `Runtime` only while drawing. Remember the click in `advance()`, and ask in the next `render()`.

## Reading the answer

```cpp
if (input.file && input.file->outcome == kinetra::FileOutcome::chosen)
    load(input.file->path);
```

`input.file` is empty in nearly every frame. After a dialog it holds a `FileAnswer` for exactly one frame:

| Outcome | What happened | What comes with it |
| --- | --- | --- |
| `chosen` | The player picked a file | `path` |
| `cancelled` | The player closed the dialog without one | Nothing |
| `failed` | The dialog did not work | `reason`, for people to read |

*Takeaway:* a cancel is not an error; only `failed` deserves a message.

The runtime also writes a failure as a warning in the [log](Work-workbench-log#categories), under `runtime.file_dialog`.

The path is UTF-8 on Windows. On Linux it is exactly the bytes that the file system uses, which are nearly always UTF-8 too. The working directory of your program stays what it was.

## The answer has no sender

Suppose a player opens the dialog in one game, goes back to the menu, and only then picks a file. The answer goes to whoever reads that frame's input, which is now the menu, or even another game. A [dropped file](Engine-runtime-input#what-is-in-it) behaves the same way.

So do not trust that a file is what you asked for. Look at its content before you use it. The filter does not help here either: a player can choose "Every file", and an extension says nothing certain.

Until that dialog is gone, `open_file()` returns `false` in the next game as well.

## Which dialog appears

SDL2, the library that opens the window, has no file dialog. Kinetra therefore uses the one of the system, and needs no extra library to build:

- **Windows** always has one. It runs on a thread of its own.
- **Linux** has small programs for it: `zenity` and `kdialog`. On a KDE desktop Kinetra takes `kdialog` first, elsewhere `zenity`, and the other one if the first is not installed. Without either, or without a screen, there is no dialog.
- **In a browser** there is none; there the page has its own file picker. Other systems have none either.

On Linux the program is started directly, never through a shell. A title or a filter's name is thus only text, whatever quotes or dashes are in it. It is looked for in the full paths of the `PATH`, and never in the folder you happen to be in.

The dialog is a window by itself and does not block yours. The player can click in the game while it is open, and that is why a second request has to be refused.

## Closing while it is open

If your program ends, the dialog goes too. On Linux its program is stopped. On Windows the dialog is asked to close, for at most five seconds, so one that hangs cannot keep your program alive. After a *crash* on Linux nobody is left to do that, and the dialog stays until the player closes it.

One rare case is less exact. A Linux program that ignores the signal `SIGCHLD` cannot see how the dialog ended. Kinetra then goes by what the dialog wrote: a path is a choice, and nothing is a cancel. A dialog that breaks silently looks like a cancel there.

## Testing it

Do not open a real dialog in a test: nobody is there to close it. Let a [scripted input](Engine-runtime-scripted-input) give the answer, with `choose_file(path)`, `cancel_file()` or `fail_file(reason)`. A program that drives a run does it with [`input choose-file`](Engine-control-commands#the-commands) and its two companions.

The dialog itself is tested in Kinetra, by the suite `kinetra_file_dialog`. On Linux a stand-in program plays the part of `zenity`; on Windows the test operates the system's real dialog.
