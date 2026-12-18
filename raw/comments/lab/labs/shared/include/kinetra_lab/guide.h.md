# Comments of labs/shared/include/kinetra_lab/guide.h

Raw material, not published: the comments removed from `labs/shared/include/kinetra_lab/guide.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 3

````cpp
// The shared guide of every Lab session (labs/README.md, "Shared Lab code"): the `?` button and
````

Before: `#include "kinetra_lab/input.h"`

## Line 4

````cpp
// explain mode of Kinetra's UI kit, run in the kit's frame order. The kit is Kinetra's; what is
````

Before: `#include "kinetra_lab/input.h"`

## Line 5

````cpp
// Lab's here is where the button sits, which input the world gets under it, and what the
````

Before: `#include "kinetra_lab/input.h"`

## Line 6

````cpp
// launcher remembers across a run's sessions.
````

Before: `#include "kinetra_lab/input.h"`

## Line 36

````cpp
/// What the guide remembers across the sessions of one launcher run, kept by the launcher per
````

Before: `struct GuideMemory {`

## Line 37

````cpp
/// application and handed to each of its sessions: the run's CALM MODE, SOUND and store. A
````

Before: `struct GuideMemory {`

## Line 38

````cpp
/// memory of a run a person started also keeps CALM MODE and SOUND between runs (`settings`,
````

Before: `struct GuideMemory {`

## Line 39

````cpp
/// kinetra_lab/saved_settings.h).
````

Before: `struct GuideMemory {`

## Line 41

````cpp
/// The run's accessibility settings (CALM MODE in every settings panel). The launcher puts
````

Before: `std::shared_ptr<kinetra::Accessibility> accessibility{std::make_shared<kinetra::Accessibility>()};`

## Line 42

````cpp
/// one value in the memory of every lab, so a setting holds in each lab of the run; a
````

Before: `std::shared_ptr<kinetra::Accessibility> accessibility{std::make_shared<kinetra::Accessibility>()};`

## Line 43

````cpp
/// memory made alone has one of its own. Never null.
````

Before: `std::shared_ptr<kinetra::Accessibility> accessibility{std::make_shared<kinetra::Accessibility>()};`

## Line 45

````cpp
/// The run's sound settings (SOUND in every settings panel; labs/README.md, "Sound"), shared
````

Before: `std::shared_ptr<kinetra::SoundSettings> sound{std::make_shared<kinetra::SoundSettings>()};`

## Line 46

````cpp
/// like `accessibility`: the launcher puts one value in the memory of every lab. Never null.
````

Before: `std::shared_ptr<kinetra::SoundSettings> sound{std::make_shared<kinetra::SoundSettings>()};`

## Line 48

````cpp
/// What the run keeps between runs (kinetra_lab/storage.h). A run a person started puts the
````

Before: `std::shared_ptr<Store> store{std::make_shared<MemoryStore>()};`

## Line 49

````cpp
/// one store of its data folder here (run_store); captures, benchmarks and tests keep this
````

Before: `std::shared_ptr<Store> store{std::make_shared<MemoryStore>()};`

## Line 50

````cpp
/// MemoryStore, so a person's saved data never changes them. Never null.
````

Before: `std::shared_ptr<Store> store{std::make_shared<MemoryStore>()};`

## Line 52

````cpp
/// The run's saved settings, which the guide hands this memory to after every frame
````

Before: `std::shared_ptr<RunSettings> settings{};`

## Line 53

````cpp
/// (RunSettings::keep), or null for a memory whose settings last only the run (a test).
````

Before: `std::shared_ptr<RunSettings> settings{};`

## Line 55

````cpp
/// The lab this memory is for, by its name in the settings file (`demo`, `dotio`, `i4sim`,
````

Before: `std::string lab{};`

## Line 56

````cpp
/// `evo`); empty without `settings`.
````

Before: `std::string lab{};`

## Line 58

````cpp
/// Whether the sessions of this memory are silent (SoundCues): a launcher preview's, which
````

Before: `bool silent{};`

## Line 59

````cpp
/// plays in the menu's card overlay and must not sound or change the run's audio.
````

Before: `bool silent{};`

## Line 61

````cpp
/// MY DATA's rows of the settings panel (SMB-M87/Kinetra-Lab#937): EXPORT and IMPORT on the web
````

Before: `std::function<std::vector<kinetra::ActionRow>()> data_rows{};`

## Line 62

````cpp
/// page, DATA FOLDER on the desktop. The launcher fills it for the memory of every lab of a run a
````

Before: `std::function<std::vector<kinetra::ActionRow>()> data_rows{};`

## Line 63

````cpp
/// person started; empty (the default) for a memory of a test, a capture or a preview, whose
````

Before: `std::function<std::vector<kinetra::ActionRow>()> data_rows{};`

