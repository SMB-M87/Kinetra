# C++ conventions

Code is read far more often than it is written, here by people and by agents who see it for the first time. These rules make sure that it looks the same everywhere, that a name tells what something means, and that a simulation gives the same result every time. They hold for new code and for code you change. Old code follows when a change touches it, or in a planned refactor, and never in one large sweep.

## Table of contents

- [Files and formatting](#files-and-formatting)
- [Naming](#naming)
- [Ownership and lifetime](#ownership-and-lifetime)
- [State, units and determinism](#state-units-and-determinism)
- [Functions and classes](#functions-and-classes)
- [Errors](#errors)
- [Design patterns](#design-patterns)
- [Directory layout](#directory-layout)
- [Engine or application](#engine-or-application)
- [Open points](#open-points)

[Project overview](Project-overview) · [Documentation index](Home) · [Agent rules](Work-agent-guide)

Subpages: [Files, layers and CMake](Work-conventions-layout)

## Files and formatting

- C++20, headers in `.h`, implementations in `.cpp`, names of files in `snake_case`. Leave generated and third-party files alone.
- One main type, or one group of functions that belong together, per pair of header and `.cpp`.
- **No warnings** under `KINETRA_WARNINGS` ([the set](Tools-cmake#strict-warnings)). CI treats a warning as an error. Write a conversion out (`static_cast<float>(count)`) instead of silencing the warning.
- **`.clang-format` decides the layout:** four spaces, 110 columns. Format the files you change with `clang-format -i <files>`. Reformatting the whole repository is a `chore` commit of its own.

## Naming

| Element | Style | Example |
| --- | --- | --- |
| Types, enums, concepts | `PascalCase` | `TrafficGate`, `SteeringProfile` |
| Functions, variables, members | `snake_case` | `plan_route`, `pixels_per_unit` |
| Private data members | `snake_case_` | `queue_`, `admitted_` |
| Enumerators | `snake_case` | `ProductState::processing` |
| Constants | `snake_case`, `constexpr`, with meaning and unit | `max_speed_mm_per_tick` |
| Namespaces | short, lowercase | `kinetra`, `i4sim` |

A name says what something *means*, not how it is stored: `remaining_ticks`, not `counter2`. No abbreviations, except the ones everybody knows (`id`, `aabb`, `rng`).

## Ownership and lifetime

**To own something,** hold it as a value or in a `std::unique_ptr`. Use `std::shared_ptr` only when several owners really share it, and say why on the module's page.

**A reference or a raw pointer never owns.** When the borrowed object must live on after the call, a type shows it, or the contract on the module's page says who keeps it alive.

**Everything that must be released is released by a destructor:** graphics objects, windows, files.

**`const` wherever it can be.** Small values go by value, larger ones by `const&`. For a list or a text that is only read, use `std::span` or `std::string_view`.

## State, units and determinism

**Name the state.** Three `bool` members that together say where something is in its life allow eight combinations, most of them nonsense. More than two such flags become an `enum class`, with the ways from one state to the next written down.

**Show the unit.** Put the unit and the coordinate space of a physical quantity in its name or its type (`speed_mm_per_tick`), and otherwise on the module's page. Do not mix units in one type without functions that convert.

**No bare numbers.** Give a tuning value a name with `constexpr`, near where it is used, and its reason on the module's page. Give an expression that comes back, such as a braking distance, a function.

**The same seed gives the same run.** Pass a seeded generator, such as `std::mt19937`, to whatever needs chance. Never use `std::rand`, `std::random_device` or the time of day in the logic of a simulation.

**A copy of a simulation is a second simulation.** i4sim's tests copy a running one and let the copy go its own way. That works because all state is made of values. So no state may hide in a coroutine, which cannot be copied. Something that spans several ticks is a named state. Coroutines are not used elsewhere either: the one place where they would fit, scripts for recording, does not weigh up against writing the machinery for them by hand in C++20.

**No global variables that change.** Static arrays and singletons become members of the session or the world that uses them.

## Functions and classes

- **A function does one thing.** Split it when its parts need a heading, when it has more than about 60 lines or is deeply nested, or when its name needs an "and".
- **No `bool` parameter.** `draw(true)` tells a reader nothing. Use an `enum class` or two functions. More than four parameters become a struct.
- **A `struct` with public members is for data without rules.** As soon as the members have to fit together, make them private and offer operations.
- **Split a class that changes for different reasons,** such as planning a route and managing traffic.
- **The same rule in two games** moves to Lab's shared code. A mechanism without a game rule moves to Kinetra ([engine or application](Work-conventions-layout#engine-or-application)).

## Errors

**Check what comes from outside** (files, the command line, JSON, the arguments of the public API) where it comes in, and fail with a message that tells what to do.

**Throw for what the caller could not prevent.** On the module's page, say what a wrong argument does: it is ignored, limited or throws.

**Never swallow an exception.** Catch it only where you can add something or go on, as the launcher does when a game fails to start and it returns to the menu.

## Design patterns

Use a pattern when it gives a name to a structure the code already needs. These fit here:

| Pattern | Use here |
| --- | --- |
| State | The life of an agent or a mover, in place of loose flags |
| Strategy | Ways of steering, and difficulties, that can be swapped |
| Command | Input becomes a command before the simulation sees it, so the logic needs no window |
| Factory | The launcher makes a session of each game |
| Parameter object | Settings that travel together |

Avoid singletons, global registries and deep inheritance. Prefer objects made of other objects, and value types.

## Directory layout

Where a file goes, how an include is written and what a `detail/` folder is for: [Files, layers and CMake](Work-conventions-layout#directory-layout).

## Engine or application

A mechanism belongs in Kinetra, the rule of a game in Lab. The exact rule with its edge cases is in [engine or application](Work-conventions-layout#engine-or-application).

## Open points

- [.clang-tidy](https://github.com/SMB-M87/Kinetra/blob/main/.clang-tidy) has checks for names and for code that often hides a bug. In Kinetra nobody has gone through what they report yet, and CI does not enforce them.
- Some older code does not follow every rule above, such as loose flags and numbers without a name. Issues schedule this per module.
