# Comments of include/kinetra/simulation/state_machine.h

Raw material, not published: the comments removed from `include/kinetra/simulation/state_machine.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// The memory of a state that declares none: nothing.
````

Before: `struct NoMemory {};`

## Line 17

````cpp
/// A state that keeps data beyond one visit: it declares a nested type `Memory` and holds a
````

Before: `template <class State>`

## Line 18

````cpp
/// public data member `memory` of that type. A StateMachine keeps that member while the state
````

Before: `template <class State>`

## Line 19

````cpp
/// is not current and gives it back to the state each time it is entered, so it outlives a
````

Before: `template <class State>`

## Line 20

````cpp
/// visit while the rest of the state starts afresh.
````

Before: `template <class State>`

## Line 45

````cpp
// namespace detail
````

Before: `template <class State> using memory_of = typename detail::MemoryOf<State>::type;`

## Line 47

````cpp
/// The type of the data that `State` keeps beyond a visit: `State::Memory` for a
````

Before: `template <class State> using memory_of = typename detail::MemoryOf<State>::type;`

## Line 48

````cpp
/// StateWithMemory, NoMemory for any other state.
````

Before: `template <class State> using memory_of = typename detail::MemoryOf<State>::type;`

## Line 51

````cpp
/// A state a StateMachine can hold: a value type whose moves cannot throw, since the machine
````

Before: `template <class State>`

## Line 52

````cpp
/// moves a state out of the way after a visit, where an exception has nowhere to go.
````

Before: `template <class State>`

## Line 57

````cpp
/// One current state out of a closed set of state types, with hooks on a change of state and
````

Before: `template <MachineState... States>`

## Line 58

````cpp
/// data that a state keeps from one visit to the next.
````

Before: `template <MachineState... States>`

## Line 59

````cpp
///
````

Before: `template <MachineState... States>`

## Line 60

````cpp
/// Each state is a type of the application that holds the data of one visit, so a change of
````

Before: `template <MachineState... States>`

## Line 61

````cpp
/// state starts that data afresh. The current state is read through visit(), is() and
````

Before: `template <MachineState... States>`

## Line 62

````cpp
/// get_if(). A machine holds its states by value; a copy is a second machine that goes on
````

Before: `template <MachineState... States>`

## Line 63

````cpp
/// independently; one made during a visit holds the current state. Never move a machine during
````

Before: `template <MachineState... States>`

## Line 64

````cpp
/// a visit of it: that moves the state the visit runs on.
````

Before: `template <MachineState... States>`

## Line 65

````cpp
///
````

Before: `template <MachineState... States>`

## Line 66

````cpp
/// **Memory.** A state may declare a `Memory` (see StateWithMemory): data that outlives a
````

Before: `template <MachineState... States>`

## Line 67

````cpp
/// visit, such as a search that failed and need not be repeated. The machine keeps one
````

Before: `template <MachineState... States>`

## Line 68

````cpp
/// `memory_of<State>` per state type. Entering a state moves its kept memory into the new
````

Before: `template <MachineState... States>`

## Line 69

````cpp
/// state object, replacing the memory it was built with; leaving it moves the memory back.
````

Before: `template <MachineState... States>`

## Line 70

````cpp
/// The first state, from the constructor, keeps the memory it was built with.
````

Before: `template <MachineState... States>`

## Line 71

````cpp
///
````

Before: `template <MachineState... States>`

## Line 72

````cpp
/// **Hooks.** change() calls `on_exit` on the state it leaves and `on_enter` on the state it
````

Before: `template <MachineState... States>`

## Line 73

````cpp
/// enters, each when the state declares it, with the context passed to change() when the hook
````

Before: `template <MachineState... States>`

## Line 74

````cpp
/// takes one and without arguments otherwise. A hook that takes a context of another type
````

Before: `template <MachineState... States>`

## Line 75

````cpp
/// fails to compile. The constructor calls no hook. A hook may not change the state: that
````

Before: `template <MachineState... States>`

## Line 76

````cpp
/// throws std::logic_error.
````

Before: `template <MachineState... States>`

## Line 77

````cpp
///
````

Before: `template <MachineState... States>`

## Line 78

````cpp
/// **A change during a visit.** A state's own code may change the state while visit() runs it,
````

Before: `template <MachineState... States>`

## Line 79

````cpp
/// as a decision does. The change takes effect at once: hooks run, and is(), index(), get_if()
````

Before: `template <MachineState... States>`

## Line 80

````cpp
/// and a nested visit() see the new state. The state object the visit runs on stays alive,
````

Before: `template <MachineState... States>`

## Line 81

````cpp
/// with its memory already handed on, until that visit returns; only then is it destroyed. A
````

Before: `template <MachineState... States>`

## Line 82

````cpp
/// reference into it that the visit returns is then dangling.
````

Before: `template <MachineState... States>`

## Line 87

````cpp
/// The number of state types.
````

Before: `static constexpr std::size_t size = sizeof...(States);`

## Line 89

````cpp
/// The position of `State` in `States`, as index() reports it.
````

Before: `template <class State>`

## Line 94

````cpp
/// The first state type, default-constructed, as the current state.
````

Before: `StateMachine()`

## Line 98

````cpp
/// `initial` as the current state; it keeps the memory it holds.
````

Before: `template <class Initial>`

## Line 103

````cpp
/// Leaves the current state and enters a `Next` built from `args`.
````

Before: `template <class Next, class Context, class... Args>`

## Line 104

````cpp
///
````

Before: `template <class Next, class Context, class... Args>`

## Line 105

````cpp
/// In order: builds the new state, calls the current state's `on_exit`, moves the current
````

Before: `template <class Next, class Context, class... Args>`

## Line 106

````cpp
/// state's memory to the machine and the machine's memory of `Next` into the new state,
````

Before: `template <class Next, class Context, class... Args>`

## Line 107

````cpp
/// makes the new state current and calls its `on_enter`. A change to the type of the
````

Before: `template <class Next, class Context, class... Args>`

## Line 108

````cpp
/// current state is a new visit of it, with both hooks. Returns the new state.
````

Before: `template <class Next, class Context, class... Args>`

## Line 109

````cpp
///
````

Before: `template <class Next, class Context, class... Args>`

## Line 110

````cpp
/// When building `Next` or the exit hook throws, nothing changed. When the enter hook
````

Before: `template <class Next, class Context, class... Args>`

## Line 111

````cpp
/// throws, the machine is in `Next`. Throws std::logic_error, before changing anything,
````

Before: `template <class Next, class Context, class... Args>`

## Line 112

````cpp
/// when called from a hook.
````

Before: `template <class Next, class Context, class... Args>`

## Line 128

````cpp
/// Calls `visitor` with the current state and returns what it returns.
````

Before: `template <class Visitor> decltype(auto) visit(Visitor &&visitor) {`

## Line 133

````cpp
/// Calls `visitor` with the current state, read-only, and returns what it returns.
````

Before: `template <class Visitor> decltype(auto) visit(Visitor &&visitor) const {`

## Line 139

````cpp
/// Whether the current state is a `State`.
````

Before: `template <class State>`

## Line 145

````cpp
/// The position of the current state's type in `States`.
````

Before: `std::size_t index() const { return active().index(); }`

## Line 147

````cpp
/// The current state when it is a `State`, else null.
````

Before: `template <class State>`

## Line 153

````cpp
/// The current state when it is a `State`, else null.
````

Before: `template <class State>`

## Line 160

````cpp
/// The memory of `State`: the current state's own when it is a `State`, else the one the
````

Before: `template <StateWithMemory State>`

## Line 161

````cpp
/// machine keeps for its next visit. Writing to it while `State` is not current changes
````

Before: `template <StateWithMemory State>`

## Line 162

````cpp
/// what its next visit starts with.
````

Before: `template <StateWithMemory State>`

## Line 170

````cpp
/// The memory of `State`, read-only; see the non-const overload.
````

Before: `template <StateWithMemory State>`

## Line 182

````cpp
/// A depth that a copy does not take over: a copy made during a visit is not visited.
````

Before: `struct Depth {`

## Line 190

````cpp
/// Marks a visit; when the outermost visit ends, a state entered during it replaces the
````

Before: `struct VisitScope {`

## Line 191

````cpp
/// one it ran on, which is only then destroyed.
````

Before: `struct VisitScope {`

## Line 196

````cpp
// A state is entered during a visit only through a non-const path to the machine,
````

Before: `if (--machine.visits_.value == 0 && !machine.entered_.empty())`

## Line 197

````cpp
// so a machine with entered states is not a const object.
````

Before: `if (--machine.visits_.value == 0 && !machine.entered_.empty())`

## Line 205

````cpp
/// Marks a change, so a hook that changes the state is caught.
````

Before: `struct ChangeScope {`

## Line 217

````cpp
/// Makes `next` current. During a visit it is appended, so the state objects that visits
````

Before: `template <class Next> Next &install(Next &&next) {`

## Line 218

````cpp
/// still run on keep their address; a std::list never moves its elements.
````

Before: `template <class Next> Next &install(Next &&next) {`

## Line 227

````cpp
/// After the outermost visit: the last state entered during it becomes the stored one.
````

Before: `void settle() noexcept {`

## Line 264

````cpp
/// States entered during the visit in progress, the last one current; empty otherwise.
````

Before: `std::list<Variant> entered_;`

## Line 271

````cpp
// namespace kinetra
````
