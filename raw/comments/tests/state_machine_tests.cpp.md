# Comments of tests/state_machine_tests.cpp

Raw material, not published: the comments removed from `tests/state_machine_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for kinetra::StateMachine (include/kinetra/simulation/state_machine.h).
````

Before: `#include <kinetra/simulation/state_machine.h>`

## Line 18

````cpp
/// The owner of the test machines: a log of the hooks, in order.
````

Before: `struct Owner {`

## Line 23

````cpp
/// A state with hooks that take the owner, as an application's state does.
````

Before: `struct Wander {`

## Line 30

````cpp
/// A state whose data holds for one visit, built from an argument.
````

Before: `struct Pursue {`

## Line 39

````cpp
/// A state with data that outlives a visit, as Dotio's recovering enemy keeps the shelter
````

Before: `struct Recover {`

## Line 40

````cpp
/// search that failed, and data that does not.
````

Before: `struct Recover {`

## Line 52

````cpp
/// A state without hooks or memory.
````

Before: `struct Idle {};`

## Line 55

````cpp
/// A state whose hooks take nothing.
````

Before: `struct Quiet {`

## Line 63

````cpp
/// A state that cannot be built.
````

Before: `struct Broken {`

## Line 68

````cpp
/// A state whose exit hook throws.
````

Before: `struct Stuck {`

## Line 73

````cpp
/// A state whose enter hook throws.
````

Before: `struct Fragile {`

## Line 81

````cpp
/// A state whose exit hook changes the state, which a machine refuses; once `machine_free`,
````

Before: `struct Jumpy {`

## Line 82

````cpp
/// it leaves quietly.
````

Before: `struct Jumpy {`

## Line 88

````cpp
/// The owner of a machine that Jumpy's exit hook reaches.
````

Before: `struct JumpyOwner {`

## Line 98

````cpp
/// Every hook call of `owner` since the last call, then a clean log.
````

Before: `std::vector<std::string> take(Owner &owner) {`

## Line 104

````cpp
// namespace
````

Before: `static_assert(StateWithMemory<Recover>);`

## Line 196

````cpp
// The enter hook already sees the memory it was given.
````

Before: `CHECK(take(owner).back() == "enter recover 12");`

## Line 231

````cpp
// Clearing it while the state is not current, as on a respawn.
````

Before: `enemy.change<Wander>(owner);`

## Line 245

````cpp
// The state this visit runs on is still the one it started on.
````

Before: `seen.push_back("cycles " + std::to_string(state.cycles));`

## Line 269

````cpp
// The memory went with each change, so the next visit of Recover starts from it.
````

Before: `enemy.get_if<Recover>()->memory.failed_search = 2;`

## Line 292

````cpp
// The refused change left no change in progress.
````

Before: `int context = 0;`

## Line 313

````cpp
// The machine is not left in a change.
````

Before: `machine.change<Idle>(owner);`
