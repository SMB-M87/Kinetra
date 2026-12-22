# Keeping many bodies in one physics world

A world holds all bodies of a scene and moves them together. That raises two questions this page answers. How do you keep hold of one body while others come and go? And how do you leave most of a large world alone, so that only the part around the player costs time?

## Table of contents

- [Bodies in a World: indices and handles](#bodies-in-a-world-indices-and-handles)
- [What removing does to the rest](#what-removing-does-to-the-rest)
- [Sleeping bodies](#sleeping-bodies)
- [Edge cases](#edge-cases)

[Math and physics](Engine-math-physics) · [Documentation index](Home)

## Bodies in a World: indices and handles

A `World` keeps its bodies in one row, and a body can be named in two ways.

Its **index** is its place in that row. An index is fast, and it is what `bodies()` counts by. But it says where a body stands, not which body it is: after a removal another body may stand there.

Its **handle** names the body itself until it is removed. A `BodyHandle` works like a numbered coat hook with a counter. The number says which hook, the counter says how many coats have hung there. Someone who comes back with an old ticket finds a different count and gets nothing, even though a new coat now hangs on the same hook.

| Call | What it does |
| --- | --- |
| `add(body)` | Checks the body, puts it at the end, returns its index |
| `insert(body)` | The same, but returns its handle |
| `remove(handle)` | Takes the body out; the last body moves into its place |
| `clear()` | Empties the world; every handle is worthless from then on |
| `index(handle)`, `handle(index)`, `body(handle)` | Look a body up either way |
| `contains(handle)` | Asks whether the handle still names a body |

Use an index inside one step or when nothing is ever removed. Use a handle for anything you remember longer, such as the body a player has selected.

## What removing does to the rest

`remove` fills the gap with the last body. Every other body keeps its index, and removing costs the same wherever the body stood. That is why it is done this way.

The price is the order. A step visits the bodies in the order of the row, and which of two collisions is handled first can change the result. After a removal the moved body has a new turn, so the world goes on differently than it would have. It does stay predictable: a world after removals steps bit for bit like a new world to which the same bodies are added in the same order.

The same holds for handles. They follow only from the order of the calls, and the hook freed last is reused first. A copy of a world copies its hooks, so a handle names the same body in both. In a world that is not a copy, a handle means nothing, and may by accident name some other body. The hooks are never given back: they take eight bytes each, for as many bodies as the world ever held at once.

## Sleeping bodies

A game with a large map does not want to compute the far side of it. `World::sleep(handle)` freezes a body, `wake(handle)` lets it go on, and `asleep(handle)` tells which it is.

During a step a sleeper behaves like a wall. Nothing moves or turns it, gravity does not pull it, and its velocity is not read, but others bump into it. After the step all its fields are exactly what they were. When it wakes it goes on from there, with whatever you changed in the meantime. Because the world treats a sleeper as fixed, a steady group of sleepers costs almost nothing.

**The world never decides this itself.** It puts no body to sleep and wakes none, not even one that is hit. Which part of the map is active is the game's rule. In many physics engines a hit wakes a sleeper; here it does not.

Why is sleep kept in the world, and not as a field of the body? Because a caller may assign a whole new body to a place in the world, and a flag inside it would then be lost. And why does the world save a sleeper's fields and put them back, when it does not move the body anyway? Because even adding zero can change a number: it can turn a `-0` into a `+0`, and the promise is "to the bit".

Sleep moves along when a removal gives the body another index. A new body is awake. A copy of the world keeps who sleeps.

## Edge cases

- A handle or index that names nothing throws `std::out_of_range`, also from `sleep`, `wake` and `remove`; `contains` lets you ask first. A handle you never filled in names no body in any world.
- An invalid body throws `std::invalid_argument`, and the world stays as it was.
- A reference from `body()` is valid until the next `add`, `insert`, `remove` or `clear`. A change through it counts from the next step, also for a sleeper you have moved.
- `World(cell_size)` takes the size of the cells in which it looks for neighbors, 4 units unless you say otherwise. Choose it near the size of a typical body; [finding what may touch](Engine-math-physics-broad-phase) says why.
