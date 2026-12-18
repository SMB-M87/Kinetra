#pragma once
// Procedural sound effects (SMB-M87/Kinetra#223): a sound is described by a few numbers and
// synthesized while it plays, so no sound files are made, licensed or packaged. This header
// holds the description, Kinetra's palette of effects and the mixer that turns effects into
// samples; it has no SDL in it, so it is tested without a sound device. Runtime::audio()
// (runtime/audio.h) plays the mixer on SDL's audio device. Sound belongs to the presentation:
// the simulation reports events, the application maps them to effects, and nothing waits for
// audio.

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numbers>
#include <span>

namespace kinetra {

/// The shape of one tone's oscillator. `noise` is white noise from a generator seeded per
/// played sound, so the same calls give the same samples.
enum class Waveform : std::uint8_t { sine, square, triangle, saw, noise };

/// One synthesized tone: an oscillator whose pitch slides exponentially from `start_hz` to
/// `end_hz` over the tone's length, shaped by a linear envelope that rises over `attack`, stays
/// at `volume` for `hold` and falls to silence over `release`. Times are in seconds from the
/// start of the effect; the tone sounds from `delay` to `delay + attack + hold + release`.
/// Negative or NaN times count as zero and each time is capped at max_sound_seconds;
/// frequencies are clamped to the range the mixer's sample rate can carry. For `noise`, the
/// frequency sets how often a new random value is drawn, so a lower one sounds darker.
struct Tone {
    Waveform wave{Waveform::square};
    float start_hz{440.0f};
    float end_hz{440.0f};
    float delay{0.0f};
    float attack{0.005f};
    float hold{0.0f};
    float release{0.1f};
    /// Peak amplitude of this tone, 0 to 1, before the effect's gain and the master volume.
    float volume{0.5f};
    /// Fraction of a square wave's period that is high, 0.05 to 0.95; ignored by other shapes.
    float duty{0.5f};
};

/// The most tones one effect layers.
inline constexpr std::size_t max_tones = 4;
/// The longest each of a tone's times (delay, attack, hold, release) may be, in seconds.
inline constexpr float max_sound_seconds = 10.0f;
/// The lowest frequency a tone plays, in Hz.
inline constexpr float min_tone_hz = 20.0f;

/// A sound effect: the first `count` of `tones` (at most max_tones), mixed together. A plain
/// value that an application keeps as a constant; Kinetra's own palette is in `sounds`.
struct SoundEffect {
    std::array<Tone, max_tones> tones{};
    std::size_t count{};
};

/// The player's sound settings, which an application keeps for the whole run like its
/// Accessibility, shows with sound_row() (runtime/settings_view.h) and hands to
/// Audio::apply() (runtime/audio.h). The defaults were chosen by the user on 2026-12-11.
struct SoundSettings {
    /// Whether sound plays at all.
    bool on{true};
    /// Master volume, 0 (silent) to 1 (full scale).
    float volume{0.3f};
    /// Whether the UI kit's own sounds play: the click run_launcher() plays for a click its menu
    /// takes, and any click or hover sound of the UI. Off by default (SMB-M87/Kinetra#416, chosen
    /// by the user on 2026-12-16) until a set chosen by ear replaces the current click; an
    /// application's own cues (sounds::hit() and the like) do not look at it. No settings row
    /// shows it; an application that wants UI sounds sets it before Audio::apply().
    bool ui{false};
};

/// Kinetra's palette of short effects in a chiptune style, for the moments applications
/// share. Which effect an event plays is the application's choice.
namespace sounds {

/// A short, quiet blip for a pressed button or a toggled row.
constexpr SoundEffect click() {
    return {{Tone{.wave = Waveform::square,
                  .start_hz = 1200.0f,
                  .end_hz = 900.0f,
                  .attack = 0.001f,
                  .hold = 0.01f,
                  .release = 0.03f,
                  .volume = 0.3f,
                  .duty = 0.25f}},
            1};
}

/// A thud with a burst of noise, for a collision or a blow.
constexpr SoundEffect hit() {
    return {{Tone{.wave = Waveform::noise,
                  .start_hz = 6000.0f,
                  .end_hz = 1500.0f,
                  .attack = 0.001f,
                  .hold = 0.02f,
                  .release = 0.12f,
                  .volume = 0.45f},
             Tone{.wave = Waveform::square,
                  .start_hz = 220.0f,
                  .end_hz = 90.0f,
                  .attack = 0.001f,
                  .hold = 0.02f,
                  .release = 0.1f,
                  .volume = 0.35f}},
            2};
}

/// A rising arpeggio of three notes, for something gained, such as a gift picked up.
constexpr SoundEffect pickup() {
    const auto note = [](float hz, float delay) {
        return Tone{.wave = Waveform::square,
                    .start_hz = hz,
                    .end_hz = hz,
                    .delay = delay,
                    .attack = 0.002f,
                    .hold = 0.04f,
                    .release = 0.06f,
                    .volume = 0.3f};
    };
    return {{note(660.0f, 0.0f), note(880.0f, 0.06f), note(1320.0f, 0.12f)}, 3};
}

/// A long falling slide over a rumble of noise, for a death or a game over.
constexpr SoundEffect death() {
    return {{Tone{.wave = Waveform::square,
                  .start_hz = 440.0f,
                  .end_hz = 55.0f,
                  .attack = 0.005f,
                  .hold = 0.5f,
                  .release = 0.4f,
                  .volume = 0.35f},
             Tone{.wave = Waveform::triangle,
                  .start_hz = 220.0f,
                  .end_hz = 40.0f,
                  .attack = 0.005f,
                  .hold = 0.5f,
                  .release = 0.4f,
                  .volume = 0.4f},
             Tone{.wave = Waveform::noise,
                  .start_hz = 1200.0f,
                  .end_hz = 200.0f,
                  .delay = 0.05f,
                  .attack = 0.01f,
                  .hold = 0.2f,
                  .release = 0.5f,
                  .volume = 0.25f}},
            3};
}

/// Two short beeps, for a danger that comes near, such as a hunter.
constexpr SoundEffect warning() {
    const auto beep = [](float delay) {
        return Tone{.wave = Waveform::triangle,
                    .start_hz = 880.0f,
                    .end_hz = 830.0f,
                    .delay = delay,
                    .attack = 0.005f,
                    .hold = 0.08f,
                    .release = 0.04f,
                    .volume = 0.4f};
    };
    return {{beep(0.0f), beep(0.18f)}, 2};
}

/// Three candidate sets of UI sounds (SMB-M87/Kinetra#421, step 2 of SMB-M87/Kinetra-Lab#946),
/// each with the same four effects: `click` for a pressed button or a toggled row, `hover` for
/// the pointer entering a control (quieter and shorter than the click), `start` for a session
/// that begins, and `error` for an action that is refused. The user picks one set by ear; it
/// then becomes the UI kit's sound and the other two are removed. Until then no event plays
/// them and SoundSettings::ui stays false. Every effect is under half a second and peaks at no
/// more than 0.5 at full volume.
namespace ui_sets {

/// Soft and woody: sine tones whose pitch falls quickly, like a marimba bar or a wooden
/// knock, with a gentle attack instead of the square's hard edge.
namespace wood {

constexpr SoundEffect click() {
    return {{Tone{.wave = Waveform::sine,
                  .start_hz = 950.0f,
                  .end_hz = 700.0f,
                  .attack = 0.002f,
                  .release = 0.05f,
                  .volume = 0.35f},
             Tone{.wave = Waveform::triangle,
                  .start_hz = 1900.0f,
                  .end_hz = 1400.0f,
                  .attack = 0.001f,
                  .release = 0.015f,
                  .volume = 0.08f}},
            2};
}

constexpr SoundEffect hover() {
    return {{Tone{.wave = Waveform::sine,
                  .start_hz = 720.0f,
                  .end_hz = 660.0f,
                  .attack = 0.004f,
                  .release = 0.03f,
                  .volume = 0.12f}},
            1};
}

constexpr SoundEffect start() {
    const auto bar = [](float hz, float delay) {
        return Tone{.wave = Waveform::sine,
                    .start_hz = hz * 1.04f,
                    .end_hz = hz,
                    .delay = delay,
                    .attack = 0.003f,
                    .hold = 0.02f,
                    .release = 0.14f,
                    .volume = 0.3f};
    };
    return {{bar(523.25f, 0.0f), bar(783.99f, 0.08f)}, 2};
}

constexpr SoundEffect error() {
    const auto knock = [](float hz, float delay) {
        return Tone{.wave = Waveform::triangle,
                    .start_hz = hz * 1.05f,
                    .end_hz = hz,
                    .delay = delay,
                    .attack = 0.004f,
                    .hold = 0.04f,
                    .release = 0.1f,
                    .volume = 0.3f};
    };
    return {{knock(329.63f, 0.0f), knock(261.63f, 0.12f)}, 2};
}

} // namespace wood

/// Glassy and bright: high sines with a faint inharmonic partial, like a tapped glass, that
/// ring a little longer than they are loud.
namespace glass {

constexpr SoundEffect click() {
    return {{Tone{.wave = Waveform::sine,
                  .start_hz = 2093.0f,
                  .end_hz = 2093.0f,
                  .attack = 0.001f,
                  .release = 0.08f,
                  .volume = 0.2f},
             Tone{.wave = Waveform::sine,
                  .start_hz = 5230.0f,
                  .end_hz = 5230.0f,
                  .attack = 0.001f,
                  .release = 0.03f,
                  .volume = 0.06f}},
            2};
}

constexpr SoundEffect hover() {
    return {{Tone{.wave = Waveform::sine,
                  .start_hz = 3136.0f,
                  .end_hz = 3136.0f,
                  .attack = 0.003f,
                  .release = 0.04f,
                  .volume = 0.07f}},
            1};
}

constexpr SoundEffect start() {
    const auto chime = [](float hz, float delay) {
        return Tone{.wave = Waveform::sine,
                    .start_hz = hz,
                    .end_hz = hz,
                    .delay = delay,
                    .attack = 0.002f,
                    .release = 0.2f,
                    .volume = 0.18f};
    };
    return {{chime(1318.5f, 0.0f), chime(1568.0f, 0.05f), chime(2093.0f, 0.1f)}, 3};
}

constexpr SoundEffect error() {
    // A minor second, struck twice: the two pitches beat against each other.
    const auto clash = [](float hz, float delay) {
        return Tone{.wave = Waveform::sine,
                    .start_hz = hz,
                    .end_hz = hz,
                    .delay = delay,
                    .attack = 0.003f,
                    .hold = 0.04f,
                    .release = 0.1f,
                    .volume = 0.16f};
    };
    return {{clash(1480.0f, 0.0f), clash(1568.0f, 0.0f), clash(1480.0f, 0.15f), clash(1568.0f, 0.15f)}, 4};
}

} // namespace glass

/// Low and muted: soft triangles in a low register with a slower attack, like a press on a
/// felt pad; it sits under the program's other sounds rather than over them.
namespace felt {

constexpr SoundEffect click() {
    return {{Tone{.wave = Waveform::triangle,
                  .start_hz = 260.0f,
                  .end_hz = 200.0f,
                  .attack = 0.004f,
                  .release = 0.045f,
                  .volume = 0.4f},
             Tone{.wave = Waveform::noise,
                  .start_hz = 900.0f,
                  .end_hz = 600.0f,
                  .attack = 0.001f,
                  .release = 0.012f,
                  .volume = 0.05f}},
            2};
}

constexpr SoundEffect hover() {
    return {{Tone{.wave = Waveform::triangle,
                  .start_hz = 190.0f,
                  .end_hz = 175.0f,
                  .attack = 0.006f,
                  .release = 0.03f,
                  .volume = 0.15f}},
            1};
}

constexpr SoundEffect start() {
    return {{Tone{.wave = Waveform::triangle,
                  .start_hz = 196.0f,
                  .end_hz = 392.0f,
                  .attack = 0.01f,
                  .hold = 0.05f,
                  .release = 0.12f,
                  .volume = 0.3f},
             Tone{.wave = Waveform::sine,
                  .start_hz = 392.0f,
                  .end_hz = 392.0f,
                  .delay = 0.08f,
                  .attack = 0.01f,
                  .release = 0.18f,
                  .volume = 0.2f}},
            2};
}

constexpr SoundEffect error() {
    const auto thud = [](float from, float to, float delay) {
        return Tone{.wave = Waveform::triangle,
                    .start_hz = from,
                    .end_hz = to,
                    .delay = delay,
                    .attack = 0.005f,
                    .hold = 0.06f,
                    .release = 0.1f,
                    .volume = 0.4f};
    };
    return {{thud(150.0f, 115.0f, 0.0f), thud(140.0f, 100.0f, 0.17f)}, 2};
}

} // namespace felt

} // namespace ui_sets

} // namespace sounds

/// Mixes the effects that play into one mono stream of float samples, synthesizing each
/// tone as it goes. Its output depends only on the calls made to it: the same play() and
/// mix() calls give the same samples, and a mix() of a buffer in pieces gives the same samples
/// as one mix() of the whole. mix() allocates nothing and does bounded work per sample (at
/// most max_voices × max_tones tones), so it may run in an audio callback. Not thread-safe:
/// the caller serializes play() and the setters with mix(), as Audio does with SDL's lock.
class SoundMixer {
  public:
    /// The most effects that sound at once; play() on a full mixer replaces the oldest.
    static constexpr std::size_t max_voices = 16;

