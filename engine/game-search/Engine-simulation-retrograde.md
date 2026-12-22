# Solving a small game backwards

A search looks forward from one position and has to stop somewhere. But when a game is small enough, you can do something better: start at the positions where it is over, and work back to every other. At the end you know for each position who wins and how many moves it takes. No estimate, no depth limit.

## Table of contents

- [Working back from the win](#working-back-from-the-win)
- [What you get](#what-you-get)
- [Describing a game for it](#describing-a-game-for-it)
- [The pursuit game, solved](#the-pursuit-game-solved)
- [Throws and edge cases](#throws-and-edge-cases)

[Simulation](Engine-simulation) · [Documentation index](Home)

## Working back from the win

There is an attacker, who wants to reach a won position, and a defender, who wants to prevent that forever. Every position already won gets the value 0: no more moves needed.

Now look one move back. Is it the *attacker's* turn in a position from which one move leads to a win? Then he makes that move, and the value is 1. Is it the *defender's* turn? Then it is lost only when **all** his moves lead to a won position, since he would take any way out. So for the defender the method counts down how many ways out remain. When the last one is gone, the position is lost for him.

```mermaid
flowchart LR
    Won["won positions:<br/>value 0"] --> Queue["queue in order of value"]
    Queue --> Pred["positions one move<br/>before value d"]
    Pred -- "attacker to move" --> Set["value d + 1, queued"]
    Pred -- "defender to move" --> Count["count down his<br/>ways out"]
    Count -- "none left" --> Set
    Set --> Queue
    Queue -- "empty" --> Never["the rest: never"]
```

*Takeaway:* positions are handled in order of their value, so the first win the attacker finds is his fastest, and the last way out the defender loses is his longest delay.

What is still open when the queue is empty can never be won. There the defender escapes forever, for example by running in circles.

This is called *retrograde analysis*. Endgame tables for chess are made this way.

## What you get

`retrograde_analysis` in [retrograde.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/retrograde.h) returns one number per position: how many moves, by both sides together, until the win, if the attacker hurries and the defender delays as well as possible. `retrograde_never` (65,535) stands for "never".

The result takes two bytes per position. While it computes, it needs about eight in total. The time grows in line with the number of positions and moves.

What is that good for? It is a measuring stick. Let a computer opponent play from many positions and compare each of its captures with the perfect one. That is how [Dotio's design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-game-theory-tuning#the-exact-capture-value) measures its pursuers.

## Describing a game for it

The method needs to be able to go through all positions, so they are numbered from 0. A `RetrogradeGame` tells it:

- `state_count()`: how many there are;
- `attacker_won(state)` and `attacker_to_move(state)`;
- `successors(state, out)`: the positions one move further;
- `predecessors(state, out)`: the positions one move back.

**The last two must be exact opposites.** If B follows from A, then A must be among the predecessors of B. The analysis cannot check this, and an error there gives wrong numbers without a warning.

## The pursuit game, solved

[The pursuit game](Engine-simulation-pursuit) can be analyzed directly. A position is then a place for each piece, plus the step within the round. That grows fast: on a map with 158 places, two pursuers of the evader's speed give 3 × 158³, or 11.8 million positions. That was solved in 1.7 seconds. A third pursuer would multiply it by more than two hundred.

`index()` and `state_at()` translate between a position and its number. Two pursuers that swap places count as two different positions. That doubles the table, but it keeps the numbering and the way back simple.

The numbers agree with [alpha-beta](Engine-simulation-game-search): where the table says that a capture takes d moves, a search that looks deep enough finds a capture after d moves too.

## Throws and edge cases

- `std::invalid_argument` for more than 2^32 − 1 positions, for a position that does not exist, and for one that is not won but has no moves.
- `std::overflow_error` when a win takes 65,535 moves or more, and when the number of positions of a pursuit game does not fit.
- A position listed twice counts once.
- Exceptions from your game come through.
