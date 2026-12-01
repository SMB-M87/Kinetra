# 0019: A mechanism without game rules lives in the engine, also with one consumer

Status: accepted. Sharpens the boundary of [0009](2026-11-15-decision-0009-core-and-lab.md): which code of Kinetra-Lab belongs in Kinetra, and what a move may change.

## Table of contents

- [Context](#context)
- [Decision](#decision)
- [Consequences](#consequences)

[Directory guide](2026-12-01-decision-index.md) · [Project overview](../../README.md) · [Documentation index](../README.md)

## Context

[ADR 0009](2026-11-15-decision-0009-core-and-lab.md) put the reusable core in Kinetra and the applications in Kinetra-Lab. The rules that followed said that reusable mechanisms belong in Kinetra, and Lab's rule called a mechanism a *candidate* for the engine when two applications need it or it holds no game rules. In practice a mechanism stayed in the application that wrote it until a second application wrote it again.

A survey of Kinetra-Lab on 2026-11-29 ([design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-29-code-structure#problem)) found what that practice left behind:

- Demo, Dotio and i4sim each hold their own run control around `TickClock` (pause, single tick, rate, tick cap) and their own blend of the poses before and after a tick.
- A uniform value from a seeded engine is written once in Dotio, five times in Demo and twice in the capture tool.
- About half of Lab's shared helpers hold no Lab policy.
- Each application holds rule-free code with one user, such as i4sim's sweep over overlapping boxes and Demo's chunk cache, and fills gaps in the engine by hand, such as removing a body.

The classes that the user finds too large hold these mechanisms next to their game rules. On 2026-11-29 the user chose to move everything without game rules into the engine.

## Decision

- **A mechanism that holds no game rule and is an engine topic lives in Kinetra, also when one application uses it.** The engine topics are the layers Kinetra has: simulation, view, runtime and launcher.
- **A game rule is application policy**: world generation, AI decisions, combat, difficulty, spawning, key bindings, label text, fixed rates and the tuning values of one application. A mechanism that holds such a value moves with the value as a parameter; the application passes its own.
- **What is not an engine topic stays in Kinetra-Lab's shared code**: numbers from the command line, the path of the program, JSON readers, image file writers and test helpers. Kinetra takes no new dependency for a move.
- **A mechanism shaped by its one application is made general before it moves.** Its tolerances that depend on the application's unit become arguments, and its engine tests run under translation and at another scale of world units.
- **A move may change the existing public API.** A name or a header may be renamed, split or removed, with Kinetra-Lab and the external-consumer test following in the same stack of pull requests. Kinetra is at version 0.1.0 and promises no stable API.
- **A gap in the engine that an application fills by hand is closed in the engine**, in a pull request of its own, when that application's classes are split.
- **Replacing an application's own mechanism by the engine's is a separate change when it alters a recorded result.** It gets its own pull request, with the results before and after compared, and the user approves the new recording.

Rejected:

- *Two consumers, or an addition to an existing engine type*, the agent's recommendation: the smaller API, but rule-free code stays in one application, where the next application copies it instead of finding it.
- *Proven duplication only*: the smallest change; it keeps the practice that produced the copies.
- *Everything generic, with optional targets for JSON and image files*: it turns the engine into a toolbox and adds two dependencies for code that no simulation needs.
- *Additions only, or a deprecated old form kept for a time*: safe for a consumer nobody knows of, at the cost of two forms of one thing in an engine with two known consumers.

## Consequences

- The engine's public API grows, by roughly 55 functions and types from the survey, each with its own tests and `///` contract. It also changes more often; the external-consumer test and Kinetra-Lab's build guard every change.
- Kinetra-Lab's shared code shrinks to policy: labels, bindings, limits and the helpers that are no engine topic.
- The applications' classes shrink before they are split, and a new application finds a mechanism in the engine instead of in another application.
- A mechanism with one consumer can carry that consumer's assumptions. The guard is the rule above: arguments for unit-bound values, and tests under translation and at another scale.
- Whether something is a game rule is decided per case, in the design document of the change that moves it.
- The work runs in phases, described in Kinetra-Lab's design document and in both roadmaps: first the mechanisms that the applications share, then each application's classes with the mechanisms and engine additions they need.
