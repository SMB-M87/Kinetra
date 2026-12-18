# Comments of tests/sound_tests.cpp

Raw material, not published: the comments removed from `tests/sound_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for kinetra::SoundMixer and the palette (include/kinetra/runtime/sound.h):
````

Before: `#include <kinetra/runtime/sound.h>`

## Line 2

````cpp
// timing, envelope, pitch, volume, voices, determinism and invalid input, with no device.
````

Before: `#include <kinetra/runtime/sound.h>`

## Line 29

````cpp
/// `seconds` of the mixer's output at full volume, unless the test set another.
````

Before: `std::vector<float> render(SoundMixer &mixer, double seconds) {`

## Line 46

````cpp
/// Index of the first and one past the last non-zero sample; {0, 0} for silence.
````

Before: `std::pair<std::size_t, std::size_t> sounding(const std::vector<float> &samples) {`

## Line 57

````cpp
/// Sign changes of a sine in samples [from, to).
````

Before: `int zero_crossings(const std::vector<float> &samples, std::size_t from, std::size_t to) {`

## Line 66

````cpp
// namespace
````

Before: `TEST_CASE("a tone sounds from its delay to the end of its release and is silent around it") {`

## Line 80

````cpp
// The attack starts from zero, so the first sound is one sample after the delay.
````

Before: `CHECK(first == std::size_t(0.1 * rate) + 1);`

## Line 88

````cpp
// A square at full duty-cycle amplitude: |sample| is the envelope times the volume.
````

Before: `mixer.play(one(Tone{.wave = Waveform::square,`

## Line 107

````cpp
// A square at 100 Hz: |sample| is the envelope times the volume.
````

Before: `mixer.play(one(Tone{.wave = Waveform::square,`

## Line 117

````cpp
// -60 dB over 0.3 s: -20 dB after 0.1 s and -40 dB after 0.2 s, less the small offset that
````

Before: `const double start = 0.001;`

## Line 118

````cpp
// lands the end on zero.
````

Before: `const double start = 0.001;`

## Line 122

````cpp
// A linear release would still be at two thirds of the volume after a third of it.
````

Before: `CHECK(at(start + 0.1) < 0.8 / 3.0);`

## Line 132

````cpp
/// Root mean square of a held sine at `hz` through `filter`, after the filter settles.
````

Before: `double filtered_rms(kinetra::Filter filter, float hz, float cutoff) {`

## Line 153

````cpp
// namespace
````

Before: `TEST_CASE("a filter passes what its kind keeps and cuts the rest") {`

## Line 157

````cpp
// the RMS of an unfiltered sine at volume 0.5
````

Before: `CHECK(filtered_rms(Filter::none, 2000.0f, 200.0f) == doctest::Approx(open).epsilon(0.01));`

## Line 159

````cpp
// A bandpass keeps its centre at unit gain and cuts a decade away by about 20 dB or more.
````

Before: `CHECK(filtered_rms(Filter::bandpass, 1000.0f, 1000.0f) == doctest::Approx(open).epsilon(0.02));`

## Line 163

````cpp
// A lowpass keeps what is far below its cutoff and cuts what is far above it (12 dB an octave).
````

Before: `CHECK(filtered_rms(Filter::lowpass, 100.0f, 2000.0f) == doctest::Approx(open).epsilon(0.02));`

## Line 166

````cpp
// A highpass the other way round.
````

Before: `CHECK(filtered_rms(Filter::highpass, 8000.0f, 500.0f) == doctest::Approx(open).epsilon(0.02));`

## Line 225

````cpp
// In the first and last tenth of a second the pitch is near its start and end value.
````

Before: `const double start_hz = zero_crossings(sweep, 0, rate / 10) * 10.0 / 2.0;`

## Line 327

````cpp
// Only the infinite hold still sounds: it is capped at max_sound_seconds, so it ends too.
````

Before: `CHECK(mixer.playing() == 1);`

## Line 356

````cpp
/// The UI kit's sounds, the felt set the user chose by ear (SMB-M87/Kinetra-Lab#946).
````

Before: `std::vector<NamedEffect> ui_effects() {`

## Line 364

````cpp
/// Every sample of `effect` at full volume on a fresh mixer, until its last tone ends.
````

Before: `std::vector<float> render_effect(const SoundEffect &effect) {`

## Line 382

````cpp
/// A mono 16-bit PCM WAV file of `samples` (each in [-1, 1]) at `sample_rate`.
````

