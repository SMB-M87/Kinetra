# Why the same seed gives the same run

Start a simulation twice with the same seed and the same input, and you get the same run, to the last bit. That sounds obvious, but it is not: compilers, operating systems and libraries each round a little differently, and one bit is enough to send a crowd another way. This page tells why Kinetra cares, where the differences come from, and what you must not do if you want to keep it that way.

## Table of contents

- [Why it matters](#why-it-matters)
- [Chance without surprises](#chance-without-surprises)
- [Storing a generator](#storing-a-generator)
- [Sine and other functions](#sine-and-other-functions)
- [Checking that two runs are equal](#checking-that-two-runs-are-equal)
- [What breaks it](#what-breaks-it)
- [How far the promise goes](#how-far-the-promise-goes)

[Simulation](Engine-simulation) · [Documentation index](Home)

## Why it matters

A player reports that an enemy got stuck after eleven minutes. If the run can be repeated, you play it again and look at minute eleven. If it cannot, you can only hope.

It also makes strong tests possible. A test can record the result of a run, and any change to it, however small, shows up. And when an experiment compares two settings, you know that the difference comes from the setting.

## Chance without surprises

Kinetra has no random generator of its own. You pass in a `std::mt19937` with a seed. The C++ standard lays down exactly which numbers it gives, so it is the same everywhere.

What the standard does *not* lay down is how to turn those into a number between 0 and 1. `std::uniform_real_distribution` gives different results in different libraries. That is why [random.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/random.h) does it itself, from the raw bits:

- `uniform_unit` gives a value from 0 up to, but never quite, 1. `uniform_between`, `uniform_signed_unit` and `uniform_index` build on it.
- `standard_normal` gives values around zero in the shape of a bell curve.

Every uniform function takes exactly **one** draw. `standard_normal` takes an even number, and how many depends on the draws themselves. This matters when you add a feature: one extra draw shifts everything that comes after it. Give a new feature its own generator, with a seed derived from the main one.

A generator that several threads share needs a lock of your own.

## Storing a generator

A run that continues later needs its generator back at the same place. Writing a `std::mt19937` with `<<` does not travel: each standard library writes it in its own form. What is the same everywhere are the 624 words the generator works with, and `random.h` gives them in two forms:

| | The words | Back to a generator |
| --- | --- | --- |
| Behind it | `last_words` | `engine_after` |
| Ahead of it | `next_words` | `engine_before` |

`store_state` and `restore_state` use the words ahead. Whichever form you choose, the generator that comes back draws the same numbers as the original. Compare their draws or words, not the generators with `==`, which may also look at the library's own bookkeeping.

**Words that no generator can have are refused.** `engine_after` and `engine_before` then return nothing, and `restore_state` throws and leaves your generator as it was. All zeros are refused too, because such a generator would draw zero forever. Do not count on this to find damage: most changed words make another valid generator.

**One detail of the last words.** The low 31 bits of the oldest word affect no draw. For a generator seeded with a number they come back exactly, so `last_words(*engine_after(last))` equals `last`. In words from elsewhere those bits may come back different.

## Sine and other functions

Adding, subtracting, multiplying, dividing and taking a square root are exactly prescribed for floats. Every computer does them the same way. The sine is not. `sinf` differs in the last bit between Linux and Windows, and `atan2f` even between two versions of the same Linux library.

Kinetra's own `sin`, `cos`, `exp`, `atan2` and `asin` in [math.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/math.h) compute in double and round to float once, at the end. A difference in the last bit of a double then disappears in the rounding. In very rare cases, when a value lies almost exactly between two floats, it does not.

For the logarithm and exponential in double there is no larger type to hide in. Where one is needed, `portable_log` and `portable_exp` in [portable_math.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/detail/portable_math.h) build them from the basic operations.

For a length the rule is `std::sqrt` of the sum of the squares, and not `std::hypot`, which differs between libraries too. The simulation holds no `std::hypot`: the time from a goal to its first cell in [distance_field.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/simulation/distance_field.cpp) and the length of a vector in [reservations.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/simulation/reservations.cpp) are both computed this way, on doubles. A test that repeats the engine's arithmetic and compares with `==` computes a length the same way.

## Checking that two runs are equal

Comparing all numbers of two runs is clumsy. A `Fingerprint` turns the whole state of a tick into one number of 64 bits. If the fingerprints of two runs are equal, the runs almost certainly are too; if they differ, the runs surely do. `first_difference()` finds the first tick at which they part. That is where you look for the fault.

It is strict on purpose: `-0.0` and `0.0` give different fingerprints, although they count as equal. It is not made to protect against tampering.

To continue a run later, store its state as text. `exact_text.h` writes a float as its bits, not as a decimal number, so nothing is lost. Each mechanism that remembers something between ticks has a `store_state` and a `restore_state`. [Troubleshooting](Work-workbench#fingerprints-and-snapshots) shows how to use all of this to find a fault.

## What breaks it

- **A standard distribution, `std::log`, or a `std::` float function** in simulation code.
- **`-ffast-math` and its relatives** `-funsafe-math-optimizations` and `-fassociative-math`. They let the compiler rearrange sums. That removes the [carry of small moves](Engine-math-physics-vectors#tiny-moves-that-disappear), breaks the exact signs, and can turn Kinetra's functions back into those of the C library.
- **Fused multiply-add**, a processor instruction that rounds once where two operations round twice. It is used when you compile for a newer processor, for example with `-march=haswell`, unless you add `-ffp-contract=off`.
- **Another order of the bodies.** Removing a body from a world [changes the order](Engine-math-physics-world#what-removing-does-to-the-rest).
- **A step that follows the frame rate** instead of a fixed one.
- **A decision that reads the log, the events or the diagnostics.** Those can be off.
- **A search limited by time** instead of by an amount of work. Kinetra's own searches count positions.

Many small functions live in header files and are compiled with *your* flags, not Kinetra's.

## How far the promise goes

With those conditions, two runs give the same bits on every platform that Kinetra's continuous integration builds. On a machine or compiler outside that set, nobody has checked it. The [simulation tests](Engine-simulation-tests) compare recorded numbers, so a platform that differs shows up there first.