    /// A mixer for `sample_rate` samples per second (clamped to 8000 to 192000), silent, at
    /// the volume and on/off state of a default SoundSettings.
    explicit SoundMixer(int sample_rate = 48000) : rate_(std::clamp(sample_rate, 8000, 192000)) {}

    int sample_rate() const { return rate_; }

    /// Starts `effect` with the next sample that mix() writes, scaled by `gain` (0 to 1; NaN
    /// counts as 0). An effect without tones, or with only silent ones, still takes a voice
    /// until its tones would have ended.
    void play(const SoundEffect &effect, float gain = 1.0f) {
        Voice *slot = &voices_[0];
        for (auto &voice : voices_) {
            if (!voice.active) {
                slot = &voice;
                break;
            }
            if (voice.serial < slot->serial)
                slot = &voice;
        }
        Voice &voice = *slot;
        voice = Voice{};
        voice.active = true;
        voice.serial = ++played_;
        voice.gain = unit(gain);
        // xorshift32 needs a non-zero state; the golden-ratio multiplier spreads serials apart.
        voice.noise_state = std::uint32_t(voice.serial * 0x9E3779B9u) | 1u;
        voice.count = std::min(effect.count, max_tones);
        for (std::size_t i = 0; i < voice.count; ++i) {
            const Tone &tone = effect.tones[i];
            ToneState &state = voice.tones[i];
            state.wave = tone.wave;
            state.start = samples(tone.delay);
            state.attack = samples(tone.attack);
            state.hold = samples(tone.hold);
            state.release = samples(tone.release);
            state.volume = unit(tone.volume);
            state.duty = std::isnan(tone.duty) ? 0.5f : std::clamp(tone.duty, 0.05f, 0.95f);
            const double from = hz(tone.start_hz);
            const double to = hz(tone.end_hz);
            const std::int64_t length = state.attack + state.hold + state.release;
            state.step = from / rate_;
            // The exponential slide as one factor per sample: no pow() in the sample loop.
            state.ratio = length > 0 ? std::pow(to / from, 1.0 / double(length)) : 1.0;
            voice.end = std::max(voice.end, state.start + length);
        }
        if (voice.end == 0)
            voice.active = false;
    }