## Line 64

````cpp
/// panels have no MY DATA. Called each time a session builds its settings panel.
````

Before: `std::function<std::vector<kinetra::ActionRow>()> data_rows{};`

## Line 68

````cpp
/// The run's saved settings (kinetra_lab/saved_settings.h): CALM MODE and SOUND, one value of
````

Before: `class RunSettings {`

## Line 69

````cpp
/// each that every lab of the run shares. Reads the settings file of the run's store once, at
````

Before: `class RunSettings {`

## Line 70

````cpp
/// construction, and writes it again when one of them changed, which the guide of every lab
````

Before: `class RunSettings {`

## Line 71

````cpp
/// checks after each frame (Guide::frame calls keep()). Two runs over one store (a `kinetra`
````

Before: `class RunSettings {`

## Line 72

````cpp
/// window and a `kinetra_dotio` beside it, two tabs of the web page) each write their own: the
````

Before: `class RunSettings {`

## Line 73

````cpp
/// last writer's CALM MODE and SOUND hold.
````

Before: `class RunSettings {`

## Line 76

````cpp
/// The settings in `which` (saved_settings) of `store`'s settings file, or Kinetra's
````

Before: `explicit RunSettings(std::shared_ptr<Store> store, SavedSet which = saved_settings)`

## Line 77

````cpp
/// defaults (calm mode off, sound on at volume 0.3) where it has none; a MemoryStore of its
````

Before: `explicit RunSettings(std::shared_ptr<Store> store, SavedSet which = saved_settings)`

## Line 78

````cpp
/// own when `store` is null. Only the settings in `which` are read and written.
````

Before: `explicit RunSettings(std::shared_ptr<Store> store, SavedSet which = saved_settings)`

## Line 91

````cpp
/// The run's one accessibility value (CALM MODE).
````

Before: `const std::shared_ptr<kinetra::Accessibility> &accessibility() const { return accessibility_; }`

## Line 93

````cpp
/// The run's one sound value (SOUND).
````

Before: `const std::shared_ptr<kinetra::SoundSettings> &sound() const { return sound_; }`

## Line 95

````cpp
/// The run's store.
````

Before: `const std::shared_ptr<Store> &store() const { return store_; }`

## Line 97

````cpp
/// The settings this run reads and writes.
````

Before: `SavedSet which() const { return which_; }`

## Line 99

````cpp
/// What reading the settings file found.
````

Before: `Document::Read status() const { return status_; }`

## Line 101

````cpp
/// How often keep() wrote the file; a write the store refused does not count. For tests.
````

Before: `int writes() const { return writes_; }`

## Line 104

````cpp
/// Writes the settings file when CALM MODE or SOUND differ from what it holds, counting only
````

Before: `bool keep() {`

## Line 105

````cpp
/// the settings in which(); returns whether it wrote. A file of a newer build, or a store
````

Before: `bool keep() {`

## Line 106

````cpp
/// without room, is left as it is, and the change counts as kept, so a refused write is not
````

Before: `bool keep() {`

## Line 107

````cpp
/// tried again every frame.
````

Before: `bool keep() {`

## Line 133

````cpp
/// A helper memory for `lab` in the run of `settings`: it shares the run's accessibility,
````

Before: `inline std::shared_ptr<GuideMemory> lab_memory(const std::shared_ptr<RunSettings> &settings,`

## Line 134

````cpp
/// sound and store, and writes CALM MODE and SOUND back (GuideMemory::settings). `settings`
````

Before: `inline std::shared_ptr<GuideMemory> lab_memory(const std::shared_ptr<RunSettings> &settings,`

## Line 135

````cpp
/// must not be null.
````

Before: `inline std::shared_ptr<GuideMemory> lab_memory(const std::shared_ptr<RunSettings> &settings,`

## Line 147

````cpp
/// The accessibility settings in `memory`, or a value of its own for a session started
````

Before: `inline std::shared_ptr<kinetra::Accessibility> accessibility_of(const std::shared_ptr<GuideMemory> &memory) {`

## Line 148

````cpp
/// without a memory (a test). A session keeps the pointer: its CALM MODE row borrows the flag.
````

Before: `inline std::shared_ptr<kinetra::Accessibility> accessibility_of(const std::shared_ptr<GuideMemory> &memory) {`

## Line 153

````cpp
/// The sound settings in `memory`, or a default value of its own (sound on, volume 0.3) for a
````

Before: `inline std::shared_ptr<kinetra::SoundSettings> sound_of(const std::shared_ptr<GuideMemory> &memory) {`

## Line 154

````cpp
/// session started without a memory. A session keeps the pointer: its SOUND row borrows the flag.
````

Before: `inline std::shared_ptr<kinetra::SoundSettings> sound_of(const std::shared_ptr<GuideMemory> &memory) {`

