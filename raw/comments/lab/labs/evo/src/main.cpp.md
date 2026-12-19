# Comments of labs/evo/src/main.cpp

Raw material, not published: the comments removed from `labs/evo/src/main.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 86

````cpp
/// The columns of the census around those of its tribes, each as wide as its heading needs.
````

Before: `constexpr std::array<std::string_view, 2> first_columns{"seconds", "creatures"};`

## Line 88

````cpp
/// `mut rate` and `mut step` are the mean mutation chance and strength factors of the living.
````

Before: `constexpr std::array<std::string_view, 14> last_columns{`

## Line 92

````cpp
/// The tribes a census counts apart, by the name of the school each went to and in the order of
````

Before: `using TribeNames = std::span<const std::string_view>;`

## Line 93

````cpp
/// their numbers: the labs' schools, or for a world of graduates the habitats' schools.
````

Before: `using TribeNames = std::span<const std::string_view>;`

## Line 99

````cpp
/// Simulated seconds between two lines of the census unless --report says otherwise.
````

Before: `constexpr std::uint64_t default_report = 30;`

## Line 101

````cpp
/// Simulated seconds between two stored generations unless --save-every says otherwise.
````

Before: `constexpr std::uint64_t default_keep = 60;`

## Line 103

````cpp
/// The first unseen seed of a pupil's exam (--school-exam), and the most exam seeds.
````

Before: `constexpr std::uint32_t exam_first_seed = 101;`

## Line 125

````cpp
// The living per school; a meadow without school counts as Demo's column.
````

Before: `for (std::size_t tribe = 0; tribe < tribes.size(); ++tribe)`

## Line 146

````cpp
/// The ladder of a world of one line, as the window's chips show it: each rung reached with
````

Before: `void print_ladder(const evo::Ladder &ladder, float tick_seconds) {`

## Line 147

````cpp
/// its time, rounded to whole seconds as tools/evo_observe/pace.py prints it, and the line's
````

Before: `void print_ladder(const evo::Ladder &ladder, float tick_seconds) {`

## Line 148

````cpp
/// generation then: `Ladder: CHILD 5 s (gen 1), CAMP 28 s (gen 2), FIRE -, HUT -, FIELD -`.
````

Before: `void print_ladder(const evo::Ladder &ladder, float tick_seconds) {`

## Line 162

````cpp
/// The crafts by name, in the order of the ladder.
````

Before: `constexpr std::array<std::string_view, evo::craft_count> craft_names{`

## Line 166

````cpp
/// What a settling world came to: its camps and what stands there, who knows which craft,
````

Before: `void print_settling(const evo::World &world) {`

## Line 167

````cpp
/// the work done, and from the chronicle each tribe's first camp, finds, fire, hut, field, kiln and engine.
````

Before: `void print_settling(const evo::World &world) {`

## Line 192

````cpp
// Each tribe's first of each kind, in the order they happened.
````

Before: `struct First {`

## Line 274

````cpp
/// The founders of a run for `seed` (evo::school::founders); prints what each school did, and
````

Before: `std::vector<evo::Founder> founders_for(std::uint32_t seed, Schools schools,`

## Line 275

````cpp
/// which founders went to none.
````

Before: `std::vector<evo::Founder> founders_for(std::uint32_t seed, Schools schools,`

## Line 296

````cpp
/// Prints the exam of each grazer pupil that `schools` give for `seed`, as founders_for()
````

Before: `void print_school_exam(std::uint32_t seed, Schools schools, evo::BrainKind kind,`

## Line 297

````cpp
/// teaches it: its error (evo::mean_error()) over the curriculum of its lab, each scene once as
````

Before: `void print_school_exam(std::uint32_t seed, Schools schools, evo::BrainKind kind,`

## Line 298

````cpp
/// the lab's own, on the `count` unseen exam seeds 101, 102 and on. The exam's curriculum is the
````

Before: `void print_school_exam(std::uint32_t seed, Schools schools, evo::BrainKind kind,`

## Line 299

````cpp
/// default one, whatever `watching` taught, so pupils taught with and without an option of the
````

Before: `void print_school_exam(std::uint32_t seed, Schools schools, evo::BrainKind kind,`

## Line 300

````cpp
/// school are examined on the same lessons (#644).
````

Before: `void print_school_exam(std::uint32_t seed, Schools schools, evo::BrainKind kind,`

## Line 324

````cpp
/// The founders of a world of graduates: those of the release's stored schools, a tribe per
````

Before: `std::vector<evo::Founder> graduates_for(std::uint32_t seed, std::optional<HunterSchool> hunters,`

## Line 325

````cpp
/// habitat's school (evo::graduate_founders), and with `hunters` a hunter founder as
````

Before: `std::vector<evo::Founder> graduates_for(std::uint32_t seed, std::optional<HunterSchool> hunters,`

## Line 326

````cpp
/// founders_for() gives one, of `kind`. Prints which schools they are of.
````

Before: `std::vector<evo::Founder> graduates_for(std::uint32_t seed, std::optional<HunterSchool> hunters,`

## Line 341

````cpp
// Only the hunters' founder goes to a lab's school now; founders_for() without
````

Before: `if (*hunters == HunterSchool::random)`

## Line 342

````cpp
// grazers' schools would print that the founders are random.
````

Before: `if (*hunters == HunterSchool::random)`

## Line 358

````cpp
/// Where a run in a window starts from, for the hand's hunter (hand_hunter()).
````

Before: `enum class Origin { founded, release, stored };`

## Line 361

````cpp
/// The founder the hand's HUNTERS releases copies of in a window (#694): the run's own hunter
````

Before: `std::optional<evo::Founder> hand_hunter(std::span<const evo::Founder> founders, Origin origin, bool schooled,`

## Line 362

````cpp
/// founder among `founders` where it has one; for a founded run without one the hunters' pupil
````

Before: `std::optional<evo::Founder> hand_hunter(std::span<const evo::Founder> founders, Origin origin, bool schooled,`

## Line 363

````cpp
/// of Demo for `seed`, as `--hunters demo` makes it (`schooled`), or a random hunter where the
````

Before: `std::optional<evo::Founder> hand_hunter(std::span<const evo::Founder> founders, Origin origin, bool schooled,`

## Line 364

````cpp
/// run has no schools; for the release's open world the hunter stored with it
````

Before: `std::optional<evo::Founder> hand_hunter(std::span<const evo::Founder> founders, Origin origin, bool schooled,`

## Line 365

````cpp
/// (evo::stored_open_world_hunter(), #910); for another stored world without one none, so its
````

Before: `std::optional<evo::Founder> hand_hunter(std::span<const evo::Founder> founders, Origin origin, bool schooled,`

## Line 366

````cpp
/// hand has no HUNTERS. The pupil goes to school before the window opens, as long as a grazer
````

Before: `std::optional<evo::Founder> hand_hunter(std::span<const evo::Founder> founders, Origin origin, bool schooled,`

## Line 367

````cpp
/// pupil does, and prints its school as founders_for() does.
````

Before: `std::optional<evo::Founder> hand_hunter(std::span<const evo::Founder> founders, Origin origin, bool schooled,`

## Line 374

````cpp
// Say where the hand's hunter comes from, as the founded runs below do: the smoke runs of
````

Before: `if (origin == Origin::release) {`

## Line 375

````cpp
// the stored worlds read it (#910).
````

Before: `if (origin == Origin::release) {`

## Line 384

````cpp
// Demo's pupil takes as long as one grazer pupil: say so, as founders_for() does.
````

Before: `if (!schooled) {`

## Line 401

````cpp
/// What a run starts from: its founders, and the settings of its meadow.
````

Before: `struct Start {`

## Line 407

````cpp
/// A stored generation as the start of a run: its brains as founders, and settings that put
````

Before: `Start loaded(const std::string &path) {`

## Line 408

````cpp
/// each of them in the meadow once, exactly as stored.
````

Before: `Start loaded(const std::string &path) {`

## Line 417

````cpp
// Each creature once: the meadow makes the grazers first, then the hunters.
````

Before: `start.settings.hunters = static_cast<int>(`

## Line 431

````cpp
/// Whether the option at `i` is followed by its value: an argument that is no option itself.
````

Before: `bool has_value(const std::vector<std::string> &arguments, std::size_t i) {`

## Line 436

````cpp
/// Writes the creatures of `world` into `directory` as evo-seed<seed>-<seconds>s.evo.
````

Before: `void save(const evo::World &world, std::uint32_t seed, const std::filesystem::path &directory,`

## Line 449

````cpp
/// Step of gradient descent toward a better fed neighbor with --imitation: of 0.01 to 0.3,
````

Before: `constexpr float imitation_rate = 0.03f;`

## Line 450

````cpp
/// 0.03 let random brains eat the most (labs/evo/findings.md, "Imitation within a lifetime";
````

Before: `constexpr float imitation_rate = 0.03f;`

## Line 451

````cpp
/// labs/evo/docs/minds.md).
````

Before: `constexpr float imitation_rate = 0.03f;`

## Line 454

````cpp
/// The text of a creature code given as itself, or as the path of a file that holds it.
````

Before: `std::string code_text(const std::string &given) {`

## Line 560

````cpp
// Keep input order within a tie and give tied entries the same place.
````

Before: `std::stable_sort(standings.begin(), standings.end(), [](const Standing &left, const Standing &right) {`

## Line 595

````cpp
// Replay on the same terrain with tribes swapped so both entries take each start.
````

Before: `const auto second = tournament_leg(entries[right], entries[left], rules);`

## Line 607

````cpp
/// The lab's school a tribe's founder went to, as a census column names it; the one tribe of
````

Before: `std::string_view line_name(std::uint8_t tribe, Schools schools) {`

## Line 608

````cpp
/// founders without school is `none`.
````

Before: `std::string_view line_name(std::uint8_t tribe, Schools schools) {`

## Line 615

````cpp
/// Holds a habitat's school, prints each class's graduate with its exam as the class ends, and
````

Before: `void hold_school(const evo::Course &course, std::uint32_t first_seed, int classes, Schools schools,`

## Line 616

````cpp
/// then writes the school's record to `path`, replacing a record that was there.
````

Before: `void hold_school(const evo::Course &course, std::uint32_t first_seed, int classes, Schools schools,`

## Line 619

````cpp
// A school takes minutes: refuse a path that cannot be written before any class, and
````

Before: `if (!std::ofstream(kinetra_lab::utf8_path(path), std::ios::app))`

## Line 620

````cpp
// leave a record that is there as it is until the new one is whole.
````

Before: `if (!std::ofstream(kinetra_lab::utf8_path(path), std::ios::app))`

## Line 651

````cpp
// A class takes a while: show its row as it ends.
````

Before: `std::cout << '\n' << std::flush;`

## Line 668

````cpp
/// Sends the hunters' pupil of Demo for `seed` to school, of reflex brains, as the launcher's
````

Before: `void hold_hunter(std::uint32_t seed, const std::string &path) {`

## Line 669

````cpp
/// hand gets it, and writes its creature code to `path`, replacing a code that was there: the
````

Before: `void hold_hunter(std::uint32_t seed, const std::string &path) {`

## Line 670

````cpp
/// hunter founder stored with the release's open world (evo::stored_open_world_hunter()).
````

Before: `void hold_hunter(std::uint32_t seed, const std::string &path) {`

## Line 688

````cpp
/// Prints the schools of this release, a line per habitat: its graduates and what their exams
````

Before: `void print_stored_schools() {`

## Line 689

````cpp
/// came to together.
````

Before: `void print_stored_schools() {`

## Line 714

````cpp
/// Simulated seconds each row of the speed table runs before it is timed, so that the first
````

Before: `constexpr double speed_warm_up = 2;`

## Line 715

````cpp
/// decisions and the first food eaten are behind it, and those it is timed over by default.
````

Before: `constexpr double speed_warm_up = 2;`

## Line 719

````cpp
/// Prints how fast a tick runs against the population (#649): for the meadow and for a
````

Before: `void print_speed_table(std::uint32_t seed, std::uint64_t seconds, evo::BrainKind brain_kind,`

## Line 720

````cpp
/// settling open world, each grown by evo::crowd_settings() to every population of
````

Before: `void print_speed_table(std::uint32_t seed, std::uint64_t seconds, evo::BrainKind brain_kind,`

## Line 721

````cpp
/// evo::crowd_populations and founded by the graduates of the stored schools on `seed`, the
````

Before: `void print_speed_table(std::uint32_t seed, std::uint64_t seconds, evo::BrainKind brain_kind,`

## Line 722

````cpp
/// ticks per second of wall time on this thread over `seconds` simulated seconds. The
````

Before: `void print_speed_table(std::uint32_t seed, std::uint64_t seconds, evo::BrainKind brain_kind,`

## Line 723

````cpp
/// creatures column is the mean of the living over the timed ticks, as the world fed them.
````

Before: `void print_speed_table(std::uint32_t seed, std::uint64_t seconds, evo::BrainKind brain_kind,`

## Line 777

````cpp
/// Prints the code of the living creature with the most children, the oldest of equals.
````

Before: `void print_code(const evo::World &world) {`

## Line 793

````cpp
/// Where `--save` and `--save-world` keep what they store when given no directory or file: the
````

Before: `class Saves {`

## Line 794

````cpp
/// run's store (`--data`), opened only then, with the time stamp of the run's start.
````

Before: `class Saves {`

## Line 801

````cpp
/// Stores the creatures of `world` as the generation at `seconds`.
````

Before: `void generation(const evo::World &world, std::uint64_t seconds) const {`

## Line 805

````cpp
/// Stores `world` whole, and says where.
````

Before: `void world(const evo::World &world) const {`

## Line 811

````cpp
/// The store, as a person finds it: its folder, or that it keeps nothing past the run.
````

Before: `[[nodiscard]] std::string where() const {`

## Line 829

````cpp
/// Runs a meadow without a window for `seconds` simulated seconds and prints its census
````

Before: `evo::World print_run(evo::World world, std::uint64_t seconds, std::uint64_t report,`

## Line 830

````cpp
/// every `report` of them; with a directory in `keep`, stores the generation there every
````

Before: `evo::World print_run(evo::World world, std::uint64_t seconds, std::uint64_t report,`

## Line 831

````cpp
/// `keep_every` simulated seconds and at the end, or in `saves` when `keep` is empty
````

Before: `evo::World print_run(evo::World world, std::uint64_t seconds, std::uint64_t report,`

## Line 832

````cpp
/// (evo::saves); with a directory in `observe`, writes what happens there (evo::Observatory).
````

Before: `evo::World print_run(evo::World world, std::uint64_t seconds, std::uint64_t report,`

## Line 833

````cpp
/// Returns the meadow as it ends.
````

Before: `evo::World print_run(evo::World world, std::uint64_t seconds, std::uint64_t report,`

## Line 834

````cpp
/// Writes to `run_log` the rift's opening and, through the observatory, what it observes; a tick
````

Before: `evo::World print_run(evo::World world, std::uint64_t seconds, std::uint64_t report,`

## Line 835

````cpp
/// that throws leaves the run log's fault files (kinetra_lab::RunLog::write_fault()).
````

Before: `evo::World print_run(evo::World world, std::uint64_t seconds, std::uint64_t report,`

## Line 846

````cpp
// A census, and a stored generation, each time the simulated seconds pass the next
````

Before: `const auto begin = world.seconds(), end = begin + static_cast<double>(seconds);`

## Line 847

````cpp
// multiple of its interval.
````

Before: `const auto begin = world.seconds(), end = begin + static_cast<double>(seconds);`

## Line 848

````cpp
// Counted from where the world stands: a stored world goes on from its own seconds.
````

Before: `const auto begin = world.seconds(), end = begin + static_cast<double>(seconds);`

## Line 853

````cpp
// A world of one line climbs the ladder that Evo's window shows (#1032).
````

Before: `const bool one_line = evo::configuration_of(world.settings()) == evo::Configuration::one_line;`

## Line 857

````cpp
// The running tick, which the chronicle's events carry too.
````

Before: `log.set_time({world.ticks(), 0});`

## Line 859

````cpp
// A tick that throws leaves the log's last records and the world's snapshot behind.
````

Before: `kinetra_lab::guarded_tick(`

## Line 911

````cpp
/// The world stored in `file`, to go on under the rules of this program: those of
````

Before: `template <class Adjust> evo::World restored_world(std::istream &file, Adjust adjust) {`

## Line 912

````cpp
/// with_patches() when the stored world has patches, and what `adjust` sets.
````

Before: `template <class Adjust> evo::World restored_world(std::istream &file, Adjust adjust) {`

## Line 914

````cpp
// Once for its shape, which decides the rules, and once more under them.
````

Before: `const bool patches = evo::World::restored(file, {}).settings().food_patches > 0;`

## Line 923

````cpp
/// Writes `world` whole to `path`.
````

Before: `void save_world(const evo::World &world, const std::string &path) {`

## Line 932

````cpp
// namespace
````

Before: `int main(int argc, char **argv) {`

## Line 936

````cpp
// UTF-8 on every platform: the narrow argv holds the code page on Windows (#925).
````

Before: `const auto arguments = kinetra_lab::utf8_arguments(argc, argv);`

## Line 972

````cpp
// The run's store (kinetra_lab::run_store); only the windowed session reads it, with the
````

Before: `std::optional<std::string> data;`

## Line 973

````cpp
// run's saved settings, and a run without one that saves without a directory or file.
````

Before: `std::optional<std::string> data;`

## Line 975

````cpp
// The run log (kinetra_lab/run_log.h): the meadow without a window and the windowed run.
````

Before: `kinetra_lab::LogOptions log_options;`

## Line 1128

````cpp
// The table takes a seed, a length, the kind of brain and the movement it times;
````

Before: `const int given = 2 + (seed_given ? 2 : 0) + (seconds ? 2 : 0) + (brain_kind ? 2 : 0) +`

## Line 1129

````cpp
// every other option would change what it times.
````

Before: `const int given = 2 + (seed_given ? 2 : 0) + (seconds ? 2 : 0) + (brain_kind ? 2 : 0) +`

## Line 1220

````cpp
// A founded world takes its kind from the option; a stored one, a code or a generation
````

Before: `if (reward.value_or(0.f) > 0 && brain_kind != evo::BrainKind::mind && !load && !duel && !from_world &&`

## Line 1221

````cpp
// may be of minds without it, and the world itself refuses reward for reflex brains.
````

Before: `if (reward.value_or(0.f) > 0 && brain_kind != evo::BrainKind::mind && !load && !duel && !from_world &&`

## Line 1230

````cpp
// A world of one line has its own food and no rescue, which a stored world does not keep
````

Before: `if (keep_world && (duel || load || one_founder))`

## Line 1231

````cpp
// (#999): loaded again, it would go on by the lab's own rules.
````

Before: `if (keep_world && (duel || load || one_founder))`

## Line 1297

````cpp
// The labs' schools teach pupils of the world's kind: minds learn attention there (#651).
````

Before: `const auto live_kind = brain_kind.value_or(evo::BrainKind::reflex);`

## Line 1299

````cpp
// A stored world goes on as it stands; any other run is founded now.
````

Before: `std::optional<evo::World> stored;`

## Line 1312

````cpp
// A world of bodies goes on as bodies: as glides it would drop every turn.
````

Before: `if (movement == evo::Movement::glide && stored->settings().movement == evo::Movement::body)`

## Line 1316

````cpp
// A stored world keeps its ecology: an explicit other one is refused rather than ignored.
````

Before: `if (ecology && *ecology != stored->settings().ecology)`

## Line 1344

````cpp
// A duel sets its second creature apart; any other run is of one kind throughout.
````

Before: `for (auto &founder : start.founders)`

## Line 1352

````cpp
// One line (#945): the first grazer founder alone, and no grazer walks in when the
````

Before: `evo::found_one_line(start.settings);`

## Line 1353

````cpp
// line thins, so the line may die out. A sparse meadow that grows back slowly keeps
````

Before: `evo::found_one_line(start.settings);`

## Line 1354

````cpp
// the line a family of about ten by the first night, with FIRE and HUT on time
````

Before: `evo::found_one_line(start.settings);`

## Line 1355

````cpp
// (#999, findings.md#the-pace-of-one-line).
````

Before: `evo::found_one_line(start.settings);`

## Line 1359

````cpp
// Under flow the plants bear the food, at their own rate and up to their own limit.
````

Before: `if (ecology.value_or(evo::Ecology::pieces) == evo::Ecology::pieces)`

## Line 1366

````cpp
// Founders of minds (a code or a generation) found a world of minds unless told otherwise.
````

Before: `if (std::ranges::any_of(start.founders, [](const evo::Founder &founder) {`

## Line 1371

````cpp
// A founded world moves as bodies unless told otherwise (#713). Not in lives_on(),
````

Before: `start.settings.movement = evo::default_movement;`

## Line 1372

````cpp
// which also adjusts a stored world: that keeps the movement it was stored with.
````

Before: `start.settings.movement = evo::default_movement;`

## Line 1387

````cpp
// A world of one line has night and day (found_one_line()), but not with hunters of its
````

Before: `if (start.settings.night.on && !night &&`

## Line 1388

````cpp
// own, which keep their rescue, nor under flow, whose star keeps its own night.
````

Before: `if (start.settings.night.on && !night &&`

## Line 1395

````cpp
// Night and day (#1048): hunters come only by night, so none of the world's own.
````

Before: `start.settings.night.on = *night != "off";`

## Line 1396

````cpp
// A world of one line has them already (found_one_line()); off turns them off.
````

Before: `start.settings.night.on = *night != "off";`

## Line 1420

````cpp
// The run's log, from here on: the modes above return before it. Before the window, so
````

Before: `const auto world_seed = stored ? stored->seed() : seed;`

## Line 1421

````cpp
// the runtime's warnings land in it.
````

Before: `const auto world_seed = stored ? stored->seed() : seed;`

## Line 1436

````cpp
// A world of graduates has a tribe per habitat's school, one more than the labs'
````

Before: `const bool of_graduates =`

## Line 1437

````cpp
// schools give; a stored world is told by the tribes of its founders.
````

Before: `const bool of_graduates =`

## Line 1470

````cpp
// The run's store and saved settings, made before the window opens, so a refused
````

Before: `const auto store = kinetra_lab::run_store(data);`

## Line 1471

````cpp
// `--data` opens none. A recording keeps no memory, so what it films never depends on
````

Before: `const auto store = kinetra_lab::run_store(data);`

## Line 1472

````cpp
// a person's settings; the windowed run shares one with every later start.
````

Before: `const auto store = kinetra_lab::run_store(data);`

## Line 1504

````cpp
// Alone, HABITATS opens Evo's own page instead of ending the program, with the launcher's
````

Before: `run_log.log().info("evo.session", "started", {{"seed", world_seed}});`

## Line 1505

````cpp
// first habitat selected whatever --habitat or a loaded world started. A habitat started
````

Before: `run_log.log().info("evo.session", "started", {{"seed", world_seed}});`

## Line 1506

````cpp
// there takes --seed (1 by default), not a loaded world's seed, and sends its founders to
````

Before: `run_log.log().info("evo.session", "started", {{"seed", world_seed}});`

## Line 1507

````cpp
// school as the launcher does, with the run's store and settings in its memory.
````

Before: `run_log.log().info("evo.session", "started", {{"seed", world_seed}});`
