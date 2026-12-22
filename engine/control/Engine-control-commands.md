# Control's commands and their answers

A program that drives a run sends one line of text per command, and gets one line of JSON back. This page lists the commands, shows what the answers look like, and explains how a game adds commands of its own, so that an agent can not only operate the game but also play it.

## Table of contents

- [A short session](#a-short-session)
- [The commands](#the-commands)
- [A game's own commands](#a-games-own-commands)
- [How a run ended](#how-a-run-ended)
- [Values in JSON](#values-in-json)
- [What a command may contain](#what-a-command-may-contain)

[Control](Engine-control) · [Documentation index](Home)

## A short session

```text
> list
{"ok":true,"tick":0,"command":"list","rows":[
  {"id":"lab.world.count","label":"COUNT","kind":"button","value":"3","ops":["set"]}, …]}
> set lab.world.count 7
{"ok":true,"tick":0,"command":"set","old":{…,"value":"3",…},"id":"lab.world.count",…,"value":"7",…}
> step 3
{"ok":true,"tick":3,"command":"step","ticks":3}
> fly
{"ok":false,"tick":3,"command":"fly","error":"no command fly"}
```

Real answers have no line breaks; here one is folded and parts are left out. Every answer says whether it worked (`ok`), at which tick, and which command it answers. Then come the keys of that command. A command that fails says why in `error`, and changes nothing.

An empty line, or one that starts with `#`, gets no answer.

## The commands

Thirteen commands are built in:

| Command | What it does | What the answer adds |
| --- | --- | --- |
| `list` | All rows of the debug menu that have an id | `rows` |
| `get <id>` | Read one row | The row |
| `set <id> <value>` | Change a row: `on` or `off`, or a whole number | `old`, then the row as it is now |
| `do <id>` | Do what a click on the row would do | `id` |
| `pause`, `resume` | Stop time, let it run | `paused` |
| `step <n>` | Run n ticks | `ticks` |
| `run-to <tick>` | Run to that tick, then pause | |
| `inspect <object>` | What the inspector knows of an object | `object`, `title`, `groups` |
| `input <event>` | Press a key, move the mouse | `event` |
| `log-level [<category>] <level>` | Say more or less in the log | `level` |
| `outcome` | Has the run ended, why, with which score | `ended`, `reason`, `numbers` |
| `quit` | End the run | |

**The rows** are those of the debug menu, the same ones a person clicks. Each has an id such as `demo.simulation.ups`: the lab, the section and the name. `ops` tells what you can do with it, `do` or `set`. Setting a check that is already on does nothing.

**Waiting commands.** `step` and `run-to` answer only when their ticks have run. Commands sent after them wait too. So a `get` behind a `step 3` reads the state after those three ticks. `run-to` runs at the normal speed of the run, and refuses a tick that has already passed.

**Input** knows these events: `press`, `release` and `tap` with the name of a key; `button-down`, `button-up` and `click` with `left` or `right`; `move <x> <y>`; `scroll <notches>`; `type <text>`; `drop <path>` for a file dropped on the window; `choose-file <path>`, `cancel-file` and `fail-file <reason>` for the answer of a [file dialog](Engine-runtime-file-dialog); and `lose-focus`. The event acts in the next frame.

**Inspecting** gives groups of rows. Each has a text for people and a `value` for programs: a number, true or false, `[x, y]` or a string. It is `null` if there is only text.

## A game's own commands

Operating the menu is not playing. For that an agent must see the game, and act in it. Take a game in which it must know its health and the enemies nearby:

```cpp
target.commands.push_back({.name = "observe", .query = [&](std::span<const std::string_view>) -> kinetra::ControlValue {
    return kinetra::ControlObject{{"health", health}, {"enemies", kinetra::ControlArray{kinetra::ControlObject{{"x", 1.5}}}}};
}});
target.outcome = [&] { return kinetra::ControlOutcome{.ended = dead, .reason = "died", .numbers = {{"seconds", seconds}}}; };
```

Now `observe` answers `{"ok":true,"tick":T,"command":"observe","data":{"health":3,"enemies":[{"x":1.5}]}}`.

There are two kinds, and a command is exactly one of them:

- a **query** reads, and returns data;
- a **run** acts, such as walking or shooting. If it throws, the command fails with that reason.

The difference matters for [replaying](Engine-control-records). Whatever changes the run is written down, and a query is not. An agent that looks around before each move would otherwise fill the record with lines that replay nothing. So a query must never change anything: the replay would miss that change.

A name consists of lower-case letters, digits and hyphens, and may not be one of the thirteen.

## How a run ended

Every game ends differently, but an agent asks each the same question: is it over, why, and how did it go? `outcome` answers it:

```text
{"ok":true,"tick":T,"command":"outcome","ended":true,"reason":"died","numbers":{"seconds":12.5}}
```

The game chooses the word for the reason and the names of its scores. All scores are numbers of the same kind (`double`), which count whole things exactly up to 2^53. A program in the same process does not need the text: it calls `ControlTarget::outcome` and asks for `number("seconds")`. The [episode runner](Engine-control-episodes) works like that.

## Values in JSON

A query does not write text; it builds a `ControlValue`. That is a tree of the kinds JSON knows: nothing, true or false, numbers, strings, lists and objects. The engine turns it into text, so the result is always correct JSON, with the same characters on every platform.

`parse_json()` reads such text back. Then `at("health")` gives a field and `integer()`, `number()`, `text()` and so on give its value. They throw when the kind is different. `find()` returns nothing for a missing field instead of throwing.

Some rules surprise people:

- **A key may appear only once** in an object. A command whose answer names one twice fails.
- **A number that is not finite** is written as `null`.
- **A single character is refused** by the compiler. Otherwise `'a'` could quietly become `true` or a number.
- **Whole numbers are 64 bits.** Anything larger is read as a real number.
- **Reading is strict**: one value, nothing after it, at most 64 levels deep. An error names the position.

## What a command may contain

A command is one line without control characters, except a tab. That way it always fits on one line of a run record. Numbers use a point, whatever the language of the computer.

The commands are in [interpreter.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/interpreter.h), the values in [value.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/value.h).
