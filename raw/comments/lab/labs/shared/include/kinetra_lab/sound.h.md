# Comments of labs/shared/include/kinetra_lab/sound.h

Raw material, not published: the comments removed from `labs/shared/include/kinetra_lab/sound.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 3

````cpp
// The sound cues of one Lab session (labs/README.md, "Sound"; SMB-M87/Kinetra-Lab#828). A session
````

Before: `#include <kinetra/runtime/audio.h>`

## Line 4

````cpp
// queues an effect from advance(), where it sees its moments but has no Runtime, and hands the
````

Before: `#include <kinetra/runtime/audio.h>`

## Line 5

````cpp
// queue to Runtime::audio() from render(). Presentation code only: nothing here reads or writes
````

Before: `#include <kinetra/runtime/audio.h>`

## Line 6

````cpp
// a simulation, so a run with sound reaches the same state as one without.
````

Before: `#include <kinetra/runtime/audio.h>`

## Line 22

````cpp
/// Whether `input` starts a press of the pointer as the UI kit's widgets read it: a click or a
````

Before: `inline bool pointer_pressed(const kinetra::Input &input) {`

## Line 23

````cpp
/// touch tap (kinetra::ui_actions(), Actions::point). Kinetra turns no tap into a click, so a
````

Before: `inline bool pointer_pressed(const kinetra::Input &input) {`

## Line 24

````cpp
/// session asks this, not Input::clicked, whether the interface may have taken a press.
````

Before: `inline bool pointer_pressed(const kinetra::Input &input) {`

## Line 29

````cpp
/// The effects a session queued since its last render(), and the run's sound settings that
````

Before: `class SoundCues {`

## Line 30

````cpp
/// render() applies. Keeps the run's settings by pointer (GuideMemory::sound in
````

Before: `class SoundCues {`

## Line 31

````cpp
/// kinetra_lab/guide.h), so the SOUND row of any lab switches every lab.
````

Before: `class SoundCues {`

## Line 34

````cpp
/// The most cues one frame keeps, as many as Kinetra's mixer sounds at once; a further one
````

Before: `static constexpr std::size_t capacity = kinetra::SoundMixer::max_voices;`

## Line 35

````cpp
/// drops the oldest.
````

Before: `static constexpr std::size_t capacity = kinetra::SoundMixer::max_voices;`

## Line 38

````cpp
/// One queued effect and its gain (0 to 1), on top of the effect's own volume and the
````

Before: `struct Cue {`

## Line 39

````cpp
/// master volume of the settings.
````

Before: `struct Cue {`

## Line 45

````cpp
/// `settings` must not be null; the session shares it with its SOUND row. A `silent` queue
````

Before: `explicit SoundCues(std::shared_ptr<kinetra::SoundSettings> settings, bool silent = false)`

## Line 46

````cpp
/// (a launcher preview's, GuideMemory::silent) still queues, for tests, but flush() plays
````

Before: `explicit SoundCues(std::shared_ptr<kinetra::SoundSettings> settings, bool silent = false)`

## Line 47

````cpp
/// nothing and leaves the runtime's audio as it is.
````

Before: `explicit SoundCues(std::shared_ptr<kinetra::SoundSettings> settings, bool silent = false)`

## Line 51

````cpp
/// The run's sound settings, which the SOUND row borrows.
````

Before: `kinetra::SoundSettings &settings() { return *settings_; }`

## Line 54

````cpp
/// Queues `effect` at `gain` for the next flush().
````

Before: `void play(const kinetra::SoundEffect &effect, float gain = 1.0f) {`

## Line 64

````cpp
/// Queues kinetra::sounds::ui::click(), the UI kit's felt click, when `taken`: for a frame
````

Before: `void click_if(bool taken) {`

## Line 65

````cpp
/// where the pointer pressed (pointer_pressed()) and the lab's interface took the press (the
````

Before: `void click_if(bool taken) {`

## Line 66

````cpp
/// guide, the settings toolbar or panel, the debug menu), never for a press on the world. A UI
````

Before: `void click_if(bool taken) {`

## Line 67

````cpp
/// cue: it queues nothing while the settings' `ui` is off (on by default since
````

Before: `void click_if(bool taken) {`

## Line 68

````cpp
/// SMB-M87/Kinetra-Lab#946).
````

Before: `void click_if(bool taken) {`

## Line 74

````cpp
/// The cues queued since the last flush(), oldest first; for tests.
````

Before: `std::span<const Cue> pending() const { return {cues_.data(), count_}; }`

## Line 77

````cpp
/// Applies the settings to `runtime`'s audio when they changed since the last call (the
````

Before: `void flush(kinetra::Runtime &runtime) {`

## Line 78

````cpp
/// SOUND row toggles `on` and `volume`; `ui` has no row), then plays every queued cue and
````

Before: `void flush(kinetra::Runtime &runtime) {`

## Line 79

````cpp
/// empties the queue. Call once per render(), before anything that can throw is drawn. A
````

Before: `void flush(kinetra::Runtime &runtime) {`

## Line 80

````cpp
/// silent queue only empties.
````

Before: `void flush(kinetra::Runtime &runtime) {`

## Line 102

````cpp
// namespace kinetra_lab
````
