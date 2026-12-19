# Comments of tools/capture/src/scenes/style.cpp

Raw material, not published: the comments removed from `tools/capture/src/scenes/style.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 34

````cpp
/// Screen pixels per panel pixel in the mockup: the kit at a 1080p window.
````

Before: `constexpr float style_scale = 3;`

## Line 36

````cpp
/// The world behind the panels.
````

Before: `constexpr Color style_world{0.035f, 0.045f, 0.07f, 1};`

## Line 39

````cpp
/// A few agents of Demo's Doorway, drawn in the world behind the panels, with the theme's
````

Before: `struct Agent {`

## Line 40

````cpp
/// legend colors so the legend explains them.
````

Before: `struct Agent {`

## Line 52

````cpp
/// Draws the mockup screen of `theme`: the world, Learn/Play/Build, a lab's panel with a list,
````

Before: `void draw_mockup(Stage &stage, const Theme &theme) {`

## Line 53

````cpp
/// sliders, a text field and a button, an explain card, a legend, two named bars and tags.
````

Before: `void draw_mockup(Stage &stage, const Theme &theme) {`

## Line 70

````cpp
// The pointer rests on LEARN: its lit look.
````

Before: `const auto input = device.next_frame();`

## Line 75

````cpp
// The world: a wall with a doorway, and the agents passing it.
````

Before: `auto &renderer = runtime.renderer();`

## Line 88

````cpp
// The lab's panel.
````

Before: `ui::FrameState probe_state;`

## Line 89

````cpp
// Its height fits what it holds: the list's six rows, six rows of controls, the button's
````

Before: `ui::FrameState probe_state;`

## Line 90

````cpp
// extra gap and the gaps between them, plus the panel's own title and padding, which a
````

Before: `ui::FrameState probe_state;`

## Line 91

````cpp
// panel drawn nowhere measures.
````

Before: `ui::FrameState probe_state;`

## Line 117

````cpp
// The explain card and the legend.
````

Before: `const float card_width = 560;`

## Line 150

````cpp
/// The mockup of the second cue for Dotio's enemy states (SMB-M87/Kinetra-Lab#501, decision
````

Before: `namespace enemy_cues {`

## Line 151

````cpp
/// D2): three rows of the five states in their palette, on Dotio's black floor between its
````

Before: `namespace enemy_cues {`

## Line 152

````cpp
/// walls: (a) the palette alone, (b) with a glyph inside, (c) with an outline pattern around.
````

Before: `namespace enemy_cues {`

## Line 154

````cpp
/// Screen pixels per world unit: Dotio's closest zoom.
````

Before: `constexpr float zoom = 50;`

## Line 156

````cpp
/// An enemy's radius in world units: Dotio's 20 legacy pixels.
````

Before: `constexpr float radius = 0.8f;`

## Line 158

````cpp
/// The glyphs' ink: the floor's black, so a glyph reads as a hole in the body.
````

Before: `constexpr Color ink{0, 0, 0, 1};`

## Line 160

````cpp
/// The outlines' color: the theme's text, light on the black floor.
````

Before: `const Color outline = kinetra::ui::default_theme().colors.text;`

## Line 162

````cpp
/// A wall tile of Dotio's gradient.
````

Before: `constexpr Color wall{0.36f, 0.42f, 0.50f};`

## Line 167

````cpp
/// A line `width` screen pixels wide.
````

Before: `void stroke(kinetra::Runtime &runtime, Vec2 from, Vec2 to, float pixels, Color color) {`

## Line 172

````cpp
/// State `state`'s glyph inside an enemy at `center`: a wave (wander), a chevron (pursue), a
````

Before: `void glyph(kinetra::Runtime &runtime, std::size_t state, Vec2 center) {`

## Line 173

````cpp
/// cross (attack), a plus (recover), an exclamation mark (kamikaze).
````

Before: `void glyph(kinetra::Runtime &runtime, std::size_t state, Vec2 center) {`

## Line 203

````cpp
/// A ring around `center` of `pieces` arcs that cover `share` of it; one piece and share 1
````

Before: `void ring(kinetra::Runtime &runtime, Vec2 center, float at, int pieces, float share) {`

## Line 204

````cpp
/// is a solid ring.
````

Before: `void ring(kinetra::Runtime &runtime, Vec2 center, float at, int pieces, float share) {`

## Line 219

````cpp
/// State `state`'s outline around an enemy at `center`: none (wander), dashed (pursue),
````

Before: `void outline_of(kinetra::Runtime &runtime, std::size_t state, Vec2 center) {`

## Line 220

````cpp
/// solid (attack), dotted (recover), double (kamikaze).
````

Before: `void outline_of(kinetra::Runtime &runtime, std::size_t state, Vec2 center) {`

## Line 241

````cpp
// namespace enemy_cues
````

Before: `void dotio_enemy_states(Stage &stage) {`

## Line 251

````cpp
// Walls above, between and below the rows, as in a Dotio corridor.
````

Before: `const float half_width = view.x / cues::zoom / 2, row_height = 6;`

## Line 277

````cpp
// namespace
````

Before: `Theme calm_theme() {`

## Line 283

````cpp
/// Clip frames the pointer rests on each thing explain mode shows in demo_explain: two seconds,
````

Before: `constexpr int explain_rest_frames = 30;`

## Line 284

````cpp
/// time for the card to come up after explain_delay and to be read.
````

Before: `constexpr int explain_rest_frames = 30;`

## Line 287

````cpp
/// Explain mode in Doorway, for the release video: `?` turns it on, and the kit marks it with a
````

Before: `void demo_explain(Stage &stage) {`

## Line 288

````cpp
/// border around the window and a `?` beside the pointer; then the pointer rests on an agent, on
````

Before: `void demo_explain(Stage &stage) {`

## Line 289

````cpp
/// the SETTINGS button, on the statistics line and on `?` itself, and each shows its card.
````

Before: `void demo_explain(Stage &stage) {`

## Line 294

````cpp
// The `?` button of Demo's session, in the toolbar's help cell right of SETTINGS.
````

Before: `const kinetra::Vec2 help{kinetra::SettingsOverlay::settings_button_right + 12, 12};`

## Line 325

````cpp
/// Where the session's last frame showed an element or body whose card starts with `card`: the
````

Before: `kinetra::Vec2 explained_at(Stage &stage, std::string_view card) {`

## Line 326

````cpp
/// first one no panel or card covers, on screen. Throws std::runtime_error when it showed none.
````

Before: `kinetra::Vec2 explained_at(Stage &stage, std::string_view card) {`

## Line 354

````cpp
/// Explain mode on i4sim's 3840x2400 floor, for the release video: the floor runs, `?` turns
````

Before: `void i4sim_explain(Stage &stage) {`

## Line 355

````cpp
/// explain mode on, with the kit's border around the window and `?` beside the pointer; then
````

Before: `void i4sim_explain(Stage &stage) {`

## Line 356

````cpp
/// the pointer rests on a mover, on a producer and on `?` itself, and each shows its card.
````

Before: `void i4sim_explain(Stage &stage) {`

## Line 377

````cpp
/// Explain mode in a Dotio game, for the release video: enemies close in, the debug shortcut
````

Before: `void dotio_explain(Stage &stage) {`

## Line 378

````cpp
/// switches Debug Mode on, and `?` turns explain mode on, with the kit's border around the
````

Before: `void dotio_explain(Stage &stage) {`

## Line 379

````cpp
/// window and `?` beside the pointer, and Space pauses the game; then the pointer rests on an
````

Before: `void dotio_explain(Stage &stage) {`

## Line 380

````cpp
/// enemy, on the HEALTH bar and on `?` itself, and each shows its card.
````

Before: `void dotio_explain(Stage &stage) {`

## Line 383

````cpp
// The camera finds the player first; then until an enemy has come into view right of the
````

Before: `stage.wait(2.0);`

## Line 384

````cpp
// debug menu: spawns stay out of view, then wander in.
````

Before: `stage.wait(2.0);`

## Line 403

````cpp
// Space pauses the game, as the tour did before #938, so the enemy stays where the pointer
````

Before: `stage.press(kinetra::Key::space);`

## Line 404

````cpp
// rests; a frame in explain mode, so what it registers is current.
````

Before: `stage.press(kinetra::Key::space);`

## Line 423

````cpp
/// Explain mode on Evo's brain panel (#643): `?` turns explain mode on; a click follows a
````

Before: `void evo_explain_brain(Stage &stage) {`

## Line 424

````cpp
/// grazer, and the pointer rests on the panel's NB rows, whose card shows beside it.
````

Before: `void evo_explain_brain(Stage &stage) {`

## Line 433

````cpp
// The panel lies under its rows, so explained_at() would call the rows covered.
````

Before: `std::optional<kinetra::Vec2> rows;`

## Line 445

````cpp
/// Explain mode on a camp of Evo's open world (#643): `?` turns explain mode on, the camera
````

Before: `void evo_explain_camp(Stage &stage) {`

## Line 446

````cpp
/// centers on the oldest camp and zooms in, and the pointer rests on the camp's ground, whose
````

Before: `void evo_explain_camp(Stage &stage) {`

## Line 447

````cpp
/// card shows.
````

Before: `void evo_explain_camp(Stage &stage) {`

## Line 463

````cpp
// Paused, so no creature walks under the pointer while the card waits to show. Through the
````

Before: `stage.evo().time().set_paused(true);`

## Line 464

````cpp
// run's time, as Space acts in Debug Mode only (#939) and Evo starts without it.
````

Before: `stage.evo().time().set_paused(true);`

## Line 466

````cpp
// The camp nearest the middle of the window: the oldest, brought into view above.
````

Before: `const auto middle = stage.viewport() * 0.5f;`

## Line 482

````cpp
/// The mockups of a look per lab (SMB-M87/Kinetra-Lab#482): Calm with each lab's accent. Three
````

Before: `namespace {`

## Line 483

````cpp
/// accent sets, each on one screen with the launcher's tiles and the four labs' panels, and one
````

Before: `namespace {`

## Line 484

````cpp
/// screen of the extras a lab could take beyond its accent.
````

Before: `namespace {`

## Line 487

````cpp
/// The labs in the launcher's order.
````

Before: `constexpr std::array<std::string_view, 4> labs{"DEMO", "DOTIO", "I4SIM", "EVO"};`

## Line 489

````cpp
/// A candidate accent per lab, in the order of `labs`.
````

Before: `struct AccentSet {`

## Line 503

````cpp
/// `from` moved `share` of the way to `to`, alpha kept: a mockup's tint, not a lab's code.
````

Before: `Color tint(Color from, Color to, float share) {`

## Line 509

````cpp
/// Calm with `accent`: the accent on lit controls, and the band under the pointer tinted toward
````

Before: `Theme with_accent(Color accent) {`

## Line 510

````cpp
/// it so a lit row is the lab's color instead of Calm's blue.
````

Before: `Theme with_accent(Color accent) {`

## Line 519

````cpp
/// i4sim's tight extra: square corners, no shadow, shorter rows and less padding.
````

Before: `Theme tight(Theme theme) {`

## Line 529

````cpp
/// Dotio's playful extra: the 5x7 pixel font for all its text.
````

Before: `Theme pixel(Theme theme) {`

## Line 537

````cpp
/// One lab's panel in `theme` at `corner`: a list with its third row chosen, a slider, a lit
````

Before: `void lab_panel(kinetra::Runtime &runtime, const Theme &theme, std::string_view name, Vec2 corner,`

## Line 538

````cpp
/// RUN button under the pointer and a named bar. Its own frame, so each panel has its pointer.
````

Before: `void lab_panel(kinetra::Runtime &runtime, const Theme &theme, std::string_view name, Vec2 corner,`

## Line 551

````cpp
// The pointer rests on RUN, the fourth control: its lit look in the lab's accent.
````

Before: `const float run_y = panel.top() + (chrome - theme.metrics.padding * scale) + (5 * row) + (2 * gap);`

## Line 575

````cpp
/// The launcher's main list as tiles, each in Calm with its lab's accent: a stripe and the name
````

Before: `void launcher_tiles(kinetra::Runtime &runtime, const std::array<Theme, 4> &themes, Vec2 corner, float width) {`

## Line 576

````cpp
/// in the accent; the highlighted tile (DOTIO) also lit as the launcher's band.
````

Before: `void launcher_tiles(kinetra::Runtime &runtime, const std::array<Theme, 4> &themes, Vec2 corner, float width) {`

## Line 595

````cpp
/// The title line of a mockup, in Calm's title style, and a note under it.
````

Before: `void heading(kinetra::Runtime &runtime, std::string_view title, std::string_view note) {`

## Line 636

````cpp
/// The extras beyond the accent, each beside its lab in Calm: Dotio in the pixel font, i4sim
````

Before: `void extras(Stage &stage) {`

## Line 637

````cpp
/// with square corners and tight rows. Accents from set A.
````

Before: `void extras(Stage &stage) {`

## Line 653

````cpp
// namespace lab_looks
````

Before: `}`

## Line 654

````cpp
// namespace
````

Before: `std::vector<Scene> style_scenes() {`

## Line 669

````cpp
// namespace capture
````
