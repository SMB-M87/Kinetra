# Letting the computer search for good settings

Dotio's computer player has fourteen numbers that decide how it plays. Which values are best? You cannot compute that, and trying them all takes forever. You can let the computer search: try some, look which ones do well, and try new ones nearby. This page explains the search method the engine has for that, how to use it, and when it stops.

## Table of contents

- [How the search goes](#how-the-search-goes)
- [Asking and telling](#asking-and-telling)
- [Everything between 0 and 1](#everything-between-0-and-1)
- [Settings](#settings)
- [When it stops](#when-it-stops)
- [The same search again](#the-same-search-again)
- [Inside](#inside)

[Experiment](Engine-experiment) · [Documentation index](Home)

## How the search goes

The method is called CMA-ES. Think of a cloud of points over a landscape in which you look for the lowest spot. Each round, or *generation*, goes like this:

1. Throw a handful of points from the cloud. Each point is one set of settings.
2. Measure how good each of them is.
3. Move the cloud toward the better half.
4. Stretch the cloud in the directions that paid off, and make it larger or smaller.

Far from the goal the cloud grows and takes big steps. Near the goal it shrinks. If two settings depend on each other, so that one must go up when the other goes down, the cloud becomes long and slanted along that line. That shape is what makes the method strong.

It suits this work: a handful to some tens of settings, no formula to derive anything from, and scores that contain luck. It only looks at which scores are better, so it does not matter in what unit you measure.

## Asking and telling

The search never plays anything. It proposes, and you measure.

```mermaid
sequenceDiagram
    participant C as Your program
    participant S as CmaEs
    participant X as The runner
    C->>S: ask()
    S-->>C: a generation of candidates
    C->>X: play rounds with each
    X-->>C: results
    C->>S: tell(scores), lower is better
    S-->>C: stopped(), or go on
```

*Takeaway:* how a candidate is measured, and on how many threads, is entirely up to you.

- `ask()` gives the candidates of this generation. Ask twice and you get the same ones.
- `tell(values)` takes the scores in the same order. **Lower is better.** If you want a high score, pass it with a minus sign.
- `stopped()` gives a reason once it is over.

Afterwards `best()` is the best candidate measured, and `mean()` the middle of the cloud. The middle is often the better choice when scores contain luck, since the best one may just have been lucky. Either way, test the winner on new seeds before you believe it.

A candidate that breaks a rule, for example because movers collided, gets a very large but finite score. It then ends last. Infinity is refused.

Kinetra-Lab's [tuning command](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-bench#tuning) works like this, and Dotio trains its [computer player](https://github.com/SMB-M87/Kinetra-Lab/wiki/Dotio-agent-training) with it.

## Everything between 0 and 1

Each setting is a number from 0 to 1 for the search. You translate it to the real range. That way a speed in the hundreds and a factor of 0.01 weigh equally. For a setting that can be 0.001 as well as 10, translate it logarithmically.

A throw can land outside that range. It then bounces back, as light does between two mirrors: 1.2 becomes 0.8, and −0.3 becomes 0.3. So every candidate is a valid one. The search learns from the place where the point ended up, not from where it was thrown.

## Settings

`dimension`, the number of settings, must be given. The rest has a default:

| Setting | Default | Meaning |
| --- | --- | --- |
| `initial_mean` | The middle | Where the cloud starts |
| `initial_step` | 0.3 | How wide it starts |
| `population` | 4 + ⌊3 ln n⌋ | Candidates per generation: 11 for 14 settings |
| `seed` | 5489 | Its own random numbers |
| `max_generations`, `max_evaluations` | No limit | The most you are willing to spend |
| `step_tolerance`, `value_tolerance` | 10^−12 | When it counts as arrived |

A width of 0.3 from the middle covers nearly the whole range in the first generations. That is what you want if you have no idea where the best values are. With a good starting point, choose a smaller one.

The two tolerances are extremely small. With scores that contain luck they are never reached, so **always set a limit** on generations or evaluations.

## When it stops

After each `tell()` these reasons are checked, in this order:

1. `degenerate`: the cloud has become so flat or so wide that further computing would only add rounding errors.
2. `step_size`: the cloud is smaller than `step_tolerance`.
3. `values`: for a number of generations the scores have hardly differed. There is nothing more to gain here.
4. `generations`: the limit was reached.
5. `evaluations`: another generation would exceed the limit.

`values` does not have to mean that you found the best. The search can settle in a hollow that is not the deepest. Starting again from another place or with another seed is up to you.

## The same search again

A seed gives the same candidates every time, to the last bit, on every platform, as long as the compiler does not merge a multiplication and an addition into one operation. On x86-64 that is the default; elsewhere use `-ffp-contract=off`. A copy of the search goes on exactly like the original. Call `ask()` and `tell()` from one thread; measure on as many as you like.

## Inside

The formulas and constants are those of Hansen's tutorial, *The CMA Evolution Strategy: A Tutorial* (2016), table 1, with positive weights only. A few choices are our own:

- **The shape of the cloud** is computed with Jacobi rotations: few lines of code, and precise for small tables.
- **It counts as degenerate** when its longest axis has more than 10^14 times the variance of its shortest. Beyond that the shortest is lost in rounding.
- **The memory of the `values` rule** is 10 + ⌈30 n / λ⌉ generations, with *n* settings and λ candidates per generation. Slow progress along a valley still counts as progress.

The order in which random numbers are drawn is part of the contract. Change it and every earlier search has another outcome. The code is in [cma_es.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/experiment/cma_es.h) and [cma_es.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/experiment/cma_es.cpp), and the [design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-game-theory-tuning#d9-tuning-method) compares the method with others.
