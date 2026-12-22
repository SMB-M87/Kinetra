# Changing debug menu rows from a program

You found out by clicking that a crowd flows better with one system switched off. Now you want a script to do the same a hundred times, and a log that says afterwards what was changed and when. For that the rows of the debug menu have lasting names, and every change can be written down.

## Table of contents

- [A name that stays](#a-name-that-stays)
- [Switching parts of a simulation](#switching-parts-of-a-simulation)
- [Writing down every change](#writing-down-every-change)
- [Limits](#limits)

[Launcher, sessions and overlays](Engine-launcher-overlays) · [Documentation index](Home)

## A name that stays

The label of a row is for people and may change. A program needs a name that stays, so a row can carry an `id` of at least three parts, such as `dotio.systems.move_enemies`: the application, the section and the row. It has only small letters, digits and underscores.

`debug_id_part` makes such a part from a label: `RESET PARAMETERS` becomes `reset_parameters`, and `UPS (1/s)` becomes `ups_1_s`. `find_debug_entry(rows, id)` finds the row again.

Two rows must never have the same id. `duplicate_debug_ids` returns the double ones; let a test check that it finds none. The id is not the same as the `card` of a row: several rows may share one explanation, but never a name.

A program uses these names through the [control interface](Engine-control).

## Switching parts of a simulation

A simulation is often a `Pipeline`: a series of systems that run one after the other in each tick, such as moving, shooting and dying. To find the cause of something odd it helps to switch one of them off.

The pipeline itself knows no names. So the application keeps a table with one `SystemSwitch` per system, in the order in which they run ([debug_steer.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/debug_steer.h)). From that table come:

- **rows** in the section SYSTEMS, through `add_system_rows`;
- **switching by name**, through `switch_system`, which returns false for a name that does not exist;
- **a line for the summary**, through `systems_off_line`, such as `systems off: …`. It is empty when everything runs, so a normal run says nothing about it.

`enable_systems` switches everything on again. Call it when a run is reset, or the next one starts with a system missing.

These switches are for searching, not settings. If a system can already be switched by a setting, set `row` to false in the table: it then gets no second switch, but the summary still names it when it is off.

## Writing down every change

`log_swaps(rows, log)` wraps the functions of the rows, so that each change writes one record in the [run log](Work-workbench#the-run-log). It holds the tick, the id, the label, what was done, and the value before and after. A choice reads as `EASY` → `HARD`.

With the seed of the run and these records you can see afterwards why a run went as it did, whether a person clicked or a program did it.

Three things to watch:

- **Give the ids first.** The wrapping copies the names.
- **Wrap again** each time you make the rows anew, which is in every frame.
- **The log must outlive the rows.**

If a change throws, nothing is written and the exception goes on. If the log does not keep records of this level, the wrapping costs next to nothing.

## Limits

- A row for a system that is not in the pipeline throws `std::out_of_range` when it is read or clicked.
- Headings are not logged, because folding changes nothing in the run.
- Buttons have no value, so their record holds no before and after.
