# Comments of include/kinetra/runtime/sound.h

Raw material, not published: the comments removed from `include/kinetra/runtime/sound.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Procedural sound effects (SMB-M87/Kinetra#223): a sound is described by a few numbers and
````

Before: `#include <algorithm>`

## Line 3

````cpp
// synthesized while it plays, so no sound files are made, licensed or packaged. This header
````

Before: `#include <algorithm>`

## Line 4

````cpp
// holds the description, Kinetra's palette of effects and the mixer that turns effects into
````

Before: `#include <algorithm>`

## Line 5

````cpp
// samples; it has no SDL in it, so it is tested without a sound device. Runtime::audio()
````

Before: `#include <algorithm>`

## Line 6

````cpp
// (runtime/audio.h) plays the mixer on SDL's audio device. Sound belongs to the presentation:
````

Before: `#include <algorithm>`

## Line 7

````cpp
// the simulation reports events, the application maps them to effects, and nothing waits for
````

Before: `#include <algorithm>`

## Line 8

````cpp
// audio.
````

Before: `#include <algorithm>`

## Line 20

````cpp
/// The shape of one tone's oscillator. `noise` is white noise from a generator seeded per
````

Before: `enum class Waveform : std::uint8_t { sine, square, triangle, saw, noise };`

## Line 21

````cpp
/// played sound, so the same calls give the same samples.
````

Before: `enum class Waveform : std::uint8_t { sine, square, triangle, saw, noise };`

## Line 24

````cpp
/// How a tone fades over its `release`. `linear` falls in a straight line to silence, which
````

Before: `enum class Decay : std::uint8_t { linear, exponential };`

## Line 25

````cpp
/// suits chiptune blips. `exponential` falls like a struck object rings out: fast at first,
````

Before: `enum class Decay : std::uint8_t { linear, exponential };`

## Line 26

````cpp
/// then slower, from the volume to 60 dB below it, offset so it still ends at exact silence.
````

Before: `enum class Decay : std::uint8_t { linear, exponential };`

## Line 27

````cpp
/// Struck sounds such as a tick, a knock or a chime need it (SMB-M87/Kinetra#421).
````

Before: `enum class Decay : std::uint8_t { linear, exponential };`

## Line 30

````cpp
/// A resonant filter on a tone's oscillator: a state-variable filter at `cutoff_hz` with
````

Before: `enum class Filter : std::uint8_t { none, lowpass, bandpass, highpass };`

## Line 31

````cpp
/// quality `resonance`. `bandpass` keeps a band around the cutoff at unit gain, which turns a
````

Before: `enum class Filter : std::uint8_t { none, lowpass, bandpass, highpass };`

## Line 32

````cpp
/// burst of noise into a tick whose pitch is the cutoff; `lowpass` softens a square, saw or
````

Before: `enum class Filter : std::uint8_t { none, lowpass, bandpass, highpass };`

## Line 33

````cpp
/// noise; `highpass` thins one. `none` leaves the oscillator as it is.
````

Before: `enum class Filter : std::uint8_t { none, lowpass, bandpass, highpass };`

## Line 36

````cpp
/// One synthesized tone: an oscillator whose pitch slides exponentially from `start_hz` to
````

Before: `struct Tone {`

## Line 37

````cpp
/// `end_hz` over the tone's length, shaped by an envelope that rises linearly over `attack`,
````

Before: `struct Tone {`

## Line 38

````cpp
/// stays at `volume` for `hold` and falls to silence over `release`, in the shape `decay` names. Times are in
````

Before: `struct Tone {`

## Line 39

````cpp
/// seconds from the start of the effect; the tone sounds from `delay` to `delay + attack + hold + release`.
````

Before: `struct Tone {`

## Line 40

````cpp
/// Negative or NaN times count as zero and each time is capped at max_sound_seconds;
````

Before: `struct Tone {`

## Line 41

````cpp
/// frequencies, the cutoff included, are clamped to the range the mixer's sample rate can
````

Before: `struct Tone {`

## Line 42

````cpp
/// carry. For `noise`, the frequency sets how often a new random value is drawn, so a lower one
````

