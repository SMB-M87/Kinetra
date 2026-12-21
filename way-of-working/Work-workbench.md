# Finding out what a run did

An enemy walks through a wall at minute three, or a test fails on a machine you cannot reach. You could add print statements, start again and hope that it happens a second time. Kinetra offers something better: a program that writes down what it does, and runs that can be compared and played again. This page tells which tool answers which question.

## Table of contents

- [Which tool for which question](#which-tool-for-which-question)
- [Reading a log](#reading-a-log)
- [Evidence of a failed test](#evidence-of-a-failed-test)
- [The run log](#the-run-log)
- [Fingerprints and snapshots](#fingerprints-and-snapshots)
- [Run records](#run-records)

[Project overview](Project-overview) · [Documentation index](Home) · [Agent rules](Work-agent-guide)

Subpages: [The run log](Work-workbench-log) · [Fingerprints, snapshots and run records](Work-workbench-records)

## Which tool for which question

```mermaid
flowchart TD
    Q{"What do you want to know?"} -->|"what happened, and when"| L[The run log]
    Q -->|"why a test failed in CI"| E["The evidence the test left"]
    Q -->|"where two runs part"| F["Fingerprints:<br/>one number per tick"]
    Q -->|"the state just before it"| S[A snapshot]
    Q -->|"make it happen again"| R[A run record]
    R -->|"replay names the first<br/>different frame"| F
    F -->|"read around that tick"| L
```

*Takeaway:* start with the log. When the fault has to be repeated or two runs have to be compared, go to records and fingerprints.

The log only watches. No decision in the simulation reads it, so a run gives the same result with any level and any output.

## Reading a log

A log in a file has one line per event, as JSON, with the same keys in the same order each time:

```json
{"tick":12,"frame":3,"level":"warn","category":"runtime.pacer","message":"VSync unavailable; pacing frames by the display's refresh rate","fields":{"reason":"...","frames_per_second":60}}
```

*Tick* is the step of the simulation, *frame* the picture on the screen, *category* the part that speaks. Look for the first trouble and read what stands around that tick:

```sh
grep '"level":"error"' run.jsonl | head -1
jq 'select(.category == "simulation" or (.category | startswith("simulation.")))' run.jsonl
```

The second command shows one part and everything below it.

## Evidence of a failed test

When a test fails in CI, it writes down what it knew: its seed, the last lines of its log, and what the inspector showed of an agent. You can then read why it failed without running it again.

**Reading it.** When the `linux` or `windows` job fails, it keeps the files for 14 days, as `failure-evidence-linux` or `failure-evidence-windows-<MSYSTEM>`:

```sh
gh run download <run id> -n failure-evidence-linux -D evidence
cat evidence/*/evidence.json
```

Each failed case has a folder. `evidence.json` gives the overview, `seed.txt` the seed, `log.jsonl` the log and `inspector.txt` the inspector's rows. There is nothing to download when no failed test wrote anything.

**Writing it.** A test does this when it links `Kinetra::TestArtifacts` and declares a `kinetra::testing::FailureArtifacts` *after* the `RingLogSink` it reads. Give it what you want to see later:

- `seed()` and `log()` for the seed and the log;
- `inspector()` each time the inspector's content changes;
- `file()` for a text of your own, and `copy()` for a file that the run wrote.

It writes when a check failed while it existed, or when an exception ended the case. A test that passes writes nothing.

**Where.** In a folder per case under `$KINETRA_ARTIFACTS`. The files directly in that folder are replaced each time. On your own machine the variable is usually not set, and then nothing is written. Set it to try this out.

## The run log

The log belongs to one run and is passed to whoever writes in it; there is no global log. How to write to it, how to choose what is kept, and what it costs is on [the run log](Work-workbench-log).

## Fingerprints and snapshots

A fingerprint is one number for the whole state of a tick. Two runs that should be the same are compared by those numbers. A snapshot stores the state itself, so that you can go on from there: [fingerprints and snapshots](Work-workbench-records).

## Run records

A record is a run as text: its seed, and everything that was done to it. Replaying one turns a fault you saw once into a test: [run records](Work-workbench-records#run-records).
