// Window-free tests for kinetra::SoundMixer and the palette (include/kinetra/runtime/sound.h):
// timing, envelope, pitch, volume, voices, determinism and invalid input, with no device.

#include <kinetra/runtime/sound.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <span>
#include <utility>
#include <vector>

using kinetra::SoundEffect;
using kinetra::SoundMixer;
using kinetra::Tone;
using kinetra::Waveform;

namespace {

constexpr int rate = 48000;

/// `seconds` of the mixer's output at full volume, unless the test set another.
std::vector<float> render(SoundMixer &mixer, double seconds) {
    std::vector<float> out(std::size_t(seconds * rate));
    mixer.mix(out);
    return out;
}

SoundMixer loud_mixer() {
    SoundMixer mixer(rate);
    mixer.set_volume(1.0f);
    return mixer;
}

SoundEffect one(const Tone &tone) {
    return {{tone}, 1};
}

/// Index of the first and one past the last non-zero sample; {0, 0} for silence.
std::pair<std::size_t, std::size_t> sounding(const std::vector<float> &samples) {
    std::size_t first = samples.size(), last = 0;
    for (std::size_t i = 0; i < samples.size(); ++i)
        if (samples[i] != 0.0f) {
            first = std::min(first, i);
            last = i + 1;
        }
    return first < last ? std::pair{first, last} : std::pair<std::size_t, std::size_t>{0, 0};
}

/// Sign changes of a sine in samples [from, to).
int zero_crossings(const std::vector<float> &samples, std::size_t from, std::size_t to) {
    int count = 0;
    for (std::size_t i = from + 1; i < to; ++i)
        if ((samples[i - 1] < 0.0f) != (samples[i] < 0.0f))
            ++count;
    return count;
}

} // namespace

TEST_CASE("a tone sounds from its delay to the end of its release and is silent around it") {
    SoundMixer mixer = loud_mixer();
    mixer.play(one(Tone{.wave = Waveform::square,
                        .start_hz = 500.0f,
                        .end_hz = 500.0f,
                        .delay = 0.1f,
                        .attack = 0.01f,
                        .hold = 0.05f,
                        .release = 0.04f,
                        .volume = 0.5f}));
    const auto samples = render(mixer, 0.5);
    const auto [first, last] = sounding(samples);
    // The attack starts from zero, so the first sound is one sample after the delay.
    CHECK(first == std::size_t(0.1 * rate) + 1);
    CHECK(last == std::size_t(0.2 * rate));
    CHECK(mixer.playing() == 0);
}

TEST_CASE("the envelope rises over the attack, holds the volume and falls over the release") {
    SoundMixer mixer = loud_mixer();
    // A square at full duty-cycle amplitude: |sample| is the envelope times the volume.
    mixer.play(one(Tone{.wave = Waveform::square,
                        .start_hz = 100.0f,
                        .end_hz = 100.0f,
                        .attack = 0.1f,
                        .hold = 0.1f,
                        .release = 0.1f,
                        .volume = 0.8f}));
    const auto samples = render(mixer, 0.3);
    const auto at = [&](double seconds) { return std::abs(samples[std::size_t(seconds * rate)]); };
    CHECK(at(0.05) == doctest::Approx(0.4).epsilon(0.001));
    CHECK(at(0.1) == doctest::Approx(0.8).epsilon(0.001));
    CHECK(at(0.15) == doctest::Approx(0.8).epsilon(0.001));
    CHECK(at(0.25) == doctest::Approx(0.4).epsilon(0.001));
    CHECK(at(0.2999) < 0.01f);
}

TEST_CASE("a sine at f Hz crosses zero about 2f times a second, and a slide ends at its end pitch") {
    SoundMixer steady = loud_mixer();
    steady.play(one(Tone{.wave = Waveform::sine,
                         .start_hz = 440.0f,
                         .end_hz = 440.0f,
                         .attack = 0.0f,
                         .hold = 1.0f,
                         .release = 0.0f}));
    const auto flat = render(steady, 1.0);
    CHECK(zero_crossings(flat, 0, flat.size()) == doctest::Approx(880).epsilon(0.01));

    SoundMixer slide = loud_mixer();
    slide.play(one(Tone{.wave = Waveform::sine,
                        .start_hz = 200.0f,
                        .end_hz = 800.0f,
                        .attack = 0.0f,
                        .hold = 1.0f,
                        .release = 0.0f}));
    const auto sweep = render(slide, 1.0);
    // In the first and last tenth of a second the pitch is near its start and end value.
    const double start_hz = zero_crossings(sweep, 0, rate / 10) * 10.0 / 2.0;
    const double end_hz = zero_crossings(sweep, rate - rate / 10, rate) * 10.0 / 2.0;
    CHECK(start_hz == doctest::Approx(200.0 * std::pow(4.0, 0.05)).epsilon(0.05));
    CHECK(end_hz == doctest::Approx(800.0 * std::pow(4.0, -0.05)).epsilon(0.05));
}