    /// Overwrites `out` with the next `out.size()` samples, each in [-1, 1]. Voices advance
    /// while muted, so an effect that started before a mute does not resume after it.
    void mix(std::span<float> out) {
        const float master = on_ ? volume_ : 0.0f;
        for (float &sample : out) {
            double sum = 0.0;
            for (auto &voice : voices_)
                if (voice.active)
                    sum += voice.gain * next_sample(voice);
            sample = float(std::clamp(sum * master, -1.0, 1.0));
        }
    }

    /// Sets the master volume, clamped to 0 to 1 (NaN counts as 0).
    void set_volume(float volume) { volume_ = unit(volume); }
    float volume() const { return volume_; }
    /// Switches all sound on or off; off keeps the voices running silently.
    void set_on(bool on) { on_ = on; }
    bool on() const { return on_; }
    /// Applies an application's sound settings: set_on() and set_volume().
    void apply(const SoundSettings &settings) {
        set_on(settings.on);
        set_volume(settings.volume);
    }
    /// How many effects still sound.
    std::size_t playing() const {
        return std::size_t(
            std::count_if(voices_.begin(), voices_.end(), [](const Voice &voice) { return voice.active; }));
    }
    /// Silences every effect at once.
    void stop() {
        for (auto &voice : voices_)
            voice.active = false;
    }