Before: `struct Tone {`

## Line 43

````cpp
/// sounds darker. `decay` shapes the release and `filter` colours the oscillator; their
````

Before: `struct Tone {`

## Line 44

````cpp
/// defaults leave a tone as it sounded before they existed.
````

Before: `struct Tone {`

## Line 53

````cpp
/// Peak amplitude of this tone, 0 to 1, before the effect's gain and the master volume.
````

Before: `float volume{0.5f};`

## Line 55

````cpp
/// Fraction of a square wave's period that is high, 0.05 to 0.95; ignored by other shapes.
````

Before: `float duty{0.5f};`

## Line 57

````cpp
/// The shape of the release.
````

Before: `Decay decay{Decay::linear};`

## Line 59

````cpp
/// The filter on the oscillator, its cutoff (or centre) in Hz, and its quality: 0.5 is
````

Before: `Filter filter{Filter::none};`

## Line 60

````cpp
/// broad, 0.707 is flat for a lowpass, higher rings at the cutoff (clamped to 0.5 to 40).
````

Before: `Filter filter{Filter::none};`

## Line 66

````cpp
/// The most tones one effect layers.
````

Before: `inline constexpr std::size_t max_tones = 8;`

## Line 68

````cpp
/// The longest each of a tone's times (delay, attack, hold, release) may be, in seconds.
````

Before: `inline constexpr float max_sound_seconds = 10.0f;`

## Line 70

````cpp
/// The lowest frequency a tone plays, in Hz.
````

Before: `inline constexpr float min_tone_hz = 20.0f;`

## Line 73

````cpp
/// A sound effect: the first `count` of `tones` (at most max_tones), mixed together. A plain
````

Before: `struct SoundEffect {`

## Line 74

````cpp
/// value that an application keeps as a constant; Kinetra's own palette is in `sounds`.
````

Before: `struct SoundEffect {`

## Line 80

````cpp
/// The player's sound settings, which an application keeps for the whole run like its
````

Before: `struct SoundSettings {`

## Line 81

````cpp
/// Accessibility, shows with sound_row() and volume_row() (runtime/settings_view.h) and hands to
````

Before: `struct SoundSettings {`

## Line 82

````cpp
/// Audio::apply() (runtime/audio.h). The defaults were chosen by the user on 2026-12-11.
````

Before: `struct SoundSettings {`

## Line 84

````cpp
/// Whether sound plays at all.
````

Before: `bool on{true};`

## Line 86

````cpp
/// Master volume, 0 (silent) to 1 (full scale), of every sound, the UI's included.
````

Before: `float volume{0.3f};`

## Line 88

````cpp
/// Whether the UI kit's own sounds play (sounds::ui): the click, hover and start
````

Before: `bool ui{true};`

## Line 89

````cpp
/// run_launcher() plays for its menu, and any other sound of the UI. On by default since the
````

Before: `bool ui{true};`

## Line 90

````cpp
/// user chose the felt set by ear on 2026-12-18 (SMB-M87/Kinetra-Lab#946; off from
````

Before: `bool ui{true};`

## Line 91

````cpp
/// SMB-M87/Kinetra#416 until then); an application's own cues (sounds::hit() and the like) do
````

Before: `bool ui{true};`

## Line 92

````cpp
/// not look at it. No settings row shows it; an application that wants no UI sounds clears
````

Before: `bool ui{true};`

## Line 93

````cpp
/// it before Audio::apply().
````

Before: `bool ui{true};`

## Line 97

````cpp
/// Kinetra's palette of short effects in a chiptune style, for the moments applications
````

Before: `namespace sounds {`

## Line 98

````cpp
/// share. Which effect an event plays is the application's choice.
````

Before: `namespace sounds {`

## Line 101

````cpp
/// A short, quiet blip for a pressed button or a toggled row.
````

Before: `constexpr SoundEffect click() {`

## Line 114

````cpp
/// A thud with a burst of noise, for a collision or a blow.
````

Before: `constexpr SoundEffect hit() {`

## Line 133

