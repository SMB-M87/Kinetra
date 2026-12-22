# Spreading a game search over several frames

A game that runs on one thread has to draw a frame about every 16 milliseconds. An opponent that thinks for half a second in one go freezes the picture for that long. This page describes how to spread one search over many frames, what you can read from it halfway, and why the opponent still plays exactly the move it would have played without the pauses.

## Table of contents

- [One search in slices](#one-search-in-slices)
- [Choosing a slice](#choosing-a-slice)
- [Reading a result halfway](#reading-a-result-halfway)
- [How a search can pause](#how-a-search-can-pause)
- [Invariants and contracts](#invariants-and-contracts)

[Searching a game](Engine-simulation-game-search) · [Simulation](Engine-simulation) · [Documentation index](Home)

## One search in slices

Think of someone who solves a puzzle in the breaks between other work. The puzzle stays on the table, and every break continues where the last one ended. `AlphaBetaSearch` in [game_search.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/game_search.h) works the same way: `start` lays out the puzzle, and each call of `advance` does a limited piece of it.

```cpp
search.start(game, position);

if (search.advance(3000))
    play(search.result().principal_variation.front());
```

The first line runs once, when it is the computer's turn. The other two run once per frame until `advance` returns true: the search is done and the move is played.

```text
frame 1            frame 2            frame 3
start(game, root)
advance(3000)      advance(3000)      advance(3000) -> true
|--d1--|--d2--|--d3 ...|... d3 --|--d4 ...|... d4 --|
               ^                 ^                  ^
   result(): depth 2     result(): depth 3    result(): depth 4, done()
```

*Takeaway:* a slice may end in the middle of a depth. The next slice goes on from there, and `result()` keeps showing the last depth that was completed.

The plain `search(game, root)` is a `start` and one `advance` without a limit. There is only one engine, so slices cannot change the value, the line or the counts.

## Choosing a slice

A slice counts positions, just like the budget, and never time. The same slice is therefore the same work on every computer. It uses all its positions unless the search ends first, so a search of 9,500 positions in slices of 3,000 takes four calls.

How many positions fit in a frame depends on your game: a slow `evaluate` needs a smaller slice. Measure it on the slowest machine you care about.

The slice and `node_budget` are different limits. **The budget decides how deep the search gets, and so what it plays. The slice only decides when it pauses.** To make an opponent stronger, raise the budget; to make the picture smoother, lower the slice.

One kind of work falls outside the count: reading back a remembered line. That is why a game that can repeat a position [needs a real `max_depth`](Engine-simulation-game-search#stopping-in-time) here too.

## Reading a result halfway

`result()` may be read at any moment. It holds the value, line and move values of the last completed depth, while `nodes`, `cut_branches` and `table_hits` count everything so far. So a player who runs out of patience can make the computer move at once, with the best move found up to then.

**Before the first depth completes there is no move yet:** `depth` is 0 and the line is empty. Check that before you play from an unfinished search.

A position where the game is already over also gives `depth` 0 and an empty line, but there `start` finishes the search at once. `done()` tells the two apart.

## How a search can pause

A search is usually written as a function that calls itself for every move ahead. Such a function cannot stop halfway without losing its place. Kinetra keeps that place as plain data in the search object: one record for every move ahead, with the moves still to try. No thread is needed, so it also works in a browser.

It also means that the depth is not limited by the call stack, but by memory. Each record keeps the rest of its line, so twice as long a forced line takes about four times the memory: roughly 200 MB for 10,000 moves and 800 MB for 20,000.

## Invariants and contracts

- **The game must live, unchanged, until the search is done.** The search points to it and does not copy it. Passing a temporary to `start` does not compile. The position is copied.
- `start` drops a search that was still running, and nothing of it reaches the next one.
- `result()` is a reference that the next `advance`, `start` or `search` changes. Copy it to keep it. You may pass a move or the line from it to the next `start`.
- `done()` is also true for an object that never started: there is no work left. A slice of 0 does nothing.
- When your game throws, the exception reaches the caller of `advance`. The search is then done, with the last completed depth, and the object can start again.
- A search can be copied or moved halfway, and goes on where it was. An object that was moved from may only be assigned to or destroyed; its `done()` means nothing.
