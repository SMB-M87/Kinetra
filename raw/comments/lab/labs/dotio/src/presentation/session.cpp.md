# Comments of labs/dotio/src/presentation/session.cpp

Raw material, not published: the comments removed from `labs/dotio/src/presentation/session.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 42

````cpp
/// The SIM CONTROLS lines of Dotio's settings panel: its own keys. The shared time keys are
````

Before: `std::vector<std::string> sim_controls() {`

## Line 43

````cpp
/// debug controls (kinetra_lab::settings_rows()).
````

Before: `std::vector<std::string> sim_controls() {`

## Line 51

````cpp
/// MY DATA's action rows `data` with RESET HUD after them, which calls `reset`: Dotio's action
````

Before: `std::vector<kinetra::ActionRow> with_reset_hud(std::vector<kinetra::ActionRow> data,`

## Line 52

````cpp
/// rows of the settings panel.
````

Before: `std::vector<kinetra::ActionRow> with_reset_hud(std::vector<kinetra::ActionRow> data,`

## Line 59

````cpp
/// `input` without the mouse's presses and the `fingers` the HUD holds, which a grip or a
````

Before: `kinetra::Input without_pointer(kinetra::Input input, const std::vector<std::int64_t> &fingers) {`

## Line 60

````cpp
/// button has taken: the keys still move, and a finger on a stick still moves and aims.
````

Before: `kinetra::Input without_pointer(kinetra::Input input, const std::vector<std::int64_t> &fingers) {`

## Line 70

````cpp
/// The saved settings a session of `guide` reads and writes: those of its run, or none for a
````

Before: `kinetra_lab::SavedSet saved_of(const std::shared_ptr<kinetra_lab::GuideMemory> &guide) {`

## Line 71

````cpp
/// memory whose settings last only the run (a test's, a capture's), like the difficulty.
````

Before: `kinetra_lab::SavedSet saved_of(const std::shared_ptr<kinetra_lab::GuideMemory> &guide) {`

## Line 76

````cpp
/// The store a session keeps Dotio's record in: `store`, the run's, unless `guide` is a capture's
````

Before: `std::shared_ptr<kinetra_lab::Store> record_store_of(const std::shared_ptr<kinetra_lab::GuideMemory> &guide,`

## Line 77

````cpp
/// or the tour's memory (it reads no saved settings), whose rounds must not touch a person's
````

Before: `std::shared_ptr<kinetra_lab::Store> record_store_of(const std::shared_ptr<kinetra_lab::GuideMemory> &guide,`

## Line 78

````cpp
/// record; those get a MemoryStore of their own.
````

Before: `std::shared_ptr<kinetra_lab::Store> record_store_of(const std::shared_ptr<kinetra_lab::GuideMemory> &guide,`

## Line 86

````cpp
/// What the end screen's frame took: nothing, PLAY AGAIN (with the seed field's entry), NEW, or
````

Before: `enum class EndChoice { none, play, new_maze, launcher };`

## Line 87

````cpp
/// LAUNCHER (#1056).
````

Before: `enum class EndChoice { none, play, new_maze, launcher };`

## Line 90

````cpp
/// A seed nobody chose, for NEW and an empty entry.
````

Before: `std::uint32_t random_seed() {`

## Line 96

````cpp
/// The seed of the world that runs and the balance the session started with: PLAY AGAIN on
````

Before: `std::uint32_t seed_;`

## Line 97

````cpp
/// the same seed starts this world over (#477). Declared before the application they make.
````

Before: `std::uint32_t seed_;`

## Line 101

````cpp
/// The ticks the session has run, for the log's time.
````

Before: `std::uint64_t ticks_{};`

## Line 103

````cpp
/// The run's store and the settings it keeps, for the HUD's places (hud_file.h), and the
````

Before: `std::shared_ptr<kinetra_lab::Store> store_;`

## Line 104

````cpp
/// places, read when the session starts.
````

Before: `std::shared_ptr<kinetra_lab::Store> store_;`

## Line 108

````cpp
/// Where the record is kept (record_store_of()) and the book, read when the session starts.
````

Before: `std::shared_ptr<kinetra_lab::Store> record_store_;`

## Line 111

````cpp
/// The grips that move the map and the bars in play, and their drags.
````

Before: `dotio::HudGrips grips_;`

## Line 113

````cpp
/// Whether the mouse's press went down on the HUD (a grip, a button, the small map): it is
````

Before: `bool hud_press_{};`

## Line 114

````cpp
/// the HUD's until the button goes up, so a held press on a button never shoots.
````

Before: `bool hud_press_{};`

## Line 117

````cpp
/// The run's accessibility settings, which the CALM MODE row borrows.
````

Before: `std::shared_ptr<kinetra::Accessibility> accessibility_;`

## Line 119

````cpp
/// MY DATA's rows of the run (kinetra_lab::data_rows_of()), which the settings panel copies.
````

Before: `std::vector<kinetra::ActionRow> my_data_;`

## Line 121

````cpp
/// The run's sound settings, which the SOUND row borrows, the effects queued for render(),
````

Before: `kinetra_lab::SoundCues sound_;`

## Line 122

````cpp
/// and what the last frame showed of the world, to tell this frame's moments.
````

Before: `kinetra_lab::SoundCues sound_;`

## Line 125

````cpp
// Declared after the application and the settings whose flags it borrows.
````

Before: `kinetra::SettingsOverlay settings_{`

## Line 136

````cpp
/// The debug panel; the application supplies its rows.
````

Before: `kinetra::DebugMenu menu_;`

## Line 139

````cpp
// Explain mode and the `?` button (labs/dotio/docs/cards.md).
````

Before: `kinetra_lab::Guide guide_;`

## Line 141

````cpp
// The on-screen controls, and the actions of the frame before, which they and the pan
````

Before: `kinetra::ui::TouchControls<dotio::Action> controls_{dotio::touch_controls()};`

## Line 142

````cpp
// read the next frame from.
````

Before: `kinetra::ui::TouchControls<dotio::Action> controls_{dotio::touch_controls()};`

## Line 145

````cpp
/// The minimap's widget state, so a press held across frames stays one press.
````

Before: `kinetra::ui::FrameState map_state_;`

## Line 148

````cpp
/// The end of a round (#476): the slow-down started at the death, then the card and its
````

Before: `kinetra::Slowdown slowdown_{end_slowdown(false)};`

## Line 149

````cpp
/// state once the slow-down is done, and what the round's time did that keeps it from
````

Before: `kinetra::Slowdown slowdown_{end_slowdown(false)};`

## Line 150

````cpp
/// counting. reset_count() of the round that runs, to start round_time_ over.
````

Before: `kinetra::Slowdown slowdown_{end_slowdown(false)};`

## Line 156

````cpp
/// The end screen's seed field (#477): the seed of the run when the card shows, then what
````

Before: `ui::TextFieldState seed_field_;`

## Line 157

````cpp
/// the player types; and whether the last entry was refused.
````

Before: `ui::TextFieldState seed_field_;`

## Line 160

````cpp
/// The end screen's LAUNCHER (or Escape) was taken: request() asks for the menu.
````

Before: `bool leave_{};`

## Line 163

````cpp
/// Starts the slow-down at a death, runs it by `elapsed` real seconds and shows the card
````

Before: `void follow_round_end(double elapsed, bool modal) {`

## Line 164

````cpp
/// once it is done. Nothing runs while `modal`: the settings panel holds the moment.
````

Before: `void follow_round_end(double elapsed, bool modal) {`

## Line 187

````cpp
/// Offers the round of `end` to the record book and saves the book when it changed, once per
````

Before: `dotio::RecordShown keep_record(const dotio::RoundEnd &end) {`

## Line 188

````cpp
/// round, as its card is built; returns what the card shows of it. The one place a round's
````

Before: `dotio::RecordShown keep_record(const dotio::RoundEnd &end) {`

## Line 189

````cpp
/// end reaches the record (#477 keeps the round's replay here).
````

Before: `dotio::RecordShown keep_record(const dotio::RoundEnd &end) {`

## Line 197

````cpp
// A store that throws (a full disk) or numbers the book refuses: the round still ends.
````

Before: `shown.save_failed = shown.new_record;`

## Line 202

````cpp
/// What the end screen may act on this frame: nothing but the pointer's place while the
````

Before: `kinetra::Input end_screen_input(const kinetra::Input &pointer, bool modal, bool captured) const {`

## Line 203

````cpp
/// settings panel is open or the debug menu holds the pointer (keys, fingers and presses are
````

Before: `kinetra::Input end_screen_input(const kinetra::Input &pointer, bool modal, bool captured) const {`

## Line 204

````cpp
/// theirs), no keys while the menu takes a typed number, and no press on the SETTINGS button.
````

Before: `kinetra::Input end_screen_input(const kinetra::Input &pointer, bool modal, bool captured) const {`

## Line 211

````cpp
// The SETTINGS button stays drawn under the backdrop but opens nothing (#1056): a press
````

Before: `constexpr ui::Rect settings_button{`

## Line 212

````cpp
// that starts on it is nobody's, so reaching for the settings does not play again.
````

Before: `constexpr ui::Rect settings_button{`

## Line 221

````cpp
/// Takes the end screen's `choice`: PLAY AGAIN starts the seed in the field (a random one for
````

Before: `void take(EndChoice choice) {`

## Line 222

````cpp
/// an empty field) and NEW a random one; an entry that is no seed starts nothing and says so
````

Before: `void take(EndChoice choice) {`

## Line 223

````cpp
/// on the card.
````

Before: `void take(EndChoice choice) {`

## Line 240

````cpp
/// Starts a fresh world for `seed` with the session's balance after the card (#477): the
````

Before: `void start_run(std::uint32_t seed) {`

## Line 241

````cpp
/// world, the slow-down and the round's time. The new round runs: a pause or a single step
````

Before: `void start_run(std::uint32_t seed) {`

## Line 242

````cpp
/// queued while the world stood still is dropped, so it does not count against the new round.
````

Before: `void start_run(std::uint32_t seed) {`

## Line 255

````cpp
/// Notes what this frame's time does to the round that runs, before its ticks.
````

Before: `void watch_round_time() {`

## Line 271

````cpp
/// Where the seed field and NEW lie on the end screen in `area`, once the card has faded in:
````

Before: `std::optional<dotio::SeedEntryLayout> seed_rects(const ui::Frame &frame, ui::Rect area) const {`

## Line 272

````cpp
/// before, the card's own figure shows the seed.
````

Before: `std::optional<dotio::SeedEntryLayout> seed_rects(const ui::Frame &frame, ui::Rect area) const {`

## Line 278

````cpp
/// The end screen over `area` with the seed field and NEW over its seed (#477), and what it
````

Before: `EndChoice end_screen_frame(ui::Frame &frame, ui::Rect area, bool drawn_only) {`

## Line 279

````cpp
/// took this frame. `drawn_only` is render()'s frame, whose input repeats advance()'s: it
````

Before: `EndChoice end_screen_frame(ui::Frame &frame, ui::Rect area, bool drawn_only) {`

## Line 280

````cpp
/// draws the field from a copy and takes nothing. While the field has the keys they are the
````

Before: `EndChoice end_screen_frame(ui::Frame &frame, ui::Rect area, bool drawn_only) {`

## Line 281

````cpp
/// field's: Space types a space, and only Enter (the field's submit) or a press plays.
````

Before: `EndChoice end_screen_frame(ui::Frame &frame, ui::Rect area, bool drawn_only) {`

## Line 289

````cpp
// The guide's `?` comes after the card in the frame: covered, it keeps its press. Where
````

Before: `frame.cover(rects && rects->row.contains(pointer) ? rects->row`

## Line 290

````cpp
// the pointer is on the seed's row or on LAUNCHER, that is covered instead: the field,
````

Before: `frame.cover(rects && rects->row.contains(pointer) ? rects->row`

## Line 291

````cpp
// NEW and LAUNCHER come after the card too.
````

Before: `frame.cover(rects && rects->row.contains(pointer) ? rects->row`

## Line 314

````cpp
// Escape leaves as LAUNCHER does, but not while it ends an edit of the seed field.
````

Before: `if (leave || (!typing && frame.input().hit(kinetra::Key::escape)))`

## Line 319

````cpp
// ui::end_screen() reads the confirm keys whatever the field does with them.
````

Before: `const bool taken = typing ? submitted || (go_on && actions.point.started) : go_on;`

## Line 324

````cpp
/// The frame of the UI kit over `input`, with `camera` as render() draws: what this frame
````

Before: `EndChoice ui_frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 325

````cpp
/// shows, registered for explain mode, then the guide. Draws with `runtime`, or nothing
````

Before: `EndChoice ui_frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 326

````cpp
/// without one.
````

Before: `EndChoice ui_frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 327

````cpp
/// While the end screen shows it is the frame's only widget before the guide's `?`, with its
````

Before: `EndChoice ui_frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 328

````cpp
/// seed field and NEW: the HUD under its backdrop takes no press (kinetra::ui::end_screen()).
````

Before: `EndChoice ui_frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 329

````cpp
/// Returns what the screen took; `input` without presses takes no press.
````

Before: `EndChoice ui_frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 343

````cpp
/// The HUD's places with a running drag shown, as render() draws them.
````

Before: `dotio::HudPlaces shown_places(kinetra::Vec2 viewport) const {`

## Line 347

````cpp
/// Whether the end screen's seed field takes the keys.
````

Before: `bool typing() const { return end_screen_ && seed_field_.focused; }`

## Line 349

````cpp
/// RESET HUD: every element back to its automatic place at full opacity, the map unfolded.
````

Before: `void reset_hud() {`

## Line 368

````cpp
// The `?` button takes the press where it lies.
````

Before: `const kinetra::Input input = guide_.world_input(pointer, settings_.visible());`

## Line 372

````cpp
// The panels come first: an open settings panel takes the whole frame, and the debug
````

Before: `kinetra::Input behind_card;`

## Line 373

````cpp
// menu takes the pointer while it is over the menu.
````

Before: `kinetra::Input behind_card;`

## Line 374

````cpp
// While the seed field takes the keys, the panels and the game get none (Escape ends the edit).
````

Before: `kinetra::Input behind_card;`

## Line 375

````cpp
// Under the end screen the panels get nothing but the pointer's place (#1056): neither
````

Before: `kinetra::Input behind_card;`

## Line 376

````cpp
// the panel nor its rows that leave the run open there; the card offers the ways on.
````

Before: `kinetra::Input behind_card;`

## Line 386

````cpp
// The inspector first, where it shows: it draws over the HUD, so a press on it is its
````

Before: `const auto *before = application_.selected_enemy();`

## Line 387

````cpp
// own. Not under the large map, which takes every press.
````

Before: `const auto *before = application_.selected_enemy();`

## Line 407

````cpp
// The HUD's grips come before the map, so a press they take opens no large map; a drag
````

Before: `dotio::MapPress map;`

## Line 408

````cpp
// that runs on over the debug menu or the inspector stays the grip's (both report the
````

Before: `dotio::MapPress map;`

## Line 409

````cpp
// pointer over them, not a press). The minimap: a press on the small map opens the large
````

Before: `dotio::MapPress map;`

## Line 410

````cpp
// one, and any press closes it; neither reaches the world.
````

Before: `dotio::MapPress map;`

## Line 414

````cpp
// Under the end screen the HUD takes no press: the card does.
````

Before: `if (!modal && !end_screen_ && ((!captured && !examination.captured) || dragging)) {`

## Line 431

````cpp
// Behind the settings panel or the end screen the grips let go of a drag without a
````

Before: `grips_ = {};`

## Line 432

````cpp
// drop; over the debug menu or the inspector no drag starts.
````

Before: `grips_ = {};`

## Line 435

````cpp
// A mouse press the HUD took stays the HUD's until the button goes up: a button takes
````

Before: `hud_press_ = (hud_press_ || ((hud.taken || map.taken) && kinetra_lab::pointer_pressed(input))) &&`

## Line 436

````cpp
// only the frame it goes down on.
````

Before: `hud_press_ = (hud_press_ || ((hud.taken || map.taken) && kinetra_lab::pointer_pressed(input))) &&`

## Line 448

````cpp
// While a number is typed into the menu, the keys are the menu's. Behind the settings
````

Before: `kinetra::Input idle;`

## Line 449

````cpp
// panel the game gets nothing but the pointer where it is: an empty frame's pointer at
````

Before: `kinetra::Input idle;`

## Line 450

````cpp
// the origin would read as a mouse move and hide the touch controls after the panel.
````

Before: `kinetra::Input idle;`

## Line 453

````cpp
// A press a grip holds moves no stick and fires nothing.
````

Before: `const kinetra::Input played = modal                               ? idle`

## Line 465

````cpp
// Space, T and V hold the run's time in debug mode only; the world waits behind the
````

Before: `auto &time = application_.time();`

## Line 466

````cpp
// settings panel. The large map is part of play: the world runs on while it shows (#942).
````

Before: `auto &time = application_.time();`

## Line 468

````cpp
// Over the end screen Space continues: it holds no time then.
````

Before: `if (!end_screen_)`

## Line 486

````cpp
// A death in this frame's ticks starts the slow-down for the next frame.
````

Before: `follow_round_end(0, modal);`

## Line 492

````cpp
// The camera render() draws with, so a card rests on what the pointer is over there.
````

Before: `kinetra::Camera2D drawn = camera;`

## Line 514

````cpp
/// The settings panel's DIFFICULTY, which asks for the launcher's page of difficulties,
````

Before: `kinetra::SessionRequest request() const override {`

## Line 515

````cpp
/// and EXIT; the end screen's LAUNCHER, which asks for the launcher's front page (#1056).
````

Before: `kinetra::SessionRequest request() const override {`

## Line 531

````cpp
// namespace
````

Before: `std::vector<std::string> difficulty_names() {`

## Line 539

````cpp
// How the enemies move and fire, per difficulty; the counts come from the presets.
````

Before: `constexpr std::array<std::string_view, dotio::difficulty_presets.size()> manner{`

## Line 560

````cpp
// The difficulty last started, which the next run starts with (settings_file.h): only in a
````

Before: `if (guide && guide->settings)`

## Line 561

````cpp
// run that keeps its settings (GuideMemory::settings), never a test's own memory.
````

Before: `if (guide && guide->settings)`

## Line 566

````cpp
// A person plays: the round waits at the death for the end screen (#476).
````

Before: `session->application().simulation().set_after_death(dotio::AfterDeath::wait);`

## Line 570

````cpp
// namespace dotio
````
