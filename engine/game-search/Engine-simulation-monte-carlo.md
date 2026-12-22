# Choosing a move with Monte Carlo tree search

Sometimes a position has so many moves that looking at all of them is out of the question. Then you can do what a gambler would do: play a lot of games from here, and see which first move wins most often. This page describes how Kinetra does that, and how something so full of chance still gives the same answer every time.

## Table of contents

- [One iteration](#one-iteration)
- [Trying the good and the unknown](#trying-the-good-and-the-unknown)
- [Chance that repeats](#chance-that-repeats)
- [From value to reward](#from-value-to-reward)
- [Settings and result](#settings-and-result)
- [Throws and edge cases](#throws-and-edge-cases)

[Simulation](Engine-simulation) · [Documentation index](Home)

## One iteration

`MonteCarloSearch` in [monte_carlo_search.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/monte_carlo_search.h) works on the same [description of a game](Engine-simulation-game-search#describing-a-game) as alpha-beta, except that it does not use the hash. It builds a tree of positions, one new position per round:

```mermaid
flowchart LR
    Root["search(game, root, random)"] --> Select["select: walk down along<br/>the most promising moves"]
    Select --> Expand["expand: try the next<br/>untried move"]
    Expand --> Playout["play out: go on for a while<br/>and see how it ends"]
    Playout --> Backup["back up: add the result<br/>to every position on the way"]
    Backup -- "iterations left" --> Select
    Backup -- "budget spent" --> Result["the most visited first move"]
```

*Takeaway:* good moves are visited more and more often, so in the end the most visited move is the best one found.

With enough iterations the most visited move tends to the move that alpha-beta would find. How many is enough depends on the game, and the search cannot tell you.

## Trying the good and the unknown

On the way down there is a choice at every position. Take the move that did best so far, or one that was hardly tried and might be better? The score for that adds two things: the average result of the move, and a bonus that grows as long as the move is neglected. This is known as *UCT*. The setting `exploration` is the weight of the bonus. More of it means more curiosity.

When it is the opponent's turn, the search takes the move that is best for the opponent.

## Chance that repeats

The search has no random numbers of its own. You pass in a generator with a seed, best one that only this search uses. Then the search does not disturb the chance in the rest of your simulation. With the same seed you get the same move, on every platform, and the generator is left in the same state.

Three things make that work. A random playout takes exactly one draw per move. Equal scores go to the move that comes first in the game's order, and so do equal numbers of visits. And the logarithm in the score is computed by Kinetra itself, because the standard one can differ in the last bit.

A game may also steer the playouts itself: with `playout_move` it says which move to play, for example always one step closer. Such a playout draws nothing at all.

## From value to reward

The search works with rewards from 0 to 1, seen from the side that wants a high value. The values of your game are stretched onto that range between `reward_low` and `reward_high`; what lies beyond is cut off. The defaults, −1 and 1, suit a game that you win or lose. If your values are much larger, set these, or every win looks the same. A game can also supply its own `reward`.

## Settings and result

`MonteCarloSettings` holds:

- `iterations`: 5,000. This is the budget.
- `playout_depth`: 0. A new position is then not played out but evaluated on the spot. That works well when your `evaluate` is good.
- `exploration`: the square root of 2, the usual value for rewards from 0 to 1.
- `reward_low` and `reward_high`: −1 and 1.

The result gives every first move with its number of visits and average reward, so you can add some variation yourself before you choose. It also names the `best` move, the most visited line, and the average reward. A position that is already over gives no moves, only its reward.

As with alpha-beta, keep one `MonteCarloSearch` for many searches, because it keeps its storage. The function `monte_carlo_search` allocates each time.

## Throws and edge cases

- `std::invalid_argument` for 0 iterations, a negative or nonfinite `exploration`, and a `reward_low` that is not below `reward_high`.
- The same for a position that is not over but has no moves, and for a reward outside 0 to 1.
- A random playout handles at most 2^24 moves in one position.
- One object per thread. Exceptions from your game come through.
