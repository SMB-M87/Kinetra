# Architecture decisions 0001 to 0020

The architecture decision records (ADRs) that Kinetra kept in `docs/decisions/` until 2026-12-01. They preserve the context and trade-offs behind its boundaries: what was decided, which alternatives were rejected and why. Since 2026-12 a decision is recorded in the *Decisions* of its pull request, whose description becomes a design document in this wiki, and a rule that keeps holding is written into the current documentation: the [architecture](../architecture.md), the [conventions](../conventions.md) and the [engine contracts](../README.md#engine-contracts).

## Table of contents

- [Decision index](#decision-index)
- [Reading](#reading)

[Project overview](../../README.md) · [Documentation index](../README.md)

## Decision index

| ADR | Decision | Status |
| --- | --- | --- |
| [0001](2026-11-15-decision-0001-independent-2d-foundation.md) | Independent 2D engine and simulation modules | Historical; the repository boundary is now [0009](2026-11-15-decision-0009-core-and-lab.md); the platform line amended by [0020](2026-11-30-decision-0020-windows-supported-with-gcc-and-clang.md) |
| [0002](2026-11-15-decision-0002-camera-driven-terrain.md) | Seeded procedural terrain residency | Historical; the terrain is application code in Kinetra-Lab ([0009](2026-11-15-decision-0009-core-and-lab.md)) |
| [0003](2026-11-15-decision-0003-sandbox-navigation-and-population.md) | Sandbox routes and player-active procedural agents | Historical; planner ownership superseded by [0008](2026-11-15-decision-0008-public-engine-and-consumers.md) |
| [0004](2026-11-15-decision-0004-sandbox-application-boundaries.md) | Separate sandbox session policy from input and rendering | Historical; the sandbox lives in Kinetra-Lab ([0009](2026-11-15-decision-0009-core-and-lab.md)) |
| [0005](2026-11-15-decision-0005-sandbox-agent-lifecycle.md) | Keep sandbox agent lifecycle state together | Historical; the sandbox lives in Kinetra-Lab ([0009](2026-11-15-decision-0009-core-and-lab.md)) |
| [0006](2026-11-15-decision-0006-variants-and-dotio-port.md) | Variants and Dotio boundaries | Historical; session ownership amended by [0008](2026-11-15-decision-0008-public-engine-and-consumers.md) |
| [0007](2026-11-15-decision-0007-module-tests-and-streamed-dotio.md) | Module tests and streamed Dotio world | Historical; Dotio lives in Kinetra-Lab ([0009](2026-11-15-decision-0009-core-and-lab.md)) |
| [0008](2026-11-15-decision-0008-public-engine-and-consumers.md) | Public engine mechanisms and independent consumers | Accepted; repository placement and packaging superseded by [0009](2026-11-15-decision-0009-core-and-lab.md) |
| [0009](2026-11-15-decision-0009-core-and-lab.md) | Separate core library from Lab consumers | Accepted; launcher ownership superseded by [0010](2026-11-15-decision-0010-generic-launcher-in-core.md); what belongs in the core amended by [0019](2026-11-29-decision-0019-mechanisms-without-game-rules.md) |
| [0010](2026-11-15-decision-0010-generic-launcher-in-core.md) | Generic launcher in Kinetra | Accepted; amended by [0014](2026-11-18-decision-0014-session-navigation-requests.md) |
| [0011](2026-11-15-decision-0011-weighted-navigation-and-priority-steering.md) | Weighted navigation and priority steering | Accepted |
| [0012](2026-11-18-decision-0012-traffic-admission.md) | Occupancy-aware traffic admission | Accepted |
| [0013](2026-11-18-decision-0013-settings-overlay-in-kinetra.md) | Settings overlay in Kinetra, built from application rows | Accepted |
| [0014](2026-11-18-decision-0014-session-navigation-requests.md) | Session navigation requests and configurable launcher bindings | Accepted; amends [0010](2026-11-15-decision-0010-generic-launcher-in-core.md) |
| [0015](2026-11-20-decision-0015-include-layout.md) | Include layout by layer and one directory rule | Accepted |
| [0016](2026-11-26-decision-0016-predictive-passing.md) | Predictive passing shares geometry | Accepted; plan lifecycle amended by [0017](2026-11-27-decision-0017-passing-coordinator.md) |
| [0017](2026-11-27-decision-0017-passing-coordinator.md) | A passing coordinator for applications without factory rules | Accepted; amended by [0018](2026-11-27-decision-0018-stall-remedies-in-the-engine.md) |
| [0018](2026-11-27-decision-0018-stall-remedies-in-the-engine.md) | Stall detection and remedies in the engine, and i4sim on the passing coordinator | Accepted; amends [0017](2026-11-27-decision-0017-passing-coordinator.md) |
| [0019](2026-11-29-decision-0019-mechanisms-without-game-rules.md) | A mechanism without game rules lives in the engine, also with one consumer | Accepted; amends [0009](2026-11-15-decision-0009-core-and-lab.md) |
| [0020](2026-11-30-decision-0020-windows-supported-with-gcc-and-clang.md) | Windows is supported, and required CI builds it with GCC and Clang | Accepted; amends the platform line of [0001](2026-11-15-decision-0001-independent-2d-foundation.md) |

*Reading the table:* 0001 to 0007 were written while the applications lived in this repository; their application rules now belong to Kinetra-Lab. [0009](2026-11-15-decision-0009-core-and-lab.md) defines the current boundary between Kinetra and Lab, and [0019](2026-11-29-decision-0019-mechanisms-without-game-rules.md) says which Lab code belongs on Kinetra's side of it.

## Reading

- Read an ADR's status line and the decisions that superseded or amended it before relying on it. The statuses are those of 2026-12-01; later decisions are in the design documents.
- The rules from these ADRs that still held on 2026-12-01 are in the current documentation: which code belongs in the engine and which in an application ([0019](2026-11-29-decision-0019-mechanisms-without-game-rules.md), [0015](2026-11-20-decision-0015-include-layout.md)) in the [conventions](../conventions.md#engine-or-application), what Kinetra and Kinetra-Lab own ([0009](2026-11-15-decision-0009-core-and-lab.md), [0010](2026-11-15-decision-0010-generic-launcher-in-core.md)) in the [architecture](../architecture.md#system-context), the supported platforms ([0020](2026-11-30-decision-0020-windows-supported-with-gcc-and-clang.md)) in [development](../development.md#dependencies-and-options), and the engine mechanisms (0011 to 0018) in the engine contracts.