TEST_CASE("sound off gives zeros, the volume scales linearly and the output stays in [-1, 1]") {
    const SoundEffect tone =
        one(Tone{.wave = Waveform::square, .attack = 0.0f, .hold = 0.1f, .release = 0.0f, .volume = 1.0f});
    SoundMixer full = loud_mixer();
    SoundMixer half(rate);
    half.set_volume(0.5f);
    SoundMixer off = loud_mixer();
    off.set_on(false);
    for (SoundMixer *mixer : {&full, &half, &off})
        mixer->play(tone, 0.5f);
    const auto a = render(full, 0.1), b = render(half, 0.1), c = render(off, 0.1);
    for (std::size_t i = 0; i < a.size(); ++i) {
        CHECK(b[i] == doctest::Approx(a[i] * 0.5f));
        CHECK(c[i] == 0.0f);
    }

    SoundMixer loud = loud_mixer();
    for (std::size_t i = 0; i < SoundMixer::max_voices; ++i)
        loud.play(tone);
    float peak = 0.0f;
    for (float sample : render(loud, 0.1))
        peak = std::max(peak, std::abs(sample));
    CHECK(peak == 1.0f);
}

TEST_CASE("UI sounds are off by default, while sound itself is on (SMB-M87/Kinetra#416)") {
    constexpr kinetra::SoundSettings settings{};
    CHECK(settings.on);
    CHECK_FALSE(settings.ui);
}

TEST_CASE("the default volume and on state are those of SoundSettings, and apply() sets both") {
    SoundMixer mixer(rate);
    CHECK(mixer.on() == kinetra::SoundSettings{}.on);
    CHECK(mixer.volume() == kinetra::SoundSettings{}.volume);
    mixer.apply({.on = false, .volume = 0.7f});
    CHECK_FALSE(mixer.on());
    CHECK(mixer.volume() == 0.7f);
}

TEST_CASE("a sound beyond the voices replaces the oldest, and finished voices free their slot") {
    SoundMixer mixer = loud_mixer();
    const SoundEffect short_tone = one(Tone{.attack = 0.0f, .hold = 0.01f, .release = 0.0f});
    const SoundEffect long_tone = one(Tone{.attack = 0.0f, .hold = 1.0f, .release = 0.0f});
    mixer.play(short_tone);
    for (std::size_t i = 1; i < SoundMixer::max_voices; ++i)
        mixer.play(long_tone);
    CHECK(mixer.playing() == SoundMixer::max_voices);
    render(mixer, 0.02);
    CHECK(mixer.playing() == SoundMixer::max_voices - 1);
    mixer.play(long_tone);
    mixer.play(long_tone);
    CHECK(mixer.playing() == SoundMixer::max_voices);
    mixer.stop();
    CHECK(mixer.playing() == 0);
}

TEST_CASE("the same calls give the same samples, and mixing in pieces equals one piece") {
    const auto run = [](std::size_t piece) {
        SoundMixer mixer = loud_mixer();
        mixer.play(kinetra::sounds::death());
        mixer.play(kinetra::sounds::hit(), 0.5f);
        std::vector<float> out(rate);
        for (std::size_t at = 0; at < out.size(); at += piece)
            mixer.mix(std::span<float>(out).subspan(at, std::min(piece, out.size() - at)));
        return out;
    };
    const auto whole = run(rate);
    CHECK(run(rate) == whole);
    CHECK(run(512) == whole);
    CHECK(run(333) == whole);
}

TEST_CASE("invalid input gives no NaN and no crash") {
    constexpr float nan = std::numeric_limits<float>::quiet_NaN();
    constexpr float inf = std::numeric_limits<float>::infinity();
    SoundMixer mixer = loud_mixer();
    mixer.play(one(Tone{.start_hz = nan,
                        .end_hz = inf,
                        .delay = -1.0f,
                        .attack = nan,
                        .hold = inf,
                        .release = -inf,
                        .volume = nan,
                        .duty = nan}));
    mixer.play(one(Tone{.wave = Waveform::noise, .start_hz = 1e9f, .end_hz = -5.0f, .volume = 2.0f}), nan);
    mixer.play(SoundEffect{.count = 99});
    mixer.play(SoundEffect{});
    mixer.set_volume(nan);
    CHECK(mixer.volume() == 0.0f);
    mixer.set_volume(1.0f);
    for (float sample : render(mixer, 0.2)) {
        REQUIRE_FALSE(std::isnan(sample));
        REQUIRE(std::abs(sample) <= 1.0f);
    }
    // Only the infinite hold still sounds: it is capped at max_sound_seconds, so it ends too.
    CHECK(mixer.playing() == 1);
}

TEST_CASE("the palette's effects are short and audible") {
    for (const SoundEffect &effect :
         {kinetra::sounds::click(), kinetra::sounds::hit(), kinetra::sounds::pickup(),
          kinetra::sounds::death(), kinetra::sounds::warning()}) {
        SoundMixer mixer = loud_mixer();
        mixer.play(effect);
        const auto samples = render(mixer, 1.5);
        CHECK(mixer.playing() == 0);
        float peak = 0.0f;
        for (float sample : samples)
            peak = std::max(peak, std::abs(sample));
        CHECK(peak > 0.2f);
        CHECK(peak <= 1.0f);
    }
}
