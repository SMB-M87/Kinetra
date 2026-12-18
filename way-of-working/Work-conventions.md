# C++ and CMake conventions

How code in Kinetra and Kinetra-Lab is written and structured. The rules apply to new and changed code. Existing code is brought in line when a change touches it, or through a planned refactor; there are no drive-by mass rewrites.

## Table of contents

- [Files and formatting](#files-and-formatting)
- [Directory layout](#directory-layout)
- [Naming](#naming)
- [Headers and includes](#headers-and-includes)
- [Ownership and lifetime](#ownership-and-lifetime)
- [State, units and determinism](#state-units-and-determinism)
- [Functions and classes](#functions-and-classes)
- [Errors](#errors)
- [Layers and dependencies](#layers-and-dependencies)
- [Design patterns](#design-patterns)
- [CMake](#cmake)
- [Open points](#open-points)

[Project overview](Project-overview) · [Documentation index](Home) · [Agent rules](Work-agent-guide)

## Files and formatting

- C++20, with headers in `.h` and implementations in `.cpp`. Generated and third-party sources stay untouched.
- Code compiles without warnings under `KINETRA_WARNINGS` (`-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion`, the same set for GCC and Clang). CI enforces this for Kinetra with `-Werror`. Make conversions explicit (`static_cast<float>(count)`) instead of silencing the warning.
- `.clang-format` in the repository root is authoritative: LLVM-based, 4-space indent, 110 columns. Format the files you change (`clang-format -i <files>`). A repository-wide reformat is a separate `chore` commit.
- One main type or cohesive group of functions per header and `.cpp` pair; file names are `snake_case`.

## Directory layout

The same rule holds in Kinetra and in every Kinetra-Lab module.

```text
<module>/
  include/<name>/        every header of the module; <name> is also the namespace
    <entry>.h            only the module's entry headers: the application, the facade, what all topics share
    <topic>/             every other header, grouped by topic (world/, ai/, simulation/, presentation/)
      detail/            headers that no public header reaches
  src/                   only .cpp (and generated .inc); folders mirror include/<name>/
  tests/
    include/<name>/testing/   helper headers for the tests
    *_tests.cpp
  CMakeLists.txt  README.md
```

- **A `.h` never sits outside an include root.** Not in `src/`, not loose in `tests/`.
- **One include root per module**, named after the module, so every include starts with it: `"i4sim/simulation/simulation.h"` for a project header, `<kinetra/view/camera.h>` for Kinetra (see [include order](#headers-and-includes)). Never `"../"`, never a bare `"session.h"` that another module also has.
- **Layers before topics.** A presentation layer gets a `presentation/` folder; Kinetra's layers are `simulation/`, `experiment/`, `control/`, `view/` and `runtime/`.
- **Topic folders, always.** Every header that is not an entry of the module sits in a topic folder, and its `.cpp` in the folder of the same name under `src/`. The top of `include/<name>/` holds only the entries: the application or facade and what every topic shares (Demo's `application.h` and `zoom.h`, i4sim's `controller.h`).
- **A topic holds at least two files.** A folder for one file is not a topic: put the header in the topic it serves most. A module so small that every topic would hold one file stays flat (the launcher, `kinetra_lab`).
- **In Kinetra the layer folders are the topics** (`simulation/`, `experiment/`, `control/`, `view/`, `runtime/`); each is one subsystem with its own guide.
- **`detail/`** inside a topic holds internal headers: those that no header outside `detail/` includes. Code outside the module does not include them.
- **`src/` mirrors `include/<name>/`**, apart from `detail/`: an implementation sits in the folder of its public header.
- **Test helpers** live in `tests/include/<name>/testing/`, linked only to test targets.

## Naming

| Element | Style | Example |
| --- | --- | --- |
| Types, enums, concepts | `PascalCase` | `TrafficGate`, `SteeringProfile` |
| Functions, variables, members | `snake_case` | `plan_route`, `pixels_per_unit` |
| Private data members | `snake_case_` with trailing underscore | `queue_`, `admitted_` |
| Enumerators | `snake_case` | `ProductState::processing` |
| Constants | `snake_case`, `constexpr`, named for meaning and unit | `max_speed_mm_per_tick` |
| Namespaces | short lowercase | `kinetra`, `i4sim` |

Names say what something means in the domain, not how it is stored: `remaining_ticks`, not `counter2`. Avoid abbreviations except established ones (`id`, `aabb`, `rng`).

## Headers and includes

- Use `#pragma once`; no include guards in new code.
- Include order, in blocks separated by a blank line: the own header, project headers (`"..."`), Kinetra headers (`<kinetra/...>`), other third-party headers, then the standard library.
- Include what you use. Forward-declare in headers when that avoids a heavy include.
- No `using namespace` at namespace or global scope in headers.
- Prefer target include directories over `../../` relative includes across modules.
- Keep implementation detail out of public headers. Non-trivial function bodies belong in the `.cpp`, unless they are templates or trivial accessors.

## Ownership and lifetime

- Owning: values and `std::unique_ptr`. Use `std::shared_ptr` only for genuinely shared lifetime, and document why.
- Borrowing: references and raw pointers never own. When a borrowed object must outlive a call, the module page's contract names who keeps it alive, or a type shows it.
- RAII for every resource: GL objects, windows, files.
- Const-correct interfaces; pass small value types by value and larger ones by `const&`. Use `std::span`/`std::string_view` for read-only sequences.

## State, units and determinism

- **Explicit state.** More than two related `bool` members that encode one lifecycle become an `enum class` state with documented transitions. `i4sim::Mover` is the motivating example.
- **Units.** Document the unit and coordinate space of every physical quantity at its declaration (`/// Speed in millimeters per tick.`). Do not mix units in one type without conversion functions.
- **No magic numbers.** Name tuning values as `constexpr` near their use, with the reason on the module's page ([no code comments](Work-documentation#code-comments)). Give a repeated expression (for example a braking distance) a function.
- **Copyable state.** Simulation state is a value: a copy is a second simulation that runs on independently, and i4sim's tests copy a running one to branch off a replay. So no simulation state lives in a coroutine frame, which cannot be copied; a lifecycle that spans ticks is an explicit state (above), which other code can read and a copy carries along. Coroutines are not used elsewhere either: the one clean fit, the timelines of capture scripts, did not outweigh a hand-written generator type under C++20 (decided with the user on 2026-11-29, in Kinetra-Lab's design document *Shared Lab duplication*).
- **Determinism.** A simulation run is reproducible from its seed. Pass a seeded engine (for example `std::mt19937`) to whatever needs randomness. Never use `std::rand`, `std::random_device` or wall-clock time in simulation logic.
- **Global mutable state.** Not allowed. Static arrays and singletons become instance members owned by the session or world.

## Functions and classes

- A function does one thing at one level of abstraction. Signals to split it: sections that need a heading, more than about 60 lines, deep nesting, or a name that needs "and".
- Replace `bool` parameters with an `enum class` or separate functions; beyond four parameters, introduce a parameter struct.
- Use a plain aggregate (`struct` with public members) only for data without invariants. As soon as members must stay consistent, make the data private and expose operations.
- A class that changes for several unrelated reasons (divergent change) is split by reason, for example route planning versus traffic coordination.
- A mechanism without game rules that is an engine topic lives in Kinetra, also when one application uses it ([engine or application](#engine-or-application)). Duplicate application policy moves to a shared Lab helper.

## Errors

- Validate untrusted input (files, CLI, JSON blueprints, public API arguments) at the boundary, and fail with an actionable message.
- Exceptions report failures that callers cannot prevent. Document the behavior on invalid arguments in the module page's contract (ignored, clamped, or throws).
- Never swallow exceptions. Catch only where you can add context or recover, for example a session factory failure that returns to the menu.

## Layers and dependencies

Dependencies point inward. Inner layers never include outer ones.

```mermaid
flowchart BT
    Sim["Kinetra::Simulation<br/>math, physics, navigation, steering, traffic"]
    Rt["Kinetra::Runtime<br/>window, input, rendering, sessions, overlays"]
    La["Kinetra::Launcher<br/>menu, session host, launcher loop"] --> Rt
    Logic["Application logic (Lab)<br/>headless rules and state"] --> Sim
    Pres["Application presentation (Lab)<br/>session, input mapping, drawing"] --> Logic
    Pres --> Rt
    Root["Composition roots (Lab)<br/>main.cpp, bundled launcher"] --> Pres
    Root --> La
```

- Application logic is headless and testable without a window. Presentation translates input into commands and draws state; it contains no game rules.
- Composition roots wire things together and contain no logic worth testing.
- A violation (logic including a presentation header, a launcher depending on one application's enums) is a design problem. Fix the dependency direction; do not add a workaround include.

### Engine or application

Which code belongs in Kinetra and which in Kinetra-Lab:

- **A mechanism that holds no game rule and is an engine topic lives in Kinetra, also when one application uses it.** The engine topics are Kinetra's layers: simulation, view, runtime and launcher. Such a mechanism does not wait for a second copy.
- **A game rule is application policy:** world generation, AI decisions, combat, difficulty, spawning, key bindings, label text, fixed rates and the tuning values of one application. A mechanism that holds such a value takes it as a parameter, and the application passes its own. Whether something is a game rule is decided per case, in the pull request that moves it.
- **What is no engine topic stays in Kinetra-Lab's shared code:** numbers from the command line, the path of the program, JSON readers, image file writers and test helpers. Kinetra takes no new dependency for a move.
- **A mechanism shaped by its one application is made general before it moves.** Its tolerances that depend on the application's unit become arguments, and its engine tests run under translation and at another scale of world units.
- **The public API may change.** Kinetra is at version 0.1.0 and promises no stable API. A name or header may be renamed, split or removed once, without a forwarding header or a deprecated old form; Kinetra-Lab and the external-consumer test follow in the same stack of pull requests. A header that changes layer changes its path.
- **A gap in the engine that an application fills by hand is closed in the engine,** in a pull request of its own.
- **Replacing an application's own mechanism by the engine's is a separate pull request when it alters a recorded result,** with the results before and after compared; the user approves the new recording.

## Design patterns

Use a pattern when it names a structure the code already needs. These fit this codebase:

| Pattern | Use here |
| --- | --- |
| State | Agent and mover lifecycles instead of flag soup |
| Strategy | Interchangeable steering profiles and difficulty settings |
| Command | Input mapped to application commands before simulation, keeping logic headless |
| Factory | Session creation per application in the launcher |
| Parameter object | Settings and motion parameters that travel together |

Avoid Singleton, global registries and deep inheritance; prefer composition and value types.

## CMake

- Target-based only: `target_include_directories`, `target_link_libraries` and `target_compile_features(<t> PUBLIC cxx_std_20)` per target. No global `include_directories` or flags; option combinations belong in [CMakePresets.json](https://github.com/SMB-M87/Kinetra/blob/main/CMakePresets.json).
- `PRIVATE` by default; `PUBLIC` only when consumers need it.
- A target is a linking boundary: headless logic, presentation, executable. Do not create one per directory.
- Tests register through `kinetra_add_doctest` from [KinetraTesting.cmake](https://github.com/SMB-M87/Kinetra/blob/main/cmake/KinetraTesting.cmake), under a name that starts with the module (`kinetra_<module>…`), so `ctest -R` can select them.

## Open points

- **clang-tidy.** Naming and bug-prone checks are configured in [.clang-tidy](https://github.com/SMB-M87/Kinetra/blob/main/.clang-tidy), but findings are not yet triaged or enforced.
- Existing code violates several rules above (relative includes, flags, magic numbers, global state in Dotio). Issues schedule these per module.
