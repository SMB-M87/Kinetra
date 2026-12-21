# Searching a game

Tic-tac-toe is easy for a computer: try every move, every answer, every answer to that, and pick the move that turns out best. For larger games the number of possibilities explodes, and the search has to be clever or has to stop early. This page describes how Kinetra searches a game, how you describe your own game to it, and how it finds the best move within a fixed amount of work.

## Table of contents

- [Two searches](#two-searches)
- [Describing a game](#describing-a-game)
- [Looking ahead: alpha-beta](#looking-ahead-alpha-beta)
- [Stopping in time](#stopping-in-time)
- [Remembering positions](#remembering-positions)
- [Settings and result](#settings-and-result)
- [Throws and edge cases](#throws-and-edge-cases)

[Simulation](Engine-simulation) · [Documentation index](Home)

## Two searches

There are two ways to look for a good move, and both work on the same description of a game.

- **Alpha-beta** looks at *everything*, up to a certain depth. Its answer is exactly the best move for that depth. Choose it when each position has few moves, so that it can look far enough ahead.
- **[Monte Carlo tree search](Engine-simulation-monte-carlo)** plays many sample games and looks at which first move did best. It promises no exact answer, but it also works when there are far too many moves to try them all.

Both count work and never time, and both break ties by the order in which the game lists its moves. So the same position always gives the same move, on a fast and on a slow computer. The pursuers in Dotio search this way.

## Describing a game

One side wants the outcome as high as possible, the other as low as possible. You write a type with a `State` (a position) and a `Move`, and the functions that `SearchGame` in [game_search.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/game_search.h) asks for:

- `maximizing(state)`: does the side whose turn it is want a high value? The sides need not take turns one by one.
- `moves(state, out)`: the legal moves, always in the same order. Put the likely best first: the search then skips more, and of equally good moves the first wins.
- `apply(state, move)`: the position after a move.
- `terminal_value(state)`: the outcome when the game is over, or nothing while it goes on.
- `evaluate(state)`: an estimate for when the search has to stop halfway.
- `hash(state)`: a 64-bit number that stands for the position.

**The hash must tell apart everything that matters**, including whose turn it is. Two positions with the same number count as the same one. `ZobristKeys` helps: it gives one random-looking key per feature, such as "a knight on c3", and you combine the keys of all features with an exclusive or. The keys are the same on every platform.

**A value must depend on the position alone, not on how you got there.** If your game rewards an early win, the number of moves played is part of the position, and so of the hash.

Values are whole numbers, which avoids rounding. By default every move is one step deep. A game can define `depth_cost` to count differently, for example so that a whole round of three pieces counts as one step.

## Looking ahead: alpha-beta

Trying everything is wasteful. Suppose you have found a move that gives you 5. For the next move you see that your opponent has an answer that leaves you 3. You need not look at his other answers: this move is already worse. That is *alpha-beta*. It gives the same value as trying everything, with far less work.

`AlphaBetaSearch` does this first one step deep, then two, then three. That sounds double, but the best move of a shallow round is a very good guess for the next, and good guesses first is what makes the skipping work.

```mermaid
flowchart LR
    Root["search(game, root)"] --> Iter["iteration at depth d"]
    Iter --> Visit["visit a position"]
    Visit --> Table{"seen at this<br/>depth before?"}
    Table -- "yes, and it decides" --> Back["return"]
    Table -- "no" --> Expand["try the moves,<br/>best guess first"]
    Expand --> Visit
    Iter -- "complete" --> Keep["keep value and line"]
    Keep --> Iter
    Visit -- "budget spent" --> Last["give the last<br/>complete result"]
```

*Takeaway:* the budget and the memory never change what a complete iteration returns, only how many positions it visits and how deep the search gets.

## Stopping in time

The search stops at `max_depth`, when the game is solved, or when it has visited `node_budget` positions. An iteration that is cut off halfway is thrown away and the last complete one counts. The first always completes, so there is always a move.

Why count positions, and not milliseconds? With a clock a busy computer would look less deep and choose another move. A game could then never be replayed, and a fault never found again.

## Remembering positions

Different orders of moves often lead to the same position. A table remembers what was found, by position *and* depth. The depth belongs in the key because a value found by looking two steps ahead is not the answer to a question about four steps. The newest result always replaces an older one. The table is allocated once, so keep one `AlphaBetaSearch` object for many searches. The function `alpha_beta_search` makes a new one for every call.

## Settings and result

`AlphaBetaSettings` holds `max_depth` (64), `node_budget` (20,000 positions over all iterations) and `table_bits` (16, which means 2^16 entries; at most 24).

The result holds the `value`, the `principal_variation` (the best move, the best answer to it, and so on), the `depth` completed, the number of `nodes` visited, and `solved`. That last one is true when no line had to be cut off: the value is then the true value of the game and not an estimate. For a game that is already over you get its outcome, and no move.

## Throws and edge cases

- `std::invalid_argument` for a depth of 0, a table above 24 bits, a position that is not over but has no moves, and a value beyond `game_value_limit`.
- Every chain of moves with a depth cost of 0 must end, or the search does not.
- The line in `principal_variation` can be shorter than the depth, when the table no longer holds the rest of it.
- Use one search object per thread. An exception from your game comes through.

The [game theory design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-game-theory-tuning#the-search) tells how Dotio uses this. For chasing someone through a graph there is a ready-made game: [the pursuit game](Engine-simulation-pursuit).