````cpp
/// A rising arpeggio of three notes, for something gained, such as a gift picked up.
````

Before: `constexpr SoundEffect pickup() {`

## Line 148

````cpp
/// A long falling slide over a rumble of noise, for a death or a game over.
````

Before: `constexpr SoundEffect death() {`

## Line 175

````cpp
/// Two short beeps, for a danger that comes near, such as a hunter.
````

Before: `constexpr SoundEffect warning() {`

## Line 190

````cpp
/// The UI kit's sounds (SMB-M87/Kinetra-Lab#946): `click` for a pressed button or a toggled
````

Before: `namespace ui {`

## Line 191

````cpp
/// row, `hover` for the pointer or the focus reaching a control (quieter and shorter than the
````

Before: `namespace ui {`

## Line 192

````cpp
/// click), `start` for a session that begins, and `error` for an action that is refused. They
````

Before: `namespace ui {`

## Line 193

````cpp
/// play while SoundSettings::ui is on: run_launcher() plays click, hover and start for its menu.
````

Before: `namespace ui {`

## Line 194

````cpp
/// Every effect is under half a second and peaks at no more than 0.5 at full volume.
````

Before: `namespace ui {`

## Line 195

````cpp
///
````

Before: `namespace ui {`

## Line 196

````cpp
/// The felt set, chosen by ear by the user on 2026-12-18 from three candidates (wood, glass
````

Before: `namespace ui {`

## Line 197

````cpp
/// and felt, SMB-M87/Kinetra#421 and #450): soft and low, the muted tap of a modern touch
````

Before: `namespace ui {`

## Line 198

````cpp
/// interface. A low sine whose pitch drops quickly (a thump) under a little lowpassed noise,
````

Before: `namespace ui {`

## Line 199

````cpp
/// with no ring; it sits under the program's other sounds rather than over them.
````

Before: `namespace ui {`

## Line 202

````cpp
/// A thump: a sine that falls from `from` to `to` Hz while it dies away over `ring` seconds.
````

Before: `constexpr Tone thump(float from, float to, float volume, float ring, float delay = 0.0f) {`

## Line 232

````cpp
// A rising pop, like a drop of water, that settles on a soft tone a fifth above.
````

Before: `return {{Tone{.wave = Waveform::sine,`

## Line 249

````cpp
// namespace ui
````

Before: `class SoundMixer {`

## Line 251

````cpp
// namespace sounds
````

Before: `class SoundMixer {`

## Line 253

````cpp
/// Mixes the effects that play into one mono stream of float samples, synthesizing each
````

Before: `class SoundMixer {`

## Line 254

````cpp
/// tone as it goes. Its output depends only on the calls made to it: the same play() and
````

Before: `class SoundMixer {`

## Line 255

````cpp
/// mix() calls give the same samples, and a mix() of a buffer in pieces gives the same samples
````

Before: `class SoundMixer {`

## Line 256

````cpp
/// as one mix() of the whole. mix() allocates nothing and does bounded work per sample (at
````

Before: `class SoundMixer {`

## Line 257

````cpp
/// most max_voices × max_tones tones), so it may run in an audio callback. Not thread-safe:
````

Before: `class SoundMixer {`

## Line 258

````cpp
/// the caller serializes play() and the setters with mix(), as Audio does with SDL's lock.
````

Before: `class SoundMixer {`

## Line 261

````cpp
/// The most effects that sound at once; play() on a full mixer replaces the oldest.
````

Before: `static constexpr std::size_t max_voices = 16;`

## Line 264

````cpp
/// A mixer for `sample_rate` samples per second (clamped to 8000 to 192000), silent, at
````

Before: `explicit SoundMixer(int sample_rate = 48000) : rate_(std::clamp(sample_rate, 8000, 192000)) {}`

## Line 265

````cpp
/// the volume and on/off state of a default SoundSettings.
````

Before: `explicit SoundMixer(int sample_rate = 48000) : rate_(std::clamp(sample_rate, 8000, 192000)) {}`

## Line 270

````cpp
/// Starts `effect` with the next sample that mix() writes, scaled by `gain` (0 to 1; NaN
````