## Line 159

````cpp
/// MY DATA's rows of the settings panel in `memory` (GuideMemory::data_rows); none without a
````

Before: `inline std::vector<kinetra::ActionRow> data_rows_of(const std::shared_ptr<GuideMemory> &memory) {`

## Line 160

````cpp
/// memory or without rows. A session passes them to settings_rows() (kinetra_lab/settings.h).
````

Before: `inline std::vector<kinetra::ActionRow> data_rows_of(const std::shared_ptr<GuideMemory> &memory) {`

## Line 165

````cpp
/// Whether `memory` silences its sessions (GuideMemory::silent); false without a memory.
````

Before: `inline bool silent_of(const std::shared_ptr<GuideMemory> &memory) {`

## Line 170

````cpp
/// The memory of a launcher preview (kinetra::ApplicationRegistration::preview) of a lab whose
````

Before: `inline std::shared_ptr<GuideMemory> preview_memory(const std::shared_ptr<GuideMemory> &run) {`

## Line 171

````cpp
/// run memory is `run`: the run's CALM MODE, a copy of its SOUND that the preview cannot change,
````

Before: `inline std::shared_ptr<GuideMemory> preview_memory(const std::shared_ptr<GuideMemory> &run) {`

## Line 172

````cpp
/// a MemoryStore of its own, so the preview reads none of the run's data and writes nothing to
````

Before: `inline std::shared_ptr<GuideMemory> preview_memory(const std::shared_ptr<GuideMemory> &run) {`

## Line 173

````cpp
/// it, no saved settings, so it writes no settings file, and silent. A null `run` reads as a
````

Before: `inline std::shared_ptr<GuideMemory> preview_memory(const std::shared_ptr<GuideMemory> &run) {`

## Line 174

````cpp
/// fresh memory.
````

Before: `inline std::shared_ptr<GuideMemory> preview_memory(const std::shared_ptr<GuideMemory> &run) {`

## Line 185

````cpp
/// The store in `memory`, or a MemoryStore of its own for a session started without a memory
````

Before: `inline std::shared_ptr<Store> store_of(const std::shared_ptr<GuideMemory> &memory) {`

## Line 186

````cpp
/// (a test), which keeps nothing past the session.
````

Before: `inline std::shared_ptr<Store> store_of(const std::shared_ptr<GuideMemory> &memory) {`

## Line 191

````cpp
/// The one memory a lab started alone shares across its starts: lab_memory() for `lab` in
````

Before: `inline std::shared_ptr<GuideMemory> guide_memory(std::shared_ptr<Store> store, std::string lab) {`

## Line 192

````cpp
/// the run's settings read from `store` (a MemoryStore of its own when `store` is null).
````

Before: `inline std::shared_ptr<GuideMemory> guide_memory(std::shared_ptr<Store> store, std::string lab) {`

## Line 197

````cpp
/// `input` without its presses and button holds: for the world under the `?` button, which
````

Before: `inline kinetra::Input without_presses(kinetra::Input input) {`

## Line 198

````cpp
/// takes the press there. The wheel still zooms.
````

Before: `inline kinetra::Input without_presses(kinetra::Input input) {`

## Line 204

````cpp
/// The UI kit's helpers for one Lab session.
````

Before: `class Guide {`

## Line 205

````cpp
///
````

Before: `class Guide {`

## Line 206

````cpp
/// The session keeps one and calls frame() twice per frame: from advance() without a runtime,
````

Before: `class Guide {`

## Line 207

````cpp
/// over the window's input, where the presses act; and from render() with the runtime, over
````

Before: `class Guide {`

## Line 208

````cpp
/// shown_input(), where it draws without acting again. Tests and the capture tool call advance()
````

Before: `class Guide {`

## Line 209

````cpp
/// several times per render(), so a press handled only in render() would be lost or counted
````

Before: `class Guide {`

## Line 210

````cpp
/// twice. Everything the session shows is registered with the frame that frame() hands to its
````

Before: `class Guide {`

## Line 211

````cpp
/// `screen` callback, in drawing order, so explain mode finds the top-most element.
````

Before: `class Guide {`

## Line 214

````cpp
/// The card of a registry's entry, given its index and the entry, with live values, or
````

Before: `using LiveCard = std::function<std::optional<kinetra::ui::ExplainCard>(`

## Line 215

````cpp
/// nothing (frame()).
````

Before: `using LiveCard = std::function<std::optional<kinetra::ui::ExplainCard>(`

## Line 219

````cpp
/// `catalog` holds the application's cards; `help_card` is the card id of the `?` button;
````

Before: `Guide(kinetra::ui::CardCatalog catalog, std::shared_ptr<GuideMemory> memory, std::string help_card)`

## Line 220

````cpp
/// `memory` is the launcher's, or a fresh one when null.
````