Before: `std::vector<std::uint8_t> wav_bytes(const std::vector<float> &samples, int sample_rate) {`

## Line 392

````cpp
// PCM
````

Before: `put_le(bytes, std::uint32_t(sample_rate), 4);`

## Line 393

````cpp
// mono
````

Before: `put_le(bytes, std::uint32_t(sample_rate), 4);`

## Line 414

````cpp
// namespace
````

Before: `TEST_CASE("each UI sound stays within the tone limits and is not the palette's click") {`

## Line 481

````cpp
/// Writes every UI sound and the palette's click as WAV files into the directory named by
````

Before: `TEST_CASE("the UI sounds are written as WAV files when KINETRA_SOUND_WAV_DIR is set") {`

## Line 482

````cpp
/// KINETRA_SOUND_WAV_DIR, for a listening page such as SMB-M87/Kinetra#421's; does nothing
````

Before: `TEST_CASE("the UI sounds are written as WAV files when KINETRA_SOUND_WAV_DIR is set") {`

## Line 483

````cpp
/// without it. Run: `KINETRA_SOUND_WAV_DIR=<dir> ./kinetra_sound_tests -tc='*WAV files*'`.
````

Before: `TEST_CASE("the UI sounds are written as WAV files when KINETRA_SOUND_WAV_DIR is set") {`

## Line 500

````cpp
/// Little-endian unsigned integer of `size` bytes at `at` in `bytes`.
````

Before: `std::uint32_t read_le(const std::vector<std::uint8_t> &bytes, std::size_t at, int size) {`

## Line 508

````cpp
// namespace
````

Before: `TEST_CASE("every UI sound is heard within 5 ms of play(), as feedback to an action") {`

## Line 535

````cpp
// RIFF chunk: the file minus 8 bytes
````

Before: `for (std::size_t i = 0; i < samples.size(); ++i) {`

## Line 536

````cpp
// fmt chunk size
````

Before: `for (std::size_t i = 0; i < samples.size(); ++i) {`

## Line 537

````cpp
// PCM
````

Before: `for (std::size_t i = 0; i < samples.size(); ++i) {`

## Line 538

````cpp
// mono
````

Before: `for (std::size_t i = 0; i < samples.size(); ++i) {`

## Line 539

````cpp
// sample rate
````

Before: `for (std::size_t i = 0; i < samples.size(); ++i) {`

## Line 540

````cpp
// bytes per second
````

Before: `for (std::size_t i = 0; i < samples.size(); ++i) {`

## Line 541

````cpp
// block align
````

Before: `for (std::size_t i = 0; i < samples.size(); ++i) {`

## Line 542

````cpp
// bits per sample
````

Before: `for (std::size_t i = 0; i < samples.size(); ++i) {`

## Line 543

````cpp
// data chunk
````

Before: `for (std::size_t i = 0; i < samples.size(); ++i) {`

## Line 556

````cpp
// Tester cases for the exponential release and the filters (SMB-M87/Kinetra#450).
````

Before: `namespace {`

## Line 560

````cpp
/// `seconds` of one tone at full mixer volume and `sample_rate`.
````

Before: `std::vector<float> render_tone(const Tone &tone, double seconds, int sample_rate = rate) {`

## Line 570

````cpp
/// A held sine at `hz` through `filter` with `cutoff` and `resonance`.
````

Before: `Tone held_sine(float hz, kinetra::Filter filter, float cutoff, float resonance, float volume = 0.1f) {`

## Line 584

````cpp
/// Root mean square of samples [0.25 s, 0.45 s), after a filter has settled.
````

Before: `double settled_rms(const std::vector<float> &samples, int sample_rate = rate) {`

## Line 593

````cpp
// namespace
````

Before: `TEST_CASE("an exponential release starts at the held volume, never rises, and ends with a linear one") {`

## Line 606

````cpp
// No jump where the hold ends: the release's first sample is still the full volume.
````

Before: `CHECK(std::abs(samples[release_start - 1]) == doctest::Approx(0.6).epsilon(1e-6));`

## Line 628

````cpp
// At Q 20 the band is 50 Hz wide: half an octave away is cut by more than 20 dB.
````

Before: `CHECK(previous_off_centre < open * 0.1);`

## Line 708

````cpp
// The second play takes the freed voice: nothing of the first tone's filter carries over.
````

Before: `mixer.play(one(tone));`
