# Where a new file goes: folders, layers and CMake

Where does a new file go, and what may it include? The answers decide whether the project stays easy to find your way in, and whether the part that computes can still be tested without a window. This page holds the rules for folders, includes and layers, and the one that is asked most: does this belong in the engine or in a game?

## Table of contents

- [Directory layout](#directory-layout)
- [Headers and includes](#headers-and-includes)
- [Layers and dependencies](#layers-and-dependencies)
- [Engine or application](#engine-or-application)
- [CMake](#cmake)

[C++ conventions](Work-conventions) · [Documentation index](Home)

## Directory layout

Kinetra and every module of Kinetra-Lab are laid out the same way:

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

- **A `.h` is always under an include folder.** Not in `src/`, not loose in `tests/`.
- **Every include begins with the module's name:** `"i4sim/simulation/simulation.h"` in a game, `<kinetra/view/camera.h>` for Kinetra. Never `"../"`, and never a bare `"session.h"`, which another module may have as well.
- **Layers come before topics.** What draws goes in `presentation/`. Kinetra's own layers are `simulation/`, `experiment/`, `control/`, `film/`, `network/`, `view/` and `runtime/`, and these are its topics too.
- **Every header is in a topic folder,** and its `.cpp` in the folder of the same name under `src/`. The only exceptions are the entry headers, such as Demo's `application.h` and i4sim's `controller.h`.
- **A topic has at least two files.** One file is not a topic: put it with the topic it serves most. A module so small that every topic would hold one file stays flat, as the launcher does.
- **`detail/`** holds what no header outside it includes. Code outside the module leaves it alone.

## Headers and includes

- `#pragma once`, and no include guards in new code.
- Order the includes in blocks with an empty line between them: the file's own header, the project's headers (`"..."`), Kinetra's (`<kinetra/...>`), other libraries, the standard library.
- Include what you use. Declare a type ahead (`class World;`) when that saves a heavy include in a header.
- No `using namespace` in a header, neither in a namespace nor outside one.
- Reach another module through the include folder of its target, never with `../../`.
- Keep the inside of a module out of its public headers. A function with a real body goes in the `.cpp`, unless it is a template or only returns a member.

## Layers and dependencies

Dependencies point inward: an inner layer never includes an outer one.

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

*Takeaway:* the rules of a game never see the window. What draws knows the rules, and not the other way around.

**The logic of a game** can be tested without a window. **What draws** turns input into commands and shows the state, and holds no rule of the game.

**A `main.cpp`** connects the parts and holds nothing worth testing.

**When you need an include that points the wrong way,** the design is wrong. Turn the dependency around; do not work around it.

## Engine or application

The short rule: Kinetra holds the mechanism, the game holds the rule. "Find the shortest way around a wall" is a mechanism. "Give up after six tries" is a rule.

**A mechanism without a game rule that is an engine topic lives in Kinetra, also when only one game uses it.** The engine's topics are its layers: simulation, view, runtime and launcher. It does not wait for a second user.

**A game rule belongs to the application:** making a world, what an AI decides, combat, difficulty, spawning, which key does what, the text of a label, fixed rates, the tuning values of one game. A mechanism that needs such a value takes it as a parameter. What counts as a rule is decided case by case, in the pull request that moves the code.

**What is no engine topic stays in Lab's shared code:** numbers from the command line, the path of the program, reading JSON, writing images, helpers for tests. The GIF writer is the exception: it is in Kinetra as [Film](Engine-architecture-libraries#writing-a-gif), because every game can record a film and games never include each other's code. Kinetra gets no new dependency because something moves in.

**Code that was shaped by one game is made general before it moves.** Tolerances that depend on the game's unit become arguments, and the tests in the engine run it moved to another place and in another scale.

**The public API may change.** Kinetra is at version 0.1.0 and promises nothing yet. A name or header may be renamed, split or removed at once, without leaving the old one. Lab and the [consumer test](Tools-tests#external-consumer) follow in the same stack of pull requests. A header that moves to another layer gets another path.

**A gap in the engine that a game fills by hand is closed in the engine,** in a pull request of its own.

**Replacing a game's own mechanism by the engine's is a separate pull request when a recorded result changes.** Compare the results before and after; the user approves the new recording.

## CMake

- **Everything per target:** `target_include_directories`, `target_link_libraries` and `target_compile_features(<t> PUBLIC cxx_std_20)`. No global `include_directories` or flags. Combinations of options belong in [CMakePresets.json](https://github.com/SMB-M87/Kinetra/blob/main/CMakePresets.json).
- **`PRIVATE` unless a user of the target needs it.** Then `PUBLIC`.
- **A target is something you link:** the logic, what draws, the program. Do not make one per folder.
- **Tests** are registered with `kinetra_add_doctest`, under a name that begins with the module (`kinetra_<module>…`), so that `ctest -R` can select them ([the helpers](Tools-cmake)).