  private:
    struct ToneState {
        Waveform wave{};
        /// Sample of the voice at which the tone starts, and its envelope's parts in samples.
        std::int64_t start{}, attack{}, hold{}, release{};
        float volume{}, duty{};
        /// The oscillator's phase in periods, its advance per sample, and that advance's
        /// factor per sample for the slide.
        double phase{}, step{}, ratio{1.0};
        /// The value noise holds until its phase wraps.
        float noise{};
    };
    struct Voice {
        std::array<ToneState, max_tones> tones{};
        std::size_t count{};
        float gain{};
        /// Samples played so far, and the sample after the last tone ends.
        std::int64_t at{}, end{};
        std::uint32_t noise_state{1};
        /// Order of play(): the smallest active serial is the oldest voice.
        std::uint64_t serial{};
        bool active{};
    };

    static float unit(float value) { return std::isnan(value) ? 0.0f : std::clamp(value, 0.0f, 1.0f); }

    std::int64_t samples(float seconds) const {
        const float clamped = std::isnan(seconds) ? 0.0f : std::clamp(seconds, 0.0f, max_sound_seconds);
        return std::int64_t(std::lround(double(clamped) * rate_));
    }

    /// A frequency the sample rate carries: below Nyquist with a margin, so a square still
    /// alternates.
    double hz(float value) const {
        const double top = 0.45 * rate_;
        return std::isnan(value) ? double(min_tone_hz) : std::clamp(double(value), double(min_tone_hz), top);
    }