Before: `void play(const SoundEffect &effect, float gain = 1.0f) {`

## Line 271

````cpp
/// counts as 0). An effect without tones, or with only silent ones, still takes a voice
````

Before: `void play(const SoundEffect &effect, float gain = 1.0f) {`

## Line 272

````cpp
/// until its tones would have ended.
````

Before: `void play(const SoundEffect &effect, float gain = 1.0f) {`

## Line 288

````cpp
// xorshift32 needs a non-zero state; the golden-ratio multiplier spreads serials apart.
````

Before: `voice.noise_state = std::uint32_t(voice.serial * 0x9E3779B9u) | 1u;`

## Line 304

````cpp
// The topology-preserving state-variable filter (Zavalishin, "The Art of VA
````

Before: `const double q =`

## Line 305

````cpp
// Filter Design"): stable at any cutoff below Nyquist, coefficients fixed here.
````

Before: `const double q =`

## Line 318

````cpp
// The exponential slide as one factor per sample: no pow() in the sample loop.
````

Before: `state.ratio = length > 0 ? std::pow(to / from, 1.0 / double(length)) : 1.0;`

## Line 320

````cpp
// The exponential release as one factor per sample, down to -60 dB at its end.
````

Before: `state.fall = state.release > 0 ? std::pow(fall_floor, 1.0 / double(state.release)) : 1.0;`

## Line 328

````cpp
/// Overwrites `out` with the next `out.size()` samples, each in [-1, 1]. Voices advance
````

Before: `void mix(std::span<float> out) {`

## Line 329

````cpp
/// while muted, so an effect that started before a mute does not resume after it.
````

Before: `void mix(std::span<float> out) {`

## Line 341

````cpp
/// Sets the master volume, clamped to 0 to 1 (NaN counts as 0).
````

Before: `void set_volume(float volume) { volume_ = unit(volume); }`

## Line 344

````cpp
/// Switches all sound on or off; off keeps the voices running silently.
````

Before: `void set_on(bool on) { on_ = on; }`

## Line 347

````cpp
/// Applies an application's sound settings: set_on() and set_volume().
````

Before: `void apply(const SoundSettings &settings) {`

## Line 352

````cpp
/// How many effects still sound.
````

Before: `std::size_t playing() const {`

## Line 357

````cpp
/// Silences every effect at once.
````

Before: `void stop() {`

## Line 366

````cpp
/// Sample of the voice at which the tone starts, and its envelope's parts in samples.
````

Before: `std::int64_t start{}, attack{}, hold{}, release{};`

## Line 371

````cpp
/// The exponential release's factor per sample and its current level, from 1 down to
````

Before: `double fall{1.0}, level{1.0};`

## Line 372

````cpp
/// fall_floor.
````

Before: `double fall{1.0}, level{1.0};`

## Line 374

````cpp
/// The filter's coefficients and its two integrator states.
````

Before: `double k{}, a1{}, a2{}, a3{}, ic1{}, ic2{};`

## Line 376

````cpp
/// The oscillator's phase in periods, its advance per sample, and that advance's
````

Before: `double phase{}, step{}, ratio{1.0};`

## Line 377

````cpp
/// factor per sample for the slide.
````

Before: `double phase{}, step{}, ratio{1.0};`

## Line 379

````cpp
/// The value noise holds until its phase wraps.
````

Before: `float noise{};`

## Line 386

````cpp
/// Samples played so far, and the sample after the last tone ends.
````

Before: `std::int64_t at{}, end{};`

## Line 389

````cpp
/// Order of play(): the smallest active serial is the oldest voice.
````

Before: `std::uint64_t serial{};`

## Line 394

````cpp
/// The exponential release's level at its end: -60 dB.
````

Before: `static constexpr double fall_floor = 0.001;`

## Line 404

````cpp
/// A frequency the sample rate carries: below Nyquist with a margin, so a square still
````

Before: `double hz(float value) const {`

## Line 405

````cpp
/// alternates.
````

Before: `double hz(float value) const {`

## Line 491

````cpp
// namespace kinetra
````
