# Playing many rounds to compare players

Is one computer player better than another? One round says nothing: it may have had luck. You need many rounds, each with another seed, all played to the end, with the score of each. The episode runner does that. You bring the game and the player; it plays the rounds, several at once, and keeps a recording of each.

## Table of contents

- [An example](#an-example)
- [The player](#the-player)
- [Looking ahead](#looking-ahead)
- [Who moves time](#who-moves-time)
- [The time limit](#the-time-limit)
- [The recording](#the-recording)
- [The same result on every machine](#the-same-result-on-every-machine)
- [When it refuses](#when-it-refuses)

[Control](Engine-control) · [Documentation index](Home)

## An example

An *episode* is one round, from start to finish. Here Dotio is played by a player that follows fixed rules. It decides ten times per second, every 6 of the 60 ticks, and a round lasts at most twenty minutes:

```cpp
struct DotioEpisode final : kinetra::EpisodeRun { /* target(), frame(), fingerprint(), header() */ };
const auto results = kinetra::run_episodes(
    [&](std::uint64_t seed) { return std::make_unique<DotioEpisode>(seed, difficulty); },
    [&](std::uint64_t) { return RulePlayer(weights); },
    {.seeds = {1001, 1002}, .tick_cap = 20 * 60 * 60, .decision_ticks = 6, .jobs = kinetra::default_jobs()});
```

Three things go in: how to make a round, how to make a player, and the settings. For each seed one `EpisodeResult` comes out:

- `outcome`: how it ended, with the scores;
- `capped`: whether the time was up before the round had ended;
- `ticks` and `decisions`: how long it took;
- `fingerprint` and `record`: the last state, and the [recording](Engine-control-records) as text.

## The player

A player, called a *policy*, is a function that is called once per decision. It gets a *channel* and uses the same [commands](Engine-control-commands) as an agent on a socket. Dotio's player reads `channel.ask("observe").at("data")` and acts with `channel.execute("go 1 0")`.

- `ask(line)` returns the answer as data, and throws when the command fails.
- `execute(line)` returns the answer as text, also when it fails.
- `query(line)` returns the data of one of the game's own queries, such as `observe`, without turning it into text and back. It is the fast way for a player that looks thousands of times per move. The values come raw: a `2.0` stays a fraction, where `ask` gives the whole number 2.

No socket is involved, so this works in a browser too. What a player does with commands alone, it can also do over a socket; [looking ahead](#looking-ahead) it can do only here.

Each episode gets its own player. They run on several threads, and a shared player would have to guard its memory. It also makes sure that a result depends only on the seed.

## Looking ahead

A chess player tries a move in their head before touching a piece. A policy can do the same: it asks its channel for a *branch*, a copy of the round as it stands, tries the move there and throws the copy away.

```cpp
const auto branch = channel.branch(dice);
branch->ask("go 1 0");
branch->ask("step 60");
const auto then = branch->query("observe");
```

Nothing done in a branch reaches the real round: not its time, its state, its result or its recording. A branch is a channel like any other, so it can branch again.

The copy rolls new dice, starting from the number you pass. With the real dice, a player would see the future by accident; now it knows the rules and not its luck. `seed()` in a branch still gives the seed of the episode.

The time limit does not stop a branch, so the player decides how far it looks. And only the game knows how to copy its state: it does so in `EpisodeRun::branch(dice)`. A game that leaves that out plays as usual, and throws when a player asks for a branch.

## Who moves time

```mermaid
flowchart TD
    Start["Make round and player;<br/>the round is paused"] --> Ended{"Has it ended?"}
    Ended -->|yes| Done["Result"]
    Ended -->|no| Cap{"Time up?"}
    Cap -->|yes| Capped["Result, capped"]
    Cap -->|no| Decide["The player decides"]
    Decide --> Moved{"Did time move?"}
    Moved -->|no| Step["Step decision_ticks,<br/>not past the cap"]
    Moved -->|yes| Ended
    Step --> Ended
```

*Takeaway:* the player only has to decide. If it does not move time itself, the runner does.

The round is paused, and time moves only through commands. That is why the recording is complete: it replays like any other session.

A player may also `step` itself, to wait longer after one decision than after another. Use `step` for that and not `run-to`, which works only if the round's `frame()` can also run at normal speed.

If the round ends in the middle of a step, it stops at that very frame. The answer to that `step` still names the number of ticks that were asked for.

## The time limit

`tick_cap` is a tick, counted from zero, not a length. A round that starts at or after that tick ends at once, capped. The runner never steps past it. A player that steps itself can, and then `ticks` is higher than the cap.

A round that has already ended at its start asks its player nothing.

## The recording

Every episode is recorded, unless you set `record = false`. It is a sparse record with a checkpoint every 60 ticks (`checkpoint_ticks`), since many rounds would otherwise take a lot of space. What the player only looked at is not in it.

If the game already did something with `executed`, that keeps working beside the recorder.

## The same result on every machine

The results come in the order of the seeds, whatever order the rounds finished in. One thread or eight: the results are the same, and so are the recordings. The only condition is that the game and the player depend on nothing but the seed.

The threads come from [Experiment's runner](Engine-experiment#the-runner). If several episodes throw, you get the exception of the earliest seed in the list.

## When it refuses

- **Wrong settings**: a cap, a decision length or a number of threads of zero. The cap has no default, so you must choose one.
- **An incomplete game**: it needs time control, a tick and an outcome.
- **Time that stands still**: if a frame runs no tick while a step is waiting, or a whole decision moves no time, the runner stops with an error. Otherwise it would hang forever.

For comparing the scores of two players, go on to [Is the candidate better?](Engine-experiment-statistics). The code is in [episodes.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/episodes.h) and [episodes.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/control/episodes.cpp).
