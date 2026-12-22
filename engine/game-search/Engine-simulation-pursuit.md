# The pursuit game: hunters chase a fugitive

A few hunters chase one fugitive through a maze. When should a hunter run straight at him, and when should it cut off the way out? This page describes that chase as a game with turns, so that a search can answer the question. It works on any set of places with links between them: a maze, a street map, a graph.

## Table of contents

- [Rounds and speeds](#rounds-and-speeds)
- [Winning and losing](#winning-and-losing)
- [What makes a position good](#what-makes-a-position-good)
- [Searching it](#searching-it)
- [Rules for the caller](#rules-for-the-caller)

[Simulation](Engine-simulation) · [Documentation index](Home)

## Rounds and speeds

`PursuitGame` in [pursuit_game.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/pursuit_game.h) has one evader and one to four pursuers, each at one place. In every round the evader moves first, then each pursuer in turn. A move goes to a linked place or stays put.

Hunters may be faster or slower than their prey. A speed is given in quarters of the evader's speed, from 1 to 16. At 4 a pursuer moves once per round, just like the evader. At 5 it moves five times in four rounds: once, once, once and then twice. At 2 it moves every second round. The extra moves are spread as evenly as possible.

After at most four rounds this pattern repeats. Where you are in the pattern is part of the position, because it decides who moves next.

## Winning and losing

The game ends when a pursuer has caught the evader. What "caught" means is up to you. By default it is standing on the same place, but you can pass a test of your own, such as "can see him".

The pursuers want a low value, the evader a high one. A capture is worth a very large negative number, and a little less negative for every move it took. That is why the pursuers prefer to win quickly and the evader, if he must lose, prefers to lose late. Without it a pursuer that can win anytime has no reason to do it now.

## What makes a position good

A search can look only a few rounds ahead, and a capture is often further away. So it needs an estimate. Distance alone is a poor one: two hunters behind the fugitive are both close, and will never catch him.

What counts more is how much room he has left. The **territory** is the set of all places he can reach before any pursuer. The **exits** are places you mark as ways out, as far as they lie in that territory. A pursuer that blocks a corridor makes both smaller, even without coming closer.

The estimate is a sum with weights: 4 for each place of territory, 16 for each exit, and 1 for each step of distance, up to 8 steps per pursuer. The distance only settles the matter when the rest is equal. You can change the weights in `PursuitEvaluation`. They must not be negative, or the evader could prefer a capture to an open position. `evaluation()` shows the parts for any position, which is useful for a debug view.

## Searching it

The game fits both [alpha-beta](Engine-simulation-game-search) and [Monte Carlo tree search](Engine-simulation-monte-carlo). Only the move that ends a round counts as a step of depth, so the search looks a number of *whole rounds* ahead. Moves come with the most promising first: for a pursuer those that bring it closer to the evader, for the evader those that take him furthest from the nearest pursuer.

For up to 1,024 places the game computes all distances once, when you make it. That takes at most 2 MiB. After that an estimate is much cheaper. On a larger map it computes distances as it goes; the answers are the same.

To play on the same map with other pursuers or weights, use `with_rules()`, which keeps the map and its distances.

For a small map you can even compute the perfect answer for every position beforehand: see [solving a game backwards](Engine-simulation-retrograde).

## Rules for the caller

- Make a position only with `start(evader, pursuers)`, `apply` or `state_at`. The other functions trust it and do not check.
- The capture test must always give the same answer for the same places. The game can be read from several threads if your test can.
- Links work both ways. A link to itself or a repeated link changes nothing.
- Pursuers of equal speed are interchangeable, and the hash uses that, but only when it is the evader's turn. Halfway through a round one of them may have moved and the other not.
- The constructor throws `std::invalid_argument` for a map without places, a link or exit to a place that does not exist, a wrong number of pursuers or speed, a negative weight, and weights so large that an estimate could be mistaken for a capture. A move to a place that is not linked throws as well.
