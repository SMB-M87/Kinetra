# Comparing runs: fingerprints, snapshots and records

You change the steering a little and want to know whether anything else moved. Or you saw a fault once and want to see it again. Both are possible because a run with the same seed goes the same way every time. This page shows three tools that make use of that: a number to compare runs, a file with the whole state, and a recording that you can play again.

## Table of contents

- [One number per tick](#one-number-per-tick)
- [Storing the whole state](#storing-the-whole-state)
- [What a mechanism stores](#what-a-mechanism-stores)
- [When a tick throws](#when-a-tick-throws)
- [Run records](#run-records)

[Finding out what a run did](Work-workbench) · [Documentation index](Home)

## One number per tick

Comparing two worlds with thousands of values is slow and hard to read. A *fingerprint* squeezes all those values into one number of 64 bits. When the values differ, the number practically always does too. So two runs that should be equal are compared with one number per tick, and `first_difference()` tells the first tick where they part.

A state that can do this has a function `fingerprint()`. It adds its values to a `kinetra::Fingerprint` ([fingerprint.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/fingerprint.h)), which looks at their exact bits and works the same on every platform.

Do you want to know which *system* made the difference? `FingerprintHook` takes a fingerprint after each system of a [tick pipeline](Engine-simulation). Switch it on with `on(true)`. Then `tick()` is the fingerprint of the tick and `system(i)` the one after system `i`. Both are empty while it is off, and `system(i)` also when that system did not run. Switching it forgets what it had. Off, it costs one branch per system.

## Storing the whole state

A *snapshot* is the state written to a file, so that you can restore it and go on. The promise is strict: store, restore and go on gives the same fingerprints as going on without stopping.

A type keeps that promise with three functions: `store()`, `T::restored()` and `fingerprint()` ([snapshot.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/snapshot.h)). A stored state begins with one line that says what it is:

```text
kinetra-snapshot 1 <kind> <version> tick <tick> fingerprint <16 hex>
```

`check_restored()` compares the fingerprint of the restored state with the one in that line and refuses when they differ. Reading a line that is damaged, or that names another kind, throws `std::runtime_error`. The *kind* is a word of `a-z 0-9 _ - .`; writing any other throws `std::invalid_argument`. What comes after the line is up to the application; Lab's games describe theirs on their own pages.

Numbers with a fraction are written as the hexadecimal digits of their bits ([exact_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/exact_text.h)), so that they read back exactly the same on every platform. A rounded decimal would be enough to let two runs part.

## What a mechanism stores

Engine mechanisms that change while they run, such as a route follower or a clock, can store themselves with `store_state()` and be filled again with `restore_state()` ([state_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/state_text.h)). For a `Body` and for `SteeringForces` these are free functions. When you use them:

- **The rules are not stored.** A mechanism was built with settings, and those are not in the file. So first build it with the same settings and then restore into it. For a `WeightedGrid` the size is such a setting, and it must match.
- **Anything unexpected is refused** with `std::runtime_error`: a missing value, a word too many, an unknown choice, an index that does not exist, or by default a count above 2^24. When you read a whole state yourself, call `end_line()` after the last value, so that a word too many is noticed.
- **A name or another free text** goes through `text(tag, value)` and comes back with `text(tag)`. The line holds the length in bytes before the text, as in `name 14 Loading dock 2`, so the text may contain spaces and line ends. A text whose length does not match, or is above 2^24 bytes, is refused; a second argument sets another limit.
- **A random generator** is stored as its next 624 words, the same on every platform ([storing a generator](Engine-simulation-determinism#storing-a-generator)).
- **Some things are left out because no result depends on them:** caches (`BoundsCache`, `OverlapSweep`) and the `EventLog`. A `ContactTracker` stores the pairs of its last update only.

## When a tick throws

If the simulation throws an exception in the middle of a tick, the state it leaves behind is the best evidence there is. `write_fault()` writes the last records of the log, then an error record under `simulation.fault` with the text of the exception, and then the snapshot as the exception left it. The application chooses the files.

## Run records

A *run record* is a run as text. It has the seed and the settings, and then, frame by frame, the commands that changed something, with the tick and the fingerprint that each frame reached. `replay()` builds the run anew, gives the same commands and compares. When something differs, it names the first frame where it did.

```text
drive a run over the channel, recording --> see the fault at tick N
replay the record to tick N --> {"replay":"diverged","divergence":{"frame":..,"reason":"fingerprint",..}}
commit the record and a replay test --> the fault stays found
```

*Why by frame and not by tick?* An input takes effect in the next frame. A paused game still takes it, in a frame that computes no tick, and a record by tick would lose it. A frame in which nothing new happened has no line but keeps its number.

In Kinetra-Lab, Demo, Dotio and i4sim record a run that is driven by commands with `--record FILE`, and play it with `--replay FILE --to TICK`. Each keeps one record that CI plays again ([Lab's run records](https://github.com/SMB-M87/Kinetra-Lab/wiki/Shared-diagnostics#run-records)). The format, and how to record and play, is on [Control](Engine-control#run-records-and-replay).

When a replay parts from its record, you know the tick. Read the [log](Work-workbench#reading-a-log) around it, or store a snapshot just before it.
