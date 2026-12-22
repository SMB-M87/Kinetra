# Searching a game for the best move

Tic-tac-toe is easy for a computer: try every move, every answer, every answer to that, and pick the move that turns out best. For larger games the possibilities explode, and the search has to be clever or stop early. This page describes how Kinetra searches a game, how you describe your own game to it, and how it finds the best move within a fixed amount of work.

## Table of contents

- [Two searches](#two-searches)
- [Describing a game](#describing-a-game)
- [Looking ahead: alpha-beta](#looking-ahead-alpha-beta)
- [Stopping in time](#stopping-in-time)
- [Remembering positions](#remembering-positions)
- [Settings and result](#settings-and-result)
- [Seeing what the search saw](#seeing-what-the-search-saw)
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

Can your game cheaply guess which moves are good, such as taking a piece in chess? Then define `move_rank(state, move)`: the move with the highest number is tried first. Rank from the view of the side to move. A better guess lets alpha-beta skip more, and a bad one only costs work: the value and the best move stay the same, and equally good moves still go by the order of `moves`.

## Looking ahead: alpha-beta

Trying everything is wasteful. Suppose you have found a move that gives you 5. For the next move you see that your opponent has an answer that leaves you 3. You need not look at his other answers: this move is already worse. That is *alpha-beta*. It gives the same value as trying everything, with far less work.

`AlphaBetaSearch` does this first one step deep, then two, then three. The best move of a shallow round is a very good guess for the next, and good guesses first is what makes the skipping work.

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

The search stops at `max_depth`, when the game is solved, or when it has visited `node_budget` positions. An iteration that is cut off halfway is thrown away and the last complete one counts. The first always completes, whatever the budget, so there is always a move.

To search until the game is solved or the budget is spent, set `max_depth` to `no_depth_limit`. That suits a small game that always ends. **Give a game that can repeat a position, or that has very long forced lines, a real `max_depth`.** In the first, reading back remembered lines takes time that the budget does not count, so a search can run far longer than its budget suggests. In the second, the search can use up the [memory](Engine-simulation-game-search-slices#how-a-search-can-pause).

Why count positions, and not milliseconds? With a clock a busy computer would look less deep and choose another move. A game could then never be replayed.

Does a search take longer than one frame? Then [spread it over several](Engine-simulation-game-search-slices): it plays the same move.

## Remembering positions

Different orders of moves often lead to the same position. A table remembers what was found, by position *and* depth. The depth belongs in the key because a value found by looking two steps ahead is not the answer to a question about four steps. The newest result always replaces an older one. The table is allocated once, so keep one `AlphaBetaSearch` object for many searches. The function `alpha_beta_search` makes a new one for every call.

## Settings and result

`AlphaBetaSettings` holds `max_depth` (64), `node_budget` (20,000 positions over all iterations) and `table_bits` (16, which means 2^16 entries; at most 24). Two switches, `root_values` (off) and `prune` (on), are for [seeing what the search saw](#seeing-what-the-search-saw).

The result holds the `value`, the `principal_variation` (the best move, the best answer to it, and so on), the `depth` completed, the number of `nodes` visited, and `solved`. That last one is true when no line had to be cut off: the value is then the proven outcome of the game. Otherwise it is an estimate from `depth` steps ahead. For a game that is already over you get its outcome, and no move.

## Seeing what the search saw

A lesson or a debug view wants more than the best move: how close were the others, and how much work did the search avoid?

**How good was every move?** Alpha-beta stops looking at a move once it is worse than the best, so it does not know *how much* worse. With `root_values` on, the result lists each first move with its exact value at the last completed depth, in the order of `moves`. That costs extra positions, so under the same budget the search may look less deep.

**What was skipped?** `cut_branches` counts the moves never looked at, because an earlier move had already decided the position. `table_hits` counts the positions answered from the table. Like `nodes`, both count over all iterations, including one that was cut off halfway.

**What does the skipping save?** With `prune` off the search tries everything: no skipping, no table and no use of `move_rank`. The value and best move are the same at the same depth, and the difference in `nodes` is what skipping and the table save together. Compare at the same completed `depth`; under the same budget both simply stop at about the same count. Give such a search a small `max_depth`.

## Throws and edge cases

- `std::invalid_argument` for a depth of 0, a table above 24 bits, a position that is not over but has no moves, and a value beyond `game_value_limit`.
- Every chain of moves with a depth cost of 0 must end, or the search does not.
- The budget does not limit the first iteration. When most moves have a depth cost of 0, that iteration is a whole round; with `prune` off it tries every combination in it, and a small `max_depth` does not help.
- The line in `principal_variation` can be shorter than the depth, when the table no longer holds the rest of it.
- Use one search object per thread. An exception from your game comes through.

The [game theory design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-game-theory-tuning#the-search) tells how Dotio uses this. For chasing someone through a graph there is a ready-made game: [the pursuit game](Engine-simulation-pursuit).