    static float noise_value(std::uint32_t &state) {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        return float(state) / 2147483648.0f - 1.0f;
    }

    float next_sample(Voice &voice) {
        double sum = 0.0;
        for (std::size_t i = 0; i < voice.count; ++i) {
            ToneState &tone = voice.tones[i];
            const std::int64_t k = voice.at - tone.start;
            const std::int64_t length = tone.attack + tone.hold + tone.release;
            if (k < 0 || k >= length)
                continue;
            double envelope = 1.0;
            if (k < tone.attack)
                envelope = double(k) / double(tone.attack);
            else if (k >= tone.attack + tone.hold)
                envelope = double(length - k) / double(tone.release);
            if (k == 0 && tone.wave == Waveform::noise)
                tone.noise = noise_value(voice.noise_state);
            double value = 0.0;
            switch (tone.wave) {
            case Waveform::sine:
                value = std::sin(2.0 * std::numbers::pi * tone.phase);
                break;
            case Waveform::square:
                value = tone.phase < tone.duty ? 1.0 : -1.0;
                break;
            case Waveform::triangle:
                value = 4.0 * std::abs(tone.phase - 0.5) - 1.0;
                break;
            case Waveform::saw:
                value = 2.0 * tone.phase - 1.0;
                break;
            case Waveform::noise:
                value = tone.noise;
                break;
            }
            sum += tone.volume * envelope * value;
            tone.phase += tone.step;
            if (tone.phase >= 1.0) {
                tone.phase -= std::floor(tone.phase);
                if (tone.wave == Waveform::noise)
                    tone.noise = noise_value(voice.noise_state);
            }
            tone.step *= tone.ratio;
        }
        if (++voice.at >= voice.end)
            voice.active = false;
        return float(sum);
    }

    std::array<Voice, max_voices> voices_{};
    std::uint64_t played_{};
    int rate_;
    float volume_{SoundSettings{}.volume};
    bool on_{SoundSettings{}.on};
};

} // namespace kinetra