Before: `Guide(kinetra::ui::CardCatalog catalog, std::shared_ptr<GuideMemory> memory, std::string help_card)`

## Line 227

````cpp
/// The `?` button: in the toolbar's help cell, right of SETTINGS and left of DEBUG
````

Before: `static constexpr kinetra::ui::Rect help_rect() {`

## Line 228

````cpp
/// (kinetra::SettingsOverlay::help_button_right), in the toolbar's own size.
````

Before: `static constexpr kinetra::ui::Rect help_rect() {`

## Line 236

````cpp
/// `pointer` for everything under the guide. A press on `?` while not `panel` (the open
````

Before: `kinetra::Input world_input(const kinetra::Input &pointer, bool panel = false) const {`

## Line 237

````cpp
/// settings panel hides it, as frame() does) is the guide's: the rest gets the input without
````

Before: `kinetra::Input world_input(const kinetra::Input &pointer, bool panel = false) const {`

## Line 238

````cpp
/// it. A finger that went down on `?` is the guide's too: the rest gets the input without
````

Before: `kinetra::Input world_input(const kinetra::Input &pointer, bool panel = false) const {`

## Line 239

````cpp
/// it, so its tap reaches no Actions::point. The wheel always passes.
````

Before: `kinetra::Input world_input(const kinetra::Input &pointer, bool panel = false) const {`

## Line 249

````cpp
/// One frame of the kit over `input`: lets `screen` register what the session shows, then
````

Before: `void frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 250

````cpp
/// the `?` button (not while `panel`, the settings panel, is open: it hides with the rest of
````

Before: `void frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 251

````cpp
/// the toolbar) and explain mode, in the kit's order. Draws with `runtime`, or nothing
````

Before: `void frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 252

````cpp
/// without one. Last, the memory's run settings keep what changed (RunSettings::keep): a
````

Before: `void frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 253

````cpp
/// toggle of CALM MODE or SOUND.
````

Before: `void frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 254

````cpp
///
````

Before: `void frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 255

````cpp
/// `live`, when given, gives the card of a world object with what it holds now, such as a
````

Before: `void frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 256

````cpp
/// creature's energy: called with the top-most entry under the pointer and its index, while
````

Before: `void frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 257

````cpp
/// explain mode is on, it returns that card or nothing. Its id is a card of the catalog,
````

Before: `void frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 258

````cpp
/// which it replaces for this frame only.
````

Before: `void frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 273

````cpp
// The kit's own point, a finger's where one touches (ui::explain_mode does the same).
````

Before: `const auto pointer = kinetra::ui_actions(input).point.position;`

## Line 290

````cpp
/// Remembers `pointer` without its presses, its buttons still held, for render()'s frame().
````

Before: `void remember_shown(const kinetra::Input &pointer) {`

## Line 298

````cpp
/// What the last frame registered, and the cards it is checked against (ui::unexplained).
````

Before: `const kinetra::ui::ExplainRegistry &explained() const { return explained_; }`

## Line 301

````cpp
/// The card explain mode showed in the last frame, with its live values; nothing when it
````

Before: `const std::optional<kinetra::ui::ExplainCard> &shown() const { return shown_; }`

## Line 302

````cpp
/// showed none.
````

Before: `const std::optional<kinetra::ui::ExplainCard> &shown() const { return shown_; }`

## Line 304

````cpp
/// Whether explain mode is on.
````

Before: `bool explaining() const { return explain_.on; }`

## Line 306

````cpp
/// The device the user acted with last, as of the latest frame(): a key, typed text, a
````

Before: `kinetra::Device device() const { return actions_.device; }`

## Line 307

````cpp
/// click, the wheel or a pointer move (kinetra::Actions::device).
````

Before: `kinetra::Device device() const { return actions_.device; }`

## Line 315

````cpp
// The actions of the latest frame(), kept for the next one so a pointer move counts as an
````

Before: `Actions actions_{};`

## Line 316

````cpp
// event (device()). render()'s frame() over shown_input() sees the same pointer, so it adds
````

Before: `Actions actions_{};`

## Line 317

````cpp
// no move.
````

Before: `Actions actions_{};`

## Line 319

````cpp
// A Frame holds a reference to its theme, so the theme lives here: the runtime's theme
````

Before: `kinetra::ui::Theme theme_{kinetra::ui::default_theme()};`

## Line 320

````cpp
// (Runtime::theme()) as of the last frame with a runtime, so a frame without one lays out
````

Before: `kinetra::ui::Theme theme_{kinetra::ui::default_theme()};`

## Line 321

````cpp
// as the drawn ones did.
````

Before: `kinetra::ui::Theme theme_{kinetra::ui::default_theme()};`

## Line 329

````cpp
// namespace kinetra_lab
````
