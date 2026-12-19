#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numbers>
#include <span>

namespace kinetra {

enum class Waveform : std::uint8_t { sine, square, triangle, saw, noise };

enum class Decay : std::uint8_t { linear, exponential };

enum class Filter : std::uint8_t { none, lowpass, bandpass, highpass };

struct Tone {
    Waveform wave{Waveform::square};
    float start_hz{440.0f};
    float end_hz{440.0f};
    float delay{0.0f};
    float attack{0.005f};
    float hold{0.0f};
    float release{0.1f};
    float volume{0.5f};
    float duty{0.5f};
    Decay decay{Decay::linear};
    Filter filter{Filter::none};
    float cutoff_hz{1000.0f};
    float resonance{0.707f};
};

inline constexpr std::size_t max_tones = 8;
inline constexpr float max_sound_seconds = 10.0f;
inline constexpr float min_tone_hz = 20.0f;

struct SoundEffect {
    std::array<Tone, max_tones> tones{};
    std::size_t count{};
};

struct SoundSettings {
    bool on{true};
    float volume{0.3f};
    bool ui{true};
};

namespace sounds {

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

namespace ui {

constexpr Tone thump(float from, float to, float volume, float ring, float delay = 0.0f) {
    return Tone{.wave = Waveform::sine,
                .start_hz = from,
                .end_hz = to,
                .delay = delay,
                .attack = 0.002f,
                .release = ring,
                .volume = volume,
                .decay = Decay::exponential};
}

constexpr SoundEffect click() {
    return {{thump(320.0f, 160.0f, 0.4f, 0.05f), Tone{.wave = Waveform::noise,
                                                      .start_hz = 20000.0f,
                                                      .end_hz = 20000.0f,
                                                      .attack = 0.001f,
                                                      .release = 0.01f,
                                                      .volume = 0.1f,
                                                      .decay = Decay::exponential,
                                                      .filter = Filter::lowpass,
                                                      .cutoff_hz = 900.0f}},
            2};
}

constexpr SoundEffect hover() {
    return {{thump(240.0f, 170.0f, 0.12f, 0.03f)}, 1};
}

constexpr SoundEffect start() {
    return {{Tone{.wave = Waveform::sine,
                  .start_hz = 220.0f,
                  .end_hz = 440.0f,
                  .attack = 0.004f,
                  .hold = 0.05f,
                  .release = 0.06f,
                  .volume = 0.3f,
                  .decay = Decay::exponential},
             thump(330.0f, 330.0f, 0.2f, 0.25f, 0.08f)},
            2};
}

constexpr SoundEffect error() {
    return {{thump(200.0f, 120.0f, 0.4f, 0.09f), thump(170.0f, 100.0f, 0.4f, 0.12f, 0.14f)}, 2};
}

}

}

class SoundMixer {
  public:
    static constexpr std::size_t max_voices = 16;

    explicit SoundMixer(int sample_rate = 48000) : rate_(std::clamp(sample_rate, 8000, 192000)) {}

    int sample_rate() const { return rate_; }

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
            state.decay = tone.decay;
            state.filter = tone.filter;
            if (tone.filter != Filter::none) {
                const double q =
                    std::isnan(tone.resonance) ? 0.707 : std::clamp(double(tone.resonance), 0.5, 40.0);
                const double g = std::tan(std::numbers::pi * hz(tone.cutoff_hz) / rate_);
                state.k = 1.0 / q;
                state.a1 = 1.0 / (1.0 + g * (g + state.k));
                state.a2 = g * state.a1;
                state.a3 = g * state.a2;
            }
            const double from = hz(tone.start_hz);
            const double to = hz(tone.end_hz);
            const std::int64_t length = state.attack + state.hold + state.release;
            state.step = from / rate_;
            state.ratio = length > 0 ? std::pow(to / from, 1.0 / double(length)) : 1.0;
            state.fall = state.release > 0 ? std::pow(fall_floor, 1.0 / double(state.release)) : 1.0;
            voice.end = std::max(voice.end, state.start + length);
        }
        if (voice.end == 0)
            voice.active = false;
    }

    void mix(std::span<float> out) {
        const float master = on_ ? volume_ : 0.0f;
        for (float &sample : out) {
            double sum = 0.0;
            for (auto &voice : voices_)
                if (voice.active) {
                    const float voiced = voice.gain * next_sample(voice);
                    sum += voiced;
                }
            sample = float(std::clamp(sum * master, -1.0, 1.0));
        }
    }

    void set_volume(float volume) { volume_ = unit(volume); }
    float volume() const { return volume_; }
    void set_on(bool on) { on_ = on; }
    bool on() const { return on_; }
    void apply(const SoundSettings &settings) {
        set_on(settings.on);
        set_volume(settings.volume);
    }
    std::size_t playing() const {
        return std::size_t(
            std::count_if(voices_.begin(), voices_.end(), [](const Voice &voice) { return voice.active; }));
    }
    void stop() {
        for (auto &voice : voices_)
            voice.active = false;
    }

  private:
    struct ToneState {
        Waveform wave{};
        std::int64_t start{}, attack{}, hold{}, release{};
        float volume{}, duty{};
        Decay decay{};
        Filter filter{};
        double fall{1.0}, level{1.0};
        double k{}, a1{}, a2{}, a3{}, ic1{}, ic2{};
        double phase{}, step{}, ratio{1.0};
        float noise{};
    };
    struct Voice {
        std::array<ToneState, max_tones> tones{};
        std::size_t count{};
        float gain{};
        std::int64_t at{}, end{};
        std::uint32_t noise_state{1};
        std::uint64_t serial{};
        bool active{};
    };

    static constexpr double fall_floor = 0.001;

    static float unit(float value) { return std::isnan(value) ? 0.0f : std::clamp(value, 0.0f, 1.0f); }

    std::int64_t samples(float seconds) const {
        const float clamped = std::isnan(seconds) ? 0.0f : std::clamp(seconds, 0.0f, max_sound_seconds);
        return std::int64_t(std::lround(double(clamped) * rate_));
    }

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
            else if (k >= tone.attack + tone.hold) {
                if (tone.decay == Decay::exponential) {
                    envelope = (tone.level - fall_floor) / (1.0 - fall_floor);
                    tone.level *= tone.fall;
                } else {
                    envelope = double(length - k) / double(tone.release);
                }
            }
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
            if (tone.filter != Filter::none) {
                const double v3 = value - tone.ic2;
                const double v1 = tone.a1 * tone.ic1 + tone.a2 * v3;
                const double v2 = tone.ic2 + tone.a2 * tone.ic1 + tone.a3 * v3;
                tone.ic1 = 2.0 * v1 - tone.ic1;
                tone.ic2 = 2.0 * v2 - tone.ic2;
                if (tone.filter == Filter::lowpass)
                    value = v2;
                else if (tone.filter == Filter::bandpass)
                    value = tone.k * v1;
                else
                    value = value - tone.k * v1 - v2;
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

}
