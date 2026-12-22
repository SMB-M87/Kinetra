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

struct HeldControls {
    float hz{440.0f};
    float volume{0.5f};
    float cutoff_hz{1000.0f};
    float resonance{0.707f};
};

struct HeldTone {
    Waveform wave{Waveform::noise};
    float duty{0.5f};
    Filter filter{Filter::none};
    HeldControls controls{};
};

inline constexpr std::size_t max_held_tones = 8;
inline constexpr float held_glide_seconds = 0.02f;

enum class HeldToneId : std::uint64_t { none = 0 };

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
            state.oscillator.wave = tone.wave;
            state.start = samples(tone.delay);
            state.attack = samples(tone.attack);
            state.hold = samples(tone.hold);
            state.release = samples(tone.release);
            state.volume = unit(tone.volume);
            state.oscillator.duty = duty(tone.duty);
            state.decay = tone.decay;
            state.filter.kind = tone.filter;
            if (tone.filter != Filter::none)
                state.filter.tune(filter_gain(tone.cutoff_hz), damping(tone.resonance));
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

    HeldToneId hold(const HeldTone &tone) {
        if (holding() == max_held_tones)
            return HeldToneId::none;
        HeldVoice *slot = &held_[0];
        for (auto &voice : held_) {
            if (voice.stage == HeldStage::free) {
                slot = &voice;
                break;
            }
            if (slot->stage == HeldStage::holding ||
                (voice.stage == HeldStage::fading && voice.id < slot->id))
                slot = &voice;
        }
        HeldVoice &voice = *slot;
        if (voice.stage == HeldStage::fading)
            cut_short_.restart(cut_short_.now + voice.heard, 0.0, glide_samples());
        voice = HeldVoice{};
        voice.stage = HeldStage::holding;
        voice.id = ++held_count_;
        voice.noise_state = std::uint32_t(voice.id * 0x9E3779B9u) | 1u;
        voice.oscillator.wave = tone.wave;
        voice.oscillator.duty = duty(tone.duty);
        voice.oscillator.noise = noise_value(voice.noise_state);
        voice.filter.kind = tone.filter;
        const HeldControls &controls = tone.controls;
        voice.volume = unit(controls.volume);
        voice.step = Glide{hz(controls.hz) / rate_};
        voice.filter_gain = Glide{filter_gain(controls.cutoff_hz)};
        voice.damping = Glide{damping(controls.resonance)};
        voice.level.towards(voice.volume * double(master_volume()), glide_samples());
        return HeldToneId{voice.id};
    }

    void change(HeldToneId id, const HeldControls &controls) {
        HeldVoice *voice = find(id);
        if (!voice)
            return;
        const int audible_glide = voice->level.now == 0.0 ? 0 : glide_samples();
        voice->volume = unit(controls.volume);
        voice->level.towards(voice->volume * double(master_volume()), glide_samples());
        voice->step.towards(hz(controls.hz) / rate_, audible_glide);
        voice->filter_gain.towards(filter_gain(controls.cutoff_hz), audible_glide);
        voice->damping.towards(damping(controls.resonance), audible_glide);
    }

    void release(HeldToneId id) {
        if (HeldVoice *voice = find(id))
            fade(*voice);
    }

    std::size_t holding() const {
        return std::size_t(std::count_if(held_.begin(), held_.end(), [](const HeldVoice &voice) {
            return voice.stage == HeldStage::holding;
        }));
    }

    void mix(std::span<float> out) {
        const float master = master_volume();
        for (float &sample : out) {
            double sum = 0.0;
            for (auto &voice : voices_)
                if (voice.active) {
                    const float voiced = voice.gain * next_sample(voice);
                    sum += voiced;
                }
            double held = cut_short_.now;
            cut_short_.advance();
            for (auto &voice : held_)
                if (voice.stage != HeldStage::free)
                    held += next_sample(voice);
            sample = float(std::clamp(sum * master + held, -1.0, 1.0));
        }
    }

    void set_volume(float volume) {
        volume_ = unit(volume);
        level_held();
    }
    float volume() const { return volume_; }
    void set_on(bool on) {
        on_ = on;
        level_held();
    }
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
        for (auto &voice : held_)
            if (voice.stage == HeldStage::holding)
                fade(voice);
    }

  private:
    struct Oscillator {
        Waveform wave{};
        float duty{};
        double phase{};
        float noise{};

        double value() const {
            switch (wave) {
            case Waveform::sine:
                return std::sin(2.0 * std::numbers::pi * phase);
            case Waveform::square:
                return phase < duty ? 1.0 : -1.0;
            case Waveform::triangle:
                return 4.0 * std::abs(phase - 0.5) - 1.0;
            case Waveform::saw:
                return 2.0 * phase - 1.0;
            case Waveform::noise:
                return noise;
            }
            return 0.0;
        }

        void advance(double step, std::uint32_t &noise_state) {
            phase += step;
            if (phase >= 1.0) {
                phase -= std::floor(phase);
                if (wave == Waveform::noise)
                    noise = noise_value(noise_state);
            }
        }
    };
    struct FilterState {
        Filter kind{};
        double k{}, a1{}, a2{}, a3{}, ic1{}, ic2{};

        void tune(double g, double damping) {
            k = damping;
            a1 = 1.0 / (1.0 + g * (g + k));
            a2 = g * a1;
            a3 = g * a2;
        }

        double pass(double value) {
            if (kind == Filter::none)
                return value;
            const double v3 = value - ic2;
            const double v1 = a1 * ic1 + a2 * v3;
            const double v2 = ic2 + a2 * ic1 + a3 * v3;
            ic1 = 2.0 * v1 - ic1;
            ic2 = 2.0 * v2 - ic2;
            if (kind == Filter::lowpass)
                return v2;
            if (kind == Filter::bandpass)
                return k * v1;
            return value - k * v1 - v2;
        }
    };
    struct ToneState {
        Oscillator oscillator{};
        std::int64_t start{}, attack{}, hold{}, release{};
        float volume{};
        Decay decay{};
        FilterState filter{};
        double fall{1.0}, level{1.0};
        double step{}, ratio{1.0};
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
    struct Glide {
        double now{};
        double target{now};
        double step{};
        int left{};

        void towards(double value, int samples) {
            if (value != target)
                restart(now, value, samples);
        }

        void restart(double from, double value, int samples) {
            now = from;
            target = value;
            left = samples;
            step = samples > 0 ? (target - now) / samples : 0.0;
            if (samples == 0)
                now = target;
        }

        void advance() {
            if (left == 0)
                return;
            --left;
            now = left == 0 ? target : now + step;
        }
    };
    enum class HeldStage : std::uint8_t { free, holding, fading };
    struct HeldVoice {
        HeldStage stage{};
        std::uint64_t id{};
        std::uint32_t noise_state{1};
        Oscillator oscillator{};
        FilterState filter{};
        double volume{};
        double heard{};
        Glide level{}, step{}, filter_gain{}, damping{};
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

    static float duty(float value) { return std::isnan(value) ? 0.5f : std::clamp(value, 0.05f, 0.95f); }

    static double damping(float resonance) {
        return 1.0 / (std::isnan(resonance) ? 0.707 : std::clamp(double(resonance), 0.5, 40.0));
    }

    double filter_gain(float cutoff_hz) const { return std::tan(std::numbers::pi * hz(cutoff_hz) / rate_); }

    float master_volume() const { return on_ ? volume_ : 0.0f; }

    int glide_samples() const { return int(samples(held_glide_seconds)); }

    HeldVoice *find(HeldToneId id) {
        for (auto &voice : held_)
            if (voice.stage == HeldStage::holding && HeldToneId{voice.id} == id)
                return &voice;
        return nullptr;
    }

    void level_held() {
        for (auto &voice : held_)
            if (voice.stage == HeldStage::holding)
                voice.level.towards(voice.volume * double(master_volume()), glide_samples());
    }

    void fade(HeldVoice &voice) {
        voice.level.towards(0.0, glide_samples());
        voice.stage = voice.level.now == 0.0 ? HeldStage::free : HeldStage::fading;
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
            if (k == 0 && tone.oscillator.wave == Waveform::noise)
                tone.oscillator.noise = noise_value(voice.noise_state);
            const double value = tone.filter.pass(tone.oscillator.value());
            sum += tone.volume * envelope * value;
            tone.oscillator.advance(tone.step, voice.noise_state);
            tone.step *= tone.ratio;
        }
        if (++voice.at >= voice.end)
            voice.active = false;
        return float(sum);
    }

    double next_sample(HeldVoice &voice) {
        if (voice.filter.kind != Filter::none)
            voice.filter.tune(voice.filter_gain.now, voice.damping.now);
        voice.heard = voice.level.now * voice.filter.pass(voice.oscillator.value());
        voice.oscillator.advance(voice.step.now, voice.noise_state);
        for (Glide *glide : {&voice.level, &voice.step, &voice.filter_gain, &voice.damping})
            glide->advance();
        if (voice.stage == HeldStage::fading && voice.level.now == 0.0)
            voice.stage = HeldStage::free;
        return voice.heard;
    }

    std::array<Voice, max_voices> voices_{};
    std::array<HeldVoice, 2 * max_held_tones> held_{};
    Glide cut_short_{};
    std::uint64_t played_{};
    std::uint64_t held_count_{};
    int rate_;
    float volume_{SoundSettings{}.volume};
    bool on_{SoundSettings{}.on};
};

}
