# Comments of labs/evo/CMakeLists.txt

Raw material, not published: the comments removed from `labs/evo/CMakeLists.txt` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Evo: the Evolution lab (#263). Creatures with a small neural network go to school with the
````

Before: `set(EVO_STORED_SCHOOL_TEXTS "")`

## Line 2

````cmake
# other labs' AI and then evolve in a meadow of their own.
````

Before: `set(EVO_STORED_SCHOOL_TEXTS "")`

## Line 3

````cmake
# The schools of the release, one per habitat (schools/<habitat>.school), are compiled in, so
````

Before: `set(EVO_STORED_SCHOOL_TEXTS "")`

## Line 4

````cmake
# a program reads them without holding a school and without a file beside it.
````

Before: `set(EVO_STORED_SCHOOL_TEXTS "")`

## Line 12

````cmake
# So is the open world of the release (worlds/open.world), in pieces below the 65,536
````

Before: `file(READ worlds/open.world evo_open_world_text)`

## Line 13

````cmake
# characters a string literal may hold in every C++ compiler.
````

Before: `file(READ worlds/open.world evo_open_world_text)`

## Line 24

````cmake
# With it, the creature code of the hunter founder its hand releases copies of (#910).
````

Before: `file(READ worlds/open.hunter EVO_STORED_OPEN_HUNTER)`

## Line 30

````cmake
# stored_school_texts.cpp is written into the build tree and includes its header from src.
````

Before: `target_include_directories(kinetra_evo_logic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)`

## Line 34

````cmake
# kinetra_lab/debug.h is headless: the menu rows that every Lab application shares.
````

Before: `target_link_libraries(kinetra_evo_logic PUBLIC Kinetra::Simulation kinetra_lab)`

## Line 36

````cmake
# The school watches other labs through their headless logic libraries. It is the one place
````

Before: `add_library(kinetra_evo_school src/school/curricula.cpp src/school/demo_teacher.cpp src/school/boids_teacher.cpp src/school/dotio_teacher.cpp src/school/encounter.cpp src/school/founders.cpp`

## Line 37

````cmake
# where this lab includes another application's headers, kept apart from kinetra_evo_logic
````

Before: `add_library(kinetra_evo_school src/school/curricula.cpp src/school/demo_teacher.cpp src/school/boids_teacher.cpp src/school/dotio_teacher.cpp src/school/encounter.cpp src/school/founders.cpp`

## Line 38

````cmake
# and private to this target, so the creatures themselves depend on Kinetra only.
````

Before: `add_library(kinetra_evo_school src/school/curricula.cpp src/school/demo_teacher.cpp src/school/boids_teacher.cpp src/school/dotio_teacher.cpp src/school/encounter.cpp src/school/founders.cpp`

## Line 44

````cmake
# Evo's saved generations and worlds in the run's store (evo/saves.h): presentation, not logic.
````

Before: `add_library(kinetra_evo_saves src/saves.cpp)`

## Line 47

````cmake
# The film: an animated GIF writer for recordings of a run. It needs nothing, not even Kinetra.
````

Before: `add_library(kinetra_evo_film src/film/gif.cpp)`

## Line 56

````cmake
# The cases of the random streams' text test a helper of the logic library's own.
````

Before: `target_include_directories(kinetra_evo_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)`

## Line 59

````cmake
# Schools the founders and shows their meadow in a window, or runs it without one
````

Before: `add_executable(kinetra_evo src/main.cpp)`

## Line 60

````cmake
# (--seconds) and prints its census; without the runtime only the latter. kinetra_lab_storage:
````

Before: `add_executable(kinetra_evo src/main.cpp)`

## Line 61

````cmake
# the command line and its paths in UTF-8 (#925).
````

Before: `add_executable(kinetra_evo src/main.cpp)`

## Line 65

````cmake
# Holds the school of every habitat again and replaces the stored records, which the next
````

Before: `set(evo_hold_schools "")`

## Line 66

````cmake
# build compiles in. No build runs it: it is for a change of the rules a school is held
````

Before: `set(evo_hold_schools "")`

## Line 67

````cmake
# under, and takes about eight minutes in a Release build and far longer in a Debug build.
````

Before: `set(evo_hold_schools "")`

## Line 74

````cmake
# Stores the open world of the release again, which the next build compiles in. No build runs
````

Before: `set(evo_open_world ${CMAKE_CURRENT_SOURCE_DIR}/worlds/open.world)`

## Line 75

````cmake
# them: a release runs one of them once. `found` begins the world with the stored schools'
````

Before: `set(evo_open_world ${CMAKE_CURRENT_SOURCE_DIR}/worlds/open.world)`

## Line 76

````cmake
# graduates; `advance` lets the stored world live on under today's rules and tops up
````

Before: `set(evo_open_world ${CMAKE_CURRENT_SOURCE_DIR}/worlds/open.world)`

## Line 77

````cmake
# its depleted schools before storing. Both simulate ten minutes in a few Release build seconds.
````

Before: `set(evo_open_world ${CMAKE_CURRENT_SOURCE_DIR}/worlds/open.world)`

## Line 82

````cmake
# Stores the hunter founder of the open world's hand again: the hunters' pupil of Demo for the
````

Before: `add_custom_target(kinetra_evo_hold_open_hunter`

## Line 83

````cmake
# world's seed, of a few Release build seconds. A release runs it when Demo's school changes.
````

Before: `add_custom_target(kinetra_evo_hold_open_hunter`

## Line 94

````cmake
# kinetra_lab_storage: the run's store in the guide's memory (kinetra_lab/guide.h).
````

Before: `target_link_libraries(kinetra_evo_presentation`

## Line 99

````cmake
# Without a school, so the smoke run does not wait for Demo's showcases.
````

Before: `kinetra_lab_add_smoke(evo kinetra_evo --unschooled)`

## Line 101

````cmake
# A short film of a run, written next to the build's other test output.
````

Before: `if(BUILD_TESTING AND KINETRA_TEST_GRAPHICS)`

## Line 110

````cmake
# The hand's hunter of a stored world in a window (#910): the release's world gets the
````

Before: `add_test(NAME kinetra_smoke:evo-open-world-hunter`

## Line 111

````cmake
# hunter stored with it; the same file loaded as any stored world has none to release.
````

Before: `add_test(NAME kinetra_smoke:evo-open-world-hunter`

## Line 123

````cmake
# The explain cards (README, "On screen"): nothing on screen without a card in any world, the
````

Before: `kinetra_add_doctest(kinetra_evo_explain_tests PREFIX kinetra_evo_explain`

## Line 124

````cmake
# first start without a tour or hints, and the debug menu's cards. Needs the presentation library,
````

Before: `kinetra_add_doctest(kinetra_evo_explain_tests PREFIX kinetra_evo_explain`

## Line 125

````cmake
# not a window.
````

Before: `kinetra_add_doctest(kinetra_evo_explain_tests PREFIX kinetra_evo_explain`

## Line 143

````cmake
# --save into a folder named outside ASCII stores the generation there, without a window (#925).
````

Before: `kinetra_lab_add_non_ascii_folder(kinetra_evo_arguments:save-non-ascii kinetra_evo --save evo-seed4-2s.evo OFF`

## Line 149

````cmake
# A run stores its generations, and a second run starts from the last one.
````

Before: `add_test(NAME kinetra_evo_generations COMMAND ${CMAKE_COMMAND}`

## Line 154

````cmake
# A run prints a creature's code, and two copies of it duel, as text and from a file.
````

Before: `add_test(NAME kinetra_evo_duel COMMAND ${CMAKE_COMMAND}`

## Line 159

````cmake
# A run stores its world, and a second run goes on from the file as the first would have.
````

Before: `add_test(NAME kinetra_evo_arguments:world COMMAND ${CMAKE_COMMAND}`

## Line 168

````cmake
# A school of two short classes writes its record, and a graduate in it duels.
````

Before: `add_test(NAME kinetra_evo_arguments:hold-school COMMAND ${CMAKE_COMMAND}`

## Line 173

````cmake
# The schools of the release: a row per habitat, each with eight graduates and 48 duels.
````

Before: `add_test(NAME kinetra_evo_arguments:stored-schools COMMAND kinetra_evo --stored-schools)`

## Line 178

````cmake
# The speed table takes only a seed and a length; its rows run in a Release build, by hand.
````

Before: `add_test(NAME kinetra_evo_arguments:speed-table COMMAND kinetra_evo --speed-table --settle)`

## Line 182

````cmake
# A world of flow: a star and plants bear the food (#653).
````

Before: `add_test(NAME kinetra_evo_arguments:ecology-flow COMMAND kinetra_evo --unschooled --ecology flow --seconds 2)`

## Line 186

````cmake
# --save and --save-world without a value in a store kept in memory say that it keeps nothing.
````

Before: `add_test(NAME kinetra_evo_arguments:save-in-memory`

## Line 192

````cmake
# A founded world moves as bodies unless told otherwise (#713), and glides when told.
````

Before: `add_test(NAME kinetra_evo_arguments:movement-default COMMAND kinetra_evo --unschooled --seconds 1)`

## Line 200

````cmake
# A world of graduates: no lab's school, and a census column per habitat's school.
````

Before: `add_test(NAME kinetra_evo_arguments:graduates COMMAND kinetra_evo --graduates --seconds 1)`

## Line 205

````cmake
# The stored world of the release goes on, with a census column per habitat's school.
````

Before: `add_test(NAME kinetra_evo_arguments:open-world COMMAND kinetra_evo --open-world --seconds 1)`

## Line 213

````cmake
# The matrix of variations, off by default: two cells a subject, each watched half as long.
````

Before: `add_test(NAME kinetra_evo_arguments:school-cells COMMAND kinetra_evo --school i4sim --school-cells 2 --seconds 1)`

## Line 217

````cmake
# Reynolds' flocks as a subject of Demo's school (#633), off by default: 80,696 lessons of
````

Before: `add_test(NAME kinetra_evo_arguments:school-boids COMMAND kinetra_evo --school demo --school-boids --seconds 1)`

## Line 218

````cmake
# Demo's scenarios on seed 1, and 14,400 of three flocks of 16 for 30 s. About 80 s in the
````

Before: `add_test(NAME kinetra_evo_arguments:school-boids COMMAND kinetra_evo --school demo --school-boids --seconds 1)`

## Line 219

````cmake
# coverage job and 105 s on a slow runner: the limit leaves a runner 2x slower room (#875).
````

Before: `add_test(NAME kinetra_evo_arguments:school-boids COMMAND kinetra_evo --school demo --school-boids --seconds 1)`

## Line 223

````cmake
# The labs' debug layers as a second target of a mind's attention (#633), off by default.
````

Before: `add_test(NAME kinetra_evo_arguments:school-debug-layers`

## Line 228

````cmake
# A pupil's exam on unseen seeds (#644): Dotio's pupil of seed 1 on seed 101. About 95 s in the
````

Before: `add_test(NAME kinetra_evo_arguments:school-exam COMMAND kinetra_evo --school-exam 1 --school dotio)`

## Line 229

````cmake
# coverage job, and over 120 s on a slow runner: the limit leaves a runner 2x slower room (#875).
````

Before: `add_test(NAME kinetra_evo_arguments:school-exam COMMAND kinetra_evo --school-exam 1 --school dotio)`

## Line 246

````cmake
# A stored world would lose the food and the missing rescue of one line (#999).
````

Before: `kinetra_lab_add_argument_check(kinetra_evo_arguments:save-world-of-one-founder kinetra_evo`

## Line 285

````cmake
# Hunters without a school join a meadow without one: 48 grazers and 5 hunters, counted
````

Before: `add_test(NAME kinetra_evo_arguments:hunters COMMAND kinetra_evo --unschooled --hunters random`

## Line 286

````cmake
# in the census's last two columns.
````

Before: `add_test(NAME kinetra_evo_arguments:hunters COMMAND kinetra_evo --unschooled --hunters random`

## Line 371

````cmake
# Food in patches is named before the census, which starts with the usual 160 pieces.
````

Before: `add_test(NAME kinetra_evo_arguments:no-bodies COMMAND kinetra_evo --unschooled --no-bodies --seconds 1)`

## Line 372

````cmake
# Without bodies creatures pass through each other, as before v0.3.0; a school or a tournament
````

Before: `add_test(NAME kinetra_evo_arguments:no-bodies COMMAND kinetra_evo --unschooled --no-bodies --seconds 1)`

## Line 373

````cmake
# keeps the rules it was held under, so it refuses the option.
````

Before: `add_test(NAME kinetra_evo_arguments:no-bodies COMMAND kinetra_evo --unschooled --no-bodies --seconds 1)`

## Line 377

````cmake
# A child's hue and pattern drift, and the meadow is the same: the census of one second.
````

Before: `add_test(NAME kinetra_evo_arguments:body-drift COMMAND kinetra_evo --unschooled --body-drift 0.1 --seconds 1)`

## Line 381

````cmake
# A child's temperament drifts; in the first second no child is born yet.
````

Before: `add_test(NAME kinetra_evo_arguments:temperament-drift`

## Line 386

````cmake
# A line's mutation factors adapt at birth; in the first second no child is born yet.
````

Before: `add_test(NAME kinetra_evo_arguments:evolve-mutation`

## Line 391

````cmake
# A world of minds (#651), of converted reflex founders: it says so, and its census starts
````

Before: `add_test(NAME kinetra_evo_arguments:brain-kind COMMAND kinetra_evo --unschooled --brain-kind mind --seconds 1)`

## Line 392

````cmake
# with its 48 founders.
````

Before: `add_test(NAME kinetra_evo_arguments:brain-kind COMMAND kinetra_evo --unschooled --brain-kind mind --seconds 1)`

## Line 396

````cmake
# Reward learning in a world of minds (#651 step 3): it says its rate, and the census starts
````

Before: `add_test(NAME kinetra_evo_arguments:reward`

## Line 397

````cmake
# as the world without it.
````

Before: `add_test(NAME kinetra_evo_arguments:reward`

## Line 405

````cmake
# A run observed writes its files and says how many observations it made: one a minute
````

Before: `add_test(NAME kinetra_evo_arguments:observe COMMAND kinetra_evo --unschooled --settle --seconds 65`

## Line 406

````cmake
# and one at the end.
````

Before: `add_test(NAME kinetra_evo_arguments:observe COMMAND kinetra_evo --unschooled --settle --seconds 65`

## Line 414

````cmake
# One line (#945): one grazer at the start, and none walks in when it is the only one. Its
````

Before: `add_test(NAME kinetra_evo_arguments:one-founder COMMAND kinetra_evo --unschooled --one-founder --seconds 2)`

## Line 415

````cmake
# meadow starts sparse (#999): 60 pieces of food, not 160.
````

Before: `add_test(NAME kinetra_evo_arguments:one-founder COMMAND kinetra_evo --unschooled --one-founder --seconds 2)`

## Line 419

````cmake
# Ada's line (#1032): a settling meadow of one graduate prints the ladder the window's chips
````

Before: `add_test(NAME kinetra_evo_arguments:one-line-ladder`

## Line 420

````cmake
# show, at the times tools/evo_observe/pace.py reads for seed 1 (findings.md, the sparse meadow).
````

Before: `add_test(NAME kinetra_evo_arguments:one-line-ladder`

## Line 425

````cmake
# The sparse meadow of one line (#999) grows 2 pieces a second: 60 + 2 * 2 = 64 after two
````

Before: `add_test(NAME kinetra_evo_arguments:one-founder-regrowth COMMAND kinetra_evo --unschooled --one-founder --seconds 2)`

## Line 426

````cmake
# seconds in which the founder eats none.
````

Before: `add_test(NAME kinetra_evo_arguments:one-founder-regrowth COMMAND kinetra_evo --unschooled --one-founder --seconds 2)`

## Line 430

````cmake
# ... and holds at most 160 pieces: the line of seed 1 dies out within a minute, and the
````

Before: `add_test(NAME kinetra_evo_arguments:one-founder-food-limit COMMAND kinetra_evo --unschooled --one-founder`

## Line 431

````cmake
# food stops at the limit, not at the default 260.
````

Before: `add_test(NAME kinetra_evo_arguments:one-founder-food-limit COMMAND kinetra_evo --unschooled --one-founder`

## Line 436

````cmake
# Under flow the plants bear the food (#999): the line names only the food at the start.
````

Before: `add_test(NAME kinetra_evo_arguments:one-founder-flow COMMAND kinetra_evo --unschooled --one-founder`

## Line 441

````cmake
# The issue's promise on seeds 1 to 10 (#999): a family at minute four, with FIRE and HUT on time.
````

Before: `add_test(NAME kinetra_evo_arguments:one-founder-pace COMMAND ${CMAKE_COMMAND}`

## Line 445

````cmake
# One line beside hunters (#945): the grazers get no rescue, but hunters that die out
````

Before: `add_test(NAME kinetra_evo_arguments:one-founder-hunters COMMAND kinetra_evo --unschooled --one-founder`

## Line 446

````cmake
# still walk in, so the rescued column counts them.
````

Before: `add_test(NAME kinetra_evo_arguments:one-founder-hunters COMMAND kinetra_evo --unschooled --one-founder`

## Line 451

````cmake
# A meadow of the mute: after two seconds, the last column counts nobody calling.
````

Before: `add_test(NAME kinetra_evo_arguments:handicap COMMAND kinetra_evo --unschooled --handicap mute --seconds 2)`

## Line 455

````cmake
# A settling meadow says so before the census and sums up its camps and its work after it.
````

Before: `add_test(NAME kinetra_evo_arguments:settle COMMAND kinetra_evo --unschooled --settle --seconds 5)`

## Line 459

````cmake
# With one craft the ladder ends at fire, and the summary names no other.
````

Before: `add_test(NAME kinetra_evo_arguments:crafts COMMAND kinetra_evo --unschooled --settle --crafts 1 --seconds 5)`

## Line 463

````cmake
# A run with fixed diligence says so: every grazer has the founders' value.
````

Before: `add_test(NAME kinetra_evo_arguments:diligence`
