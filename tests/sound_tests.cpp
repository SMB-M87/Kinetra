#include <kinetra/runtime/sound.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <span>
#include <string>
#include <utility>
#include <vector>

using kinetra::SoundEffect;
using kinetra::SoundMixer;
using kinetra::Tone;
using kinetra::Waveform;

namespace {

constexpr int rate = 48000;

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

std::pair<std::size_t, std::size_t> sounding(const std::vector<float> &samples) {
    std::size_t first = samples.size(), last = 0;
    for (std::size_t i = 0; i < samples.size(); ++i)
        if (samples[i] != 0.0f) {
            first = std::min(first, i);
            last = i + 1;
        }
    return first < last ? std::pair{first, last} : std::pair<std::size_t, std::size_t>{0, 0};
}

int zero_crossings(const std::vector<float> &samples, std::size_t from, std::size_t to) {
    int count = 0;
    for (std::size_t i = from + 1; i < to; ++i)
        if ((samples[i - 1] < 0.0f) != (samples[i] < 0.0f))
            ++count;
    return count;
}

}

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
    CHECK(first == std::size_t(0.1 * rate) + 1);
    CHECK(last == std::size_t(0.2 * rate));
    CHECK(mixer.playing() == 0);
}

TEST_CASE("the envelope rises over the attack, holds the volume and falls over the release") {
    SoundMixer mixer = loud_mixer();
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

TEST_CASE("an exponential release falls fast, then slowly, and ends in exact silence") {
    SoundMixer mixer = loud_mixer();
    mixer.play(one(Tone{.wave = Waveform::square,
                        .start_hz = 100.0f,
                        .end_hz = 100.0f,
                        .attack = 0.001f,
                        .release = 0.3f,
                        .volume = 0.8f,
                        .decay = kinetra::Decay::exponential}));
    const auto samples = render(mixer, 0.4);
    const auto at = [&](double seconds) { return double(std::abs(samples[std::size_t(seconds * rate)])); };
    const double start = 0.001;
    CHECK(at(start + 0.1) == doctest::Approx(0.8 * (0.1 - 0.001) / 0.999).epsilon(0.01));
    CHECK(at(start + 0.2) == doctest::Approx(0.8 * (0.01 - 0.001) / 0.999).epsilon(0.02));
    CHECK(at(start + 0.1) < 0.8 / 3.0);
    CHECK(sounding(samples).second <= std::size_t((0.301) * rate));
    CHECK(mixer.playing() == 0);
    for (float sample : samples)
        CHECK(std::abs(sample) <= 0.8f);
}

namespace {

double filtered_rms(kinetra::Filter filter, float hz, float cutoff) {
    SoundMixer mixer = loud_mixer();
    mixer.play(one(Tone{.wave = Waveform::sine,
                        .start_hz = hz,
                        .end_hz = hz,
                        .attack = 0.001f,
                        .hold = 0.5f,
                        .release = 0.001f,
                        .volume = 0.5f,
                        .filter = filter,
                        .cutoff_hz = cutoff,
                        .resonance = 0.707f}));
    const auto samples = render(mixer, 0.5);
    double sum = 0.0;
    const std::size_t from = std::size_t(0.2 * rate), to = std::size_t(0.45 * rate);
    for (std::size_t i = from; i < to; ++i)
        sum += double(samples[i]) * double(samples[i]);
    return std::sqrt(sum / double(to - from));
}

}

TEST_CASE("a filter passes what its kind keeps and cuts the rest") {
    using kinetra::Filter;
    const double open = 0.5 / std::sqrt(2.0);
    CHECK(filtered_rms(Filter::none, 2000.0f, 200.0f) == doctest::Approx(open).epsilon(0.01));
    CHECK(filtered_rms(Filter::bandpass, 1000.0f, 1000.0f) == doctest::Approx(open).epsilon(0.02));
    CHECK(filtered_rms(Filter::bandpass, 100.0f, 1000.0f) < open * 0.15);
    CHECK(filtered_rms(Filter::bandpass, 10000.0f, 1000.0f) < open * 0.15);
    CHECK(filtered_rms(Filter::lowpass, 100.0f, 2000.0f) == doctest::Approx(open).epsilon(0.02));
    CHECK(filtered_rms(Filter::lowpass, 8000.0f, 1000.0f) < open * 0.05);
    CHECK(filtered_rms(Filter::highpass, 8000.0f, 500.0f) == doctest::Approx(open).epsilon(0.02));
    CHECK(filtered_rms(Filter::highpass, 100.0f, 2000.0f) < open * 0.05);
}

TEST_CASE("a filter with an invalid cutoff or resonance stays finite") {
    for (float value : {std::numeric_limits<float>::quiet_NaN(), -5.0f, 0.0f, 1e9f}) {
        SoundMixer mixer = loud_mixer();
        mixer.play(one(Tone{.wave = Waveform::noise,
                            .start_hz = 20000.0f,
                            .end_hz = 20000.0f,
                            .release = 0.1f,
                            .filter = kinetra::Filter::bandpass,
                            .cutoff_hz = value,
                            .resonance = value}));
        for (float sample : render(mixer, 0.15)) {
            CHECK(std::isfinite(sample));
            CHECK(std::abs(sample) <= 1.0f);
        }
    }
}

TEST_CASE("an effect sounds all of its max_tones tones") {
    SoundEffect effect{};
    effect.count = kinetra::max_tones;
    for (std::size_t i = 0; i < kinetra::max_tones; ++i)
        effect.tones[i] = Tone{.wave = Waveform::square,
                               .start_hz = 100.0f,
                               .end_hz = 100.0f,
                               .delay = 0.01f * float(i),
                               .attack = 0.001f,
                               .release = 0.001f,
                               .volume = 0.1f};
    SoundMixer mixer = loud_mixer();
    mixer.play(effect);
    const auto samples = render(mixer, 0.1);
    for (std::size_t i = 0; i < kinetra::max_tones; ++i)
        CHECK(std::abs(samples[std::size_t(0.01 * double(i) * rate) + 48]) > 0.05f);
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

TEST_CASE("UI sounds are on by default, as sound itself is (SMB-M87/Kinetra-Lab#946)") {
    constexpr kinetra::SoundSettings settings{};
    CHECK(settings.on);
    CHECK(settings.ui);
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

TEST_CASE("each voice adds its gain times its sample, rounded to float, to the mix (SMB-M87/Kinetra#497)") {
    const std::array<SoundEffect, 3> effects{
        one(Tone{
            .wave = Waveform::sine, .start_hz = 330.0f, .end_hz = 660.0f, .release = 0.2f, .volume = 0.6f}),
        one(Tone{.wave = Waveform::square,
                 .start_hz = 220.0f,
                 .attack = 0.02f,
                 .release = 0.15f,
                 .volume = 0.45f}),
        one(Tone{
            .wave = Waveform::saw, .start_hz = 517.0f, .end_hz = 301.0f, .hold = 0.05f, .volume = 0.7f})};
    const std::array<float, 3> gains{0.3f, 0.7f, 0.55f};
    const float master = 0.8f;
    std::array<std::vector<float>, 3> alone;
    for (std::size_t i = 0; i < effects.size(); ++i) {
        SoundMixer mixer = loud_mixer();
        mixer.play(effects[i]);
        alone[i] = render(mixer, 0.25);
    }
    SoundMixer mixer(rate);
    mixer.set_volume(master);
    for (std::size_t i = 0; i < effects.size(); ++i)
        mixer.play(effects[i], gains[i]);
    const auto mixed = render(mixer, 0.25);
    std::size_t differ = 0;
    for (std::size_t k = 0; k < mixed.size(); ++k) {
        double sum = 0.0;
        for (std::size_t i = 0; i < effects.size(); ++i) {
            const float voiced = gains[i] * alone[i][k];
            sum += voiced;
        }
        if (mixed[k] != float(std::clamp(sum * double(master), -1.0, 1.0)))
            ++differ;
    }
    CHECK(differ == 0);
}

TEST_CASE("a voice's gain outside [0, 1] plays as the nearest value in range, and a NaN gain as silence") {
    constexpr float nan = std::numeric_limits<float>::quiet_NaN();
    constexpr float inf = std::numeric_limits<float>::infinity();
    const SoundEffect tone = one(
        Tone{.wave = Waveform::sine, .start_hz = 440.0f, .end_hz = 880.0f, .hold = 0.05f, .volume = 0.9f});
    const auto played = [&](float gain) {
        SoundMixer mixer = loud_mixer();
        mixer.play(tone, gain);
        CHECK(mixer.playing() == 1);
        return render(mixer, 0.1);
    };
    const auto full = played(1.0f);
    CHECK(sounding(full).second > 0);
    CHECK(played(7.0f) == full);
    CHECK(played(inf) == full);
    const std::vector<float> silence(full.size(), 0.0f);
    for (float gain : {0.0f, -2.0f, -inf, nan})
        CHECK(played(gain) == silence);
}

TEST_CASE("the master volume scales the voices' sum before the mix clips it to [-1, 1]") {
    const SoundEffect tone =
        one(Tone{.wave = Waveform::square, .attack = 0.0f, .hold = 0.1f, .release = 0.0f, .volume = 1.0f});
    SoundMixer mixer(rate);
    mixer.set_volume(0.2f);
    for (int i = 0; i < 4; ++i)
        mixer.play(tone);
    float peak = 0.0f;
    for (float sample : render(mixer, 0.1))
        peak = std::max(peak, std::abs(sample));
    CHECK(peak == float(4.0 * double(0.2f)));
}

namespace {

using kinetra::HeldControls;
using kinetra::HeldTone;
using kinetra::HeldToneId;

constexpr HeldTone held_sine(float hz = 200.0f, float volume = 0.5f) {
    return {.wave = Waveform::sine, .controls = {.hz = hz, .volume = volume}};
}

float largest_step(const std::vector<float> &samples) {
    float largest = 0.0f, before = 0.0f;
    for (float sample : samples) {
        largest = std::max(largest, std::abs(sample - before));
        before = sample;
    }
    return largest;
}

float peak_of(const std::vector<float> &samples) {
    float peak = 0.0f;
    for (float sample : samples)
        peak = std::max(peak, std::abs(sample));
    return peak;
}

void append(std::vector<float> &all, const std::vector<float> &more) {
    all.insert(all.end(), more.begin(), more.end());
}

float smooth_step(float hz, float volume) {
    return volume * (2.0f * 3.1416f * hz / float(rate) + 1.0f / (kinetra::held_glide_seconds * float(rate)));
}

}

TEST_CASE("a held tone sounds until it is released, longer than any effect, then ends in exact silence") {
    SoundMixer mixer = loud_mixer();
    const HeldToneId id = mixer.hold(held_sine());
    REQUIRE(id != HeldToneId::none);
    render(mixer, double(kinetra::max_sound_seconds) + 1.0);
    CHECK(peak_of(render(mixer, 0.1)) == doctest::Approx(0.5).epsilon(0.001));
    CHECK(mixer.holding() == 1);
    mixer.release(id);
    CHECK(mixer.holding() == 0);
    const auto tail = render(mixer, 0.1);
    CHECK(sounding(tail).second > 0);
    CHECK(sounding(tail).second <= std::size_t(kinetra::held_glide_seconds * float(rate)));
}

TEST_CASE("a held tone starts, changes and stops without a click") {
    for (const auto filter : {kinetra::Filter::none, kinetra::Filter::lowpass})
        for (const bool stops_all : {false, true}) {
            CAPTURE(int(filter));
            CAPTURE(stops_all);
            SoundMixer mixer = loud_mixer();
            HeldTone tone = held_sine(200.0f, 0.8f);
            tone.filter = filter;
            const HeldToneId id = mixer.hold(tone);
            std::vector<float> all = render(mixer, 0.1053);
            mixer.change(id, {.hz = 50.0f, .volume = 0.1f, .cutoff_hz = 300.0f});
            append(all, render(mixer, 0.0031));
            mixer.change(id, {.hz = 300.0f, .volume = 0.8f, .cutoff_hz = 5000.0f});
            append(all, render(mixer, 0.0517));
            mixer.set_volume(0.2f);
            append(all, render(mixer, 0.0513));
            mixer.set_on(false);
            append(all, render(mixer, 0.0511));
            mixer.set_on(true);
            mixer.set_volume(1.0f);
            append(all, render(mixer, 0.0519));
            if (stops_all)
                mixer.stop();
            else
                mixer.release(id);
            append(all, render(mixer, 0.05));
            CHECK(peak_of(all) > 0.7f);
            CHECK(largest_step(all) < 1.3f * smooth_step(300.0f, 0.8f));
            CHECK(all.back() == 0.0f);
        }
}

TEST_CASE("a held tone follows its pitch, volume and filter while it plays") {
    SoundMixer mixer = loud_mixer();
    const HeldToneId id = mixer.hold(held_sine(200.0f, 0.2f));
    render(mixer, 0.1);
    mixer.change(id, {.hz = 800.0f, .volume = 0.6f});
    render(mixer, 0.1);
    const auto changed = render(mixer, 1.0);
    CHECK(zero_crossings(changed, 0, changed.size()) == doctest::Approx(1600).epsilon(0.01));
    CHECK(peak_of(changed) == doctest::Approx(0.6).epsilon(0.001));

    HeldTone dull = held_sine(4000.0f);
    dull.filter = kinetra::Filter::lowpass;
    dull.controls.cutoff_hz = 200.0f;
    SoundMixer filtered = loud_mixer();
    const HeldToneId through = filtered.hold(dull);
    render(filtered, 0.1);
    const float before = peak_of(render(filtered, 0.1));
    dull.controls.cutoff_hz = 20000.0f;
    filtered.change(through, dull.controls);
    render(filtered, 0.1);
    CHECK(before < 0.01f);
    CHECK(peak_of(render(filtered, 0.1)) > 0.45f);
}

TEST_CASE("effects never take a held tone's place, nor a held tone an effect's") {
    SoundMixer mixer = loud_mixer();
    const SoundEffect silent = one(Tone{.hold = 1.0f, .volume = 0.0f});
    for (std::size_t i = 0; i < SoundMixer::max_voices; ++i)
        mixer.play(silent);
    const HeldToneId id = mixer.hold(held_sine());
    CHECK(mixer.playing() == SoundMixer::max_voices);
    for (std::size_t i = 0; i < 3 * SoundMixer::max_voices; ++i)
        mixer.play(silent);
    CHECK(mixer.holding() == 1);
    SoundMixer alone = loud_mixer();
    alone.hold(held_sine());
    CHECK(render(mixer, 0.2) == render(alone, 0.2));
    mixer.release(id);
    CHECK(mixer.holding() == 0);
}

TEST_CASE("held tones beyond the limit are refused, and a released one makes room at once") {
    SoundMixer mixer = loud_mixer();
    std::vector<HeldToneId> ids;
    for (std::size_t i = 0; i < kinetra::max_held_tones; ++i)
        ids.push_back(mixer.hold(held_sine()));
    render(mixer, 0.05);
    CHECK(mixer.hold(held_sine()) == HeldToneId::none);
    for (int round = 0; round < 5; ++round) {
        for (HeldToneId &id : ids) {
            mixer.release(id);
            id = mixer.hold(held_sine());
            CHECK(id != HeldToneId::none);
        }
        render(mixer, 0.001);
        CHECK(mixer.holding() == kinetra::max_held_tones);
    }
}

TEST_CASE("an id of a released tone, and none, change and release nothing") {
    SoundMixer mixer = loud_mixer();
    const HeldToneId gone = mixer.hold(held_sine());
    mixer.release(gone);
    const HeldToneId id = mixer.hold(held_sine());
    CHECK(id != gone);
    for (HeldToneId stale : {gone, HeldToneId::none}) {
        mixer.change(stale, {.hz = 5000.0f, .volume = 1.0f});
        mixer.release(stale);
    }
    CHECK(mixer.holding() == 1);
    SoundMixer untouched = loud_mixer();
    untouched.hold(held_sine());
    CHECK(render(mixer, 0.1) == render(untouched, 0.1));
}

TEST_CASE("a held tone is silent while muted and comes back when sound goes on") {
    SoundMixer mixer = loud_mixer();
    SUBCASE("muted by the switch") {
        mixer.set_on(false);
    }
    SUBCASE("muted by volume 0") {
        mixer.set_volume(0.0f);
    }
    const HeldToneId id = mixer.hold(held_sine());
    mixer.change(id, held_sine(300.0f, 1.0f).controls);
    CHECK(peak_of(render(mixer, 0.2)) == 0.0f);
    CHECK(mixer.holding() == 1);
    mixer.apply({.on = true, .volume = 0.5f});
    render(mixer, 0.05);
    CHECK(peak_of(render(mixer, 0.1)) == doctest::Approx(0.5).epsilon(0.001));
    mixer.set_on(false);
    render(mixer, double(kinetra::held_glide_seconds) + 0.001);
    CHECK(peak_of(render(mixer, 0.2)) == 0.0f);
}

TEST_CASE("held tones give the same samples in pieces as in one piece, noise included") {
    const auto run = [](std::size_t piece) {
        SoundMixer mixer = loud_mixer();
        mixer.hold({.wave = Waveform::noise,
                    .filter = kinetra::Filter::bandpass,
                    .controls = {.hz = 9000.0f, .cutoff_hz = 700.0f}});
        mixer.play(kinetra::sounds::hit());
        std::vector<float> out(rate / 2);
        for (std::size_t at = 0; at < out.size(); at += piece)
            mixer.mix(std::span<float>(out).subspan(at, std::min(piece, out.size() - at)));
        return out;
    };
    const auto whole = run(rate);
    CHECK(sounding(whole).second == whole.size());
    CHECK(run(512) == whole);
    CHECK(run(333) == whole);
}

TEST_CASE("invalid controls keep a held tone finite and in range, and NaN volume is silence") {
    constexpr float nan = std::numeric_limits<float>::quiet_NaN();
    constexpr float inf = std::numeric_limits<float>::infinity();
    for (const auto filter : {kinetra::Filter::none, kinetra::Filter::lowpass, kinetra::Filter::bandpass,
                              kinetra::Filter::highpass}) {
        SoundMixer mixer = loud_mixer();
        const HeldToneId id = mixer.hold(
            {.wave = Waveform::square, .duty = nan, .filter = filter, .controls = {nan, inf, nan, nan}});
        std::vector<float> all = render(mixer, 0.05);
        for (float value : {inf, -inf, 0.0f, -5.0f, 1e9f}) {
            mixer.change(id, {value, 1.0f, value, value});
            append(all, render(mixer, 0.03));
        }
        for (float sample : all) {
            REQUIRE(std::isfinite(sample));
            REQUIRE(std::abs(sample) <= 1.0f);
        }
        mixer.change(id, {.volume = nan});
        render(mixer, 0.03);
        CHECK(peak_of(render(mixer, 0.05)) == 0.0f);
    }
}

namespace {

HeldTone held_level(float volume) {
    return {.wave = Waveform::square, .duty = 0.95f, .controls = {.hz = 20.0f, .volume = volume}};
}

void check_line(const std::vector<float> &samples, double from, double to, std::size_t glide) {
    REQUIRE(samples.size() >= glide);
    for (std::size_t i = 0; i < samples.size(); ++i) {
        CAPTURE(i);
        const double along = std::min(1.0, double(i) / double(glide));
        REQUIRE(samples[i] == doctest::Approx(from + (to - from) * along).epsilon(0.0001));
    }
}

std::vector<float> render_samples(SoundMixer &mixer, std::size_t count) {
    std::vector<float> out(count);
    mixer.mix(out);
    return out;
}

constexpr std::size_t glide_length = 960;

}

TEST_CASE("a held tone moves to each new level in a straight line of held_glide_seconds") {
    for (const int sample_rate : {8000, 44100, 48000, 192000}) {
        CAPTURE(sample_rate);
        const auto glide = std::size_t(std::lround(double(kinetra::held_glide_seconds) * sample_rate));
        SoundMixer mixer(sample_rate);
        mixer.set_volume(0.5f);
        const HeldToneId id = mixer.hold(held_level(0.8f));
        check_line(render_samples(mixer, glide + 10), 0.0, 0.4, glide);
        mixer.change(id, held_level(0.2f).controls);
        check_line(render_samples(mixer, glide + 10), 0.4, 0.1, glide);
    }
    SoundMixer mixer = loud_mixer();
    const HeldToneId id = mixer.hold(held_level(0.8f));
    render_samples(mixer, glide_length / 2);
    mixer.release(id);
    check_line(render_samples(mixer, glide_length + 10), 0.4, 0.0, glide_length);
}

TEST_CASE("a held tone arrives in time while the same controls and settings are set again every frame") {
    SoundMixer mixer = loud_mixer();
    const HeldToneId id = mixer.hold(held_level(0.1f));
    render_samples(mixer, glide_length);
    std::vector<float> all;
    for (std::size_t frame = 0; frame < 10; ++frame) {
        mixer.change(id, held_level(0.9f).controls);
        mixer.apply({.on = true, .volume = 1.0f});
        append(all, render_samples(mixer, 100));
    }
    check_line(all, 0.1, 0.9, glide_length);
}

TEST_CASE("a pitch and filter changed while muted are the ones heard when sound goes on") {
    HeldTone tone{.wave = Waveform::sine,
                  .filter = kinetra::Filter::lowpass,
                  .controls = {.hz = 4000.0f, .volume = 0.2f, .cutoff_hz = 200.0f}};
    SoundMixer mixer = loud_mixer();
    const HeldToneId id = mixer.hold(tone);
    render(mixer, 0.05);
    mixer.set_on(false);
    render(mixer, 0.05);
    mixer.change(id, {.hz = 500.0f, .volume = 0.6f, .cutoff_hz = 20000.0f});
    CHECK(peak_of(render(mixer, 0.05)) == 0.0f);
    mixer.set_on(true);
    render(mixer, 0.05);
    const auto heard = render(mixer, 1.0);
    CHECK(zero_crossings(heard, 0, heard.size()) == doctest::Approx(1000).epsilon(0.01));
    CHECK(peak_of(heard) == doctest::Approx(0.6).epsilon(0.01));
}

TEST_CASE("a held tone changed while it is silent starts at its new pitch and filter, without a sweep") {
    HeldTone before{.wave = Waveform::sine,
                    .filter = kinetra::Filter::lowpass,
                    .controls = {.hz = 4000.0f, .volume = 0.2f, .cutoff_hz = 9000.0f, .resonance = 5.0f}};
    HeldTone after = before;
    after.controls = {.hz = 200.0f, .volume = 0.6f, .cutoff_hz = 500.0f, .resonance = 0.707f};
    for (const bool on : {false, true}) {
        CAPTURE(on);
        SoundMixer fresh = loud_mixer();
        fresh.hold(after);
        SoundMixer changed = loud_mixer();
        changed.set_on(on);
        const HeldToneId id = changed.hold(before);
        changed.change(id, after.controls);
        changed.set_on(true);
        CHECK(render(changed, 0.1) == render(fresh, 0.1));
    }
}

TEST_CASE("a released held tone keeps fading and never returns, whatever the settings do") {
    SoundMixer mixer = loud_mixer();
    mixer.set_volume(0.5f);
    const HeldToneId id = mixer.hold(held_level(0.8f));
    render_samples(mixer, glide_length);
    SUBCASE("louder during the fade") {
        mixer.release(id);
        mixer.set_volume(1.0f);
        mixer.change(id, held_level(1.0f).controls);
        check_line(render_samples(mixer, glide_length + 200), 0.4, 0.0, glide_length);
    }
    SUBCASE("muted, then released, then on again") {
        mixer.set_on(false);
        render_samples(mixer, 300);
        mixer.release(id);
        mixer.set_on(true);
        const auto tail = render_samples(mixer, 2 * glide_length);
        CHECK(std::is_sorted(tail.rbegin(), tail.rend()));
        CHECK(sounding(tail).second <= glide_length);
    }
    SUBCASE("released while silent") {
        mixer.set_on(false);
        render_samples(mixer, glide_length);
        mixer.release(id);
        mixer.set_on(true);
        CHECK(peak_of(render_samples(mixer, 2 * glide_length)) == 0.0f);
    }
    CHECK(mixer.holding() == 0);
}

TEST_CASE("a held tone that replaces another crosses over without a dip or a peak") {
    SoundMixer mixer = loud_mixer();
    const HeldToneId id = mixer.hold(held_level(0.6f));
    render_samples(mixer, glide_length);
    mixer.release(id);
    mixer.hold(held_level(0.6f));
    for (float sample : render_samples(mixer, glide_length))
        REQUIRE(sample == doctest::Approx(0.6f).epsilon(0.0001));
}

TEST_CASE("eight held tones that are all replaced every frame at 60 per second never click") {
    constexpr std::size_t frame = rate / 60;
    constexpr float volume = 1.0f / float(kinetra::max_held_tones);
    SoundMixer mixer = loud_mixer();
    std::array<HeldToneId, kinetra::max_held_tones> ids{};
    std::vector<float> all;
    for (int round = 0; round < 6; ++round) {
        for (HeldToneId &id : ids) {
            mixer.release(id);
            id = mixer.hold(held_level(volume));
            REQUIRE(id != HeldToneId::none);
        }
        append(all, render_samples(mixer, frame));
    }
    CHECK(largest_step(all) < 3.0f / float(glide_length));
}

TEST_CASE("tones replaced far faster than they fade never click, and leave exact silence") {
    constexpr float volume = 1.0f / float(kinetra::max_held_tones);
    SoundMixer mixer = loud_mixer();
    std::array<HeldToneId, kinetra::max_held_tones> ids{};
    for (HeldToneId &id : ids)
        id = mixer.hold(held_level(volume));
    std::vector<float> all = render_samples(mixer, glide_length);
    for (int round = 0; round < 200; ++round) {
        for (HeldToneId &id : ids) {
            mixer.release(id);
            id = mixer.hold(held_level(volume));
        }
        append(all, render_samples(mixer, 48));
    }
    mixer.stop();
    append(all, render_samples(mixer, glide_length + 1));
    CHECK(largest_step(all) < 3.0f / float(glide_length));
    CHECK(peak_of(render_samples(mixer, glide_length)) == 0.0f);
}

TEST_CASE("a refused held tone changes nothing for the eight that sound") {
    const auto run = [](bool one_too_many) {
        SoundMixer mixer = loud_mixer();
        for (std::size_t i = 0; i < kinetra::max_held_tones; ++i)
            mixer.hold({.wave = Waveform::noise, .controls = {.hz = 3000.0f, .volume = 0.1f}});
        std::vector<float> all = render(mixer, 0.03);
        if (one_too_many)
            CHECK(mixer.hold(held_sine()) == HeldToneId::none);
        append(all, render(mixer, 0.1));
        return all;
    };
    CHECK(run(true) == run(false));
}

TEST_CASE("held tones and effects add up, and the sum is clipped to [-1, 1]") {
    SoundMixer mixer = loud_mixer();
    mixer.set_volume(0.5f);
    mixer.hold(held_level(0.4f));
    mixer.hold(held_level(0.6f));
    render_samples(mixer, glide_length);
    const Tone level{
        .start_hz = 20.0f, .end_hz = 20.0f, .attack = 0.0f, .hold = 0.02f, .release = 0.0f, .volume = 0.4f};
    mixer.play(one(level), 0.5f);
    for (float sample : render_samples(mixer, glide_length))
        REQUIRE(sample == doctest::Approx(0.6f));
    for (std::size_t i = 0; i < 4; ++i)
        mixer.play(
            one(Tone{.start_hz = 20.0f, .end_hz = 20.0f, .attack = 0.0f, .hold = 0.005f, .volume = 1.0f}));
    CHECK(peak_of(render_samples(mixer, 200)) == 1.0f);
}

TEST_CASE("stop() ends the effects at once and lets the held tones fade") {
    SoundMixer mixer = loud_mixer();
    const HeldToneId id = mixer.hold(held_level(0.4f));
    render_samples(mixer, glide_length);
    mixer.play(one(Tone{.start_hz = 20.0f, .end_hz = 20.0f, .attack = 0.0f, .hold = 1.0f, .volume = 0.5f}));
    mixer.stop();
    CHECK(mixer.playing() == 0);
    CHECK(mixer.holding() == 0);
    mixer.change(id, held_level(1.0f).controls);
    check_line(render_samples(mixer, glide_length + 10), 0.4, 0.0, glide_length);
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

namespace {

namespace ui_sounds = kinetra::sounds::ui;

struct NamedEffect {
    const char *name;
    SoundEffect effect;
};

std::vector<NamedEffect> ui_effects() {
    return {{"ui_click", ui_sounds::click()},
            {"ui_hover", ui_sounds::hover()},
            {"ui_start", ui_sounds::start()},
            {"ui_error", ui_sounds::error()}};
}

std::vector<float> render_effect(const SoundEffect &effect) {
    SoundMixer mixer = loud_mixer();
    mixer.play(effect);
    std::vector<float> out;
    std::vector<float> block(480);
    while (mixer.playing() > 0 && out.size() < std::size_t(2 * rate)) {
        mixer.mix(block);
        out.insert(out.end(), block.begin(), block.end());
    }
    return out;
}

void put_le(std::vector<std::uint8_t> &bytes, std::uint32_t value, int size) {
    for (int i = 0; i < size; ++i)
        bytes.push_back(std::uint8_t((value >> (8 * i)) & 0xFFu));
}

std::vector<std::uint8_t> wav_bytes(const std::vector<float> &samples, int sample_rate) {
    const auto data_size = std::uint32_t(samples.size() * 2);
    std::vector<std::uint8_t> bytes;
    const auto tag = [&bytes](const char *text) { bytes.insert(bytes.end(), text, text + 4); };
    tag("RIFF");
    put_le(bytes, 36 + data_size, 4);
    tag("WAVE");
    tag("fmt ");
    put_le(bytes, 16, 4);
    put_le(bytes, 1, 2);
    put_le(bytes, 1, 2);
    put_le(bytes, std::uint32_t(sample_rate), 4);
    put_le(bytes, std::uint32_t(sample_rate) * 2, 4);
    put_le(bytes, 2, 2);
    put_le(bytes, 16, 2);
    tag("data");
    put_le(bytes, data_size, 4);
    for (float sample : samples) {
        const auto value = std::int16_t(std::lround(double(std::clamp(sample, -1.0f, 1.0f)) * 32767.0));
        put_le(bytes, std::uint32_t(std::uint16_t(value)), 2);
    }
    return bytes;
}

bool same_tone(const Tone &a, const Tone &b) {
    return a.wave == b.wave && a.start_hz == b.start_hz && a.end_hz == b.end_hz && a.delay == b.delay &&
           a.attack == b.attack && a.hold == b.hold && a.release == b.release && a.volume == b.volume &&
           a.duty == b.duty && a.decay == b.decay && a.filter == b.filter && a.cutoff_hz == b.cutoff_hz &&
           a.resonance == b.resonance;
}

}

TEST_CASE("each UI sound stays within the tone limits and is not the palette's click") {
    const Tone click = kinetra::sounds::click().tones[0];
    for (const auto &[name, effect] : ui_effects()) {
        CAPTURE(name);
        REQUIRE(effect.count >= 1);
        REQUIRE(effect.count <= kinetra::max_tones);
        for (std::size_t i = 0; i < effect.count; ++i) {
            const Tone &tone = effect.tones[i];
            CHECK_FALSE(same_tone(tone, click));
            for (float time : {tone.delay, tone.attack, tone.hold, tone.release}) {
                CHECK(time >= 0.0f);
                CHECK(time <= kinetra::max_sound_seconds);
            }
            CHECK(tone.attack > 0.0f);
            CHECK(tone.release > 0.0f);
            CHECK(tone.volume > 0.0f);
            CHECK(tone.volume <= 1.0f);
            for (float hz : {tone.start_hz, tone.end_hz}) {
                CHECK(hz >= kinetra::min_tone_hz);
                CHECK(hz <= 0.45f * float(rate));
            }
        }
    }
}

TEST_CASE("each UI sound ends within half a second, is audible and peaks at 0.5 at most") {
    for (const auto &[name, effect] : ui_effects()) {
        CAPTURE(name);
        const auto samples = render_effect(effect);
        CHECK(samples.size() <= std::size_t(rate / 2) + 480);
        CHECK(sounding(samples).second <= std::size_t(rate / 2));
        float peak = 0.0f;
        for (float sample : samples)
            peak = std::max(peak, std::abs(sample));
        CHECK(peak > 0.05f);
        CHECK(peak <= 0.5f);
    }
}

TEST_CASE("the UI hover is quieter and shorter than the UI click") {
    {
        const SoundEffect click = ui_sounds::click();
        const SoundEffect hover = ui_sounds::hover();
        const auto click_samples = render_effect(click);
        const auto hover_samples = render_effect(hover);
        float click_peak = 0.0f, hover_peak = 0.0f;
        for (float sample : click_samples)
            click_peak = std::max(click_peak, std::abs(sample));
        for (float sample : hover_samples)
            hover_peak = std::max(hover_peak, std::abs(sample));
        CHECK(hover_peak < click_peak);
        CHECK(sounding(hover_samples).second <= sounding(click_samples).second);
    }
}

TEST_CASE("each UI sound renders the same samples and the same WAV twice") {
    for (const auto &[name, effect] : ui_effects()) {
        CAPTURE(name);
        const auto first = render_effect(effect);
        const auto second = render_effect(effect);
        CHECK(first == second);
        CHECK(wav_bytes(first, rate) == wav_bytes(second, rate));
    }
}

TEST_CASE("the UI sounds are written as WAV files when KINETRA_SOUND_WAV_DIR is set") {
    const char *dir = std::getenv("KINETRA_SOUND_WAV_DIR");
    if (dir == nullptr || *dir == '\0')
        return;
    auto effects = ui_effects();
    effects.push_back({"reference_click", kinetra::sounds::click()});
    for (const auto &[name, effect] : effects) {
        const auto bytes = wav_bytes(render_effect(effect), rate);
        std::ofstream file(std::string(dir) + "/" + name + ".wav", std::ios::binary);
        file.write(reinterpret_cast<const char *>(bytes.data()), std::streamsize(bytes.size()));
        CHECK(file.good());
    }
}

namespace {

std::uint32_t read_le(const std::vector<std::uint8_t> &bytes, std::size_t at, int size) {
    std::uint32_t value = 0;
    for (int i = 0; i < size; ++i)
        value |= std::uint32_t(bytes[at + std::size_t(i)]) << (8 * i);
    return value;
}

}

TEST_CASE("every UI sound is heard within 5 ms of play(), as feedback to an action") {
    for (const auto &[name, effect] : ui_effects()) {
        CAPTURE(name);
        const auto samples = render_effect(effect);
        const auto [first, last] = sounding(samples);
        REQUIRE(last > first);
        CHECK(first < std::size_t(rate / 200));
    }
}

TEST_CASE("the four UI sounds are four different sounds") {
    const auto effects = ui_effects();
    for (std::size_t a = 0; a < effects.size(); ++a)
        for (std::size_t b = a + 1; b < effects.size(); ++b) {
            CAPTURE(effects[a].name);
            CAPTURE(effects[b].name);
            CHECK(render_effect(effects[a].effect) != render_effect(effects[b].effect));
        }
}

TEST_CASE("a WAV's header gives the sizes and format a player reads, and its samples decode back") {
    const auto samples = render_effect(ui_sounds::click());
    const auto bytes = wav_bytes(samples, rate);
    const auto n = std::uint32_t(samples.size());
    REQUIRE(bytes.size() == 44 + 2 * std::size_t(n));
    CHECK(read_le(bytes, 4, 4) == 36 + 2 * n);
    CHECK(read_le(bytes, 16, 4) == 16);
    CHECK(read_le(bytes, 20, 2) == 1);
    CHECK(read_le(bytes, 22, 2) == 1);
    CHECK(read_le(bytes, 24, 4) == 48000);
    CHECK(read_le(bytes, 28, 4) == 48000 * 2);
    CHECK(read_le(bytes, 32, 2) == 2);
    CHECK(read_le(bytes, 34, 2) == 16);
    CHECK(read_le(bytes, 40, 4) == 2 * n);
    for (std::size_t i = 0; i < samples.size(); ++i) {
        const auto value = std::int16_t(std::uint16_t(read_le(bytes, 44 + 2 * i, 2)));
        REQUIRE(std::abs(double(value) / 32767.0 - double(samples[i])) <= 0.5 / 32767.0 + 1e-7);
    }
}

TEST_CASE("a WAV clamps samples outside [-1, 1] to full scale instead of wrapping around") {
    const auto bytes = wav_bytes({2.0f, -2.0f}, rate);
    CHECK(std::int16_t(std::uint16_t(read_le(bytes, 44, 2))) == 32767);
    CHECK(std::int16_t(std::uint16_t(read_le(bytes, 46, 2))) == -32767);
}

namespace {

std::vector<float> render_tone(const Tone &tone, double seconds, int sample_rate = rate) {
    SoundMixer mixer(sample_rate);
    mixer.set_volume(1.0f);
    mixer.play(one(tone));
    std::vector<float> out(std::size_t(seconds * sample_rate));
    mixer.mix(out);
    return out;
}

Tone held_sine(float hz, kinetra::Filter filter, float cutoff, float resonance, float volume = 0.1f) {
    return Tone{.wave = Waveform::sine,
                .start_hz = hz,
                .end_hz = hz,
                .attack = 0.001f,
                .hold = 0.5f,
                .release = 0.001f,
                .volume = volume,
                .filter = filter,
                .cutoff_hz = cutoff,
                .resonance = resonance};
}

double settled_rms(const std::vector<float> &samples, int sample_rate = rate) {
    const auto from = std::size_t(0.25 * sample_rate), to = std::size_t(0.45 * sample_rate);
    double sum = 0.0;
    for (std::size_t i = from; i < to; ++i)
        sum += double(samples[i]) * double(samples[i]);
    return std::sqrt(sum / double(to - from));
}

}

TEST_CASE("an exponential release starts at the held volume, never rises, and ends with a linear one") {
    Tone tone{.wave = Waveform::square,
              .start_hz = 100.0f,
              .end_hz = 100.0f,
              .attack = 0.001f,
              .hold = 0.05f,
              .release = 0.1f,
              .volume = 0.6f,
              .decay = kinetra::Decay::exponential};
    const auto samples = render_tone(tone, 0.2);
    const auto release_start = std::size_t(0.051 * rate);
    CHECK(std::abs(samples[release_start - 1]) == doctest::Approx(0.6).epsilon(1e-6));
    CHECK(std::abs(samples[release_start]) == doctest::Approx(0.6).epsilon(1e-6));
    for (std::size_t i = release_start + 1; i < samples.size(); ++i)
        REQUIRE(std::abs(samples[i]) <= std::abs(samples[i - 1]));
    tone.decay = kinetra::Decay::linear;
    CHECK(sounding(samples) == sounding(render_tone(tone, 0.2)));
}

TEST_CASE("a bandpass keeps its centre at unit gain at any resonance, and a higher one narrows the band") {
    using kinetra::Filter;
    const double open = 0.1 / std::sqrt(2.0);
    double previous_off_centre = open;
    for (float q : {0.707f, 5.0f, 20.0f}) {
        CAPTURE(q);
        CHECK(settled_rms(render_tone(held_sine(1000.0f, Filter::bandpass, 1000.0f, q), 0.5)) ==
              doctest::Approx(open).epsilon(0.02));
        const double off_centre =
            settled_rms(render_tone(held_sine(1500.0f, Filter::bandpass, 1000.0f, q), 0.5));
        CHECK(off_centre < previous_off_centre);
        previous_off_centre = off_centre;
    }
    CHECK(previous_off_centre < open * 0.1);
}

TEST_CASE(
    "a resonant lowpass rings at its cutoff by its resonance, and at 0.707 both slopes are 3 dB down there") {
    using kinetra::Filter;
    const double open = 0.1 / std::sqrt(2.0);
    CHECK(settled_rms(render_tone(held_sine(2000.0f, Filter::lowpass, 2000.0f, 4.0f), 0.5)) ==
          doctest::Approx(4.0 * open).epsilon(0.02));
    CHECK(settled_rms(render_tone(held_sine(2000.0f, Filter::lowpass, 2000.0f, 0.707f), 0.5)) ==
          doctest::Approx(0.707 * open).epsilon(0.02));
    CHECK(settled_rms(render_tone(held_sine(2000.0f, Filter::highpass, 2000.0f, 0.707f), 0.5)) ==
          doctest::Approx(0.707 * open).epsilon(0.02));
}

TEST_CASE("a resonance or cutoff outside its range sounds as the nearest value in range") {
    using kinetra::Filter;
    const auto noise = [](float cutoff, float resonance) {
        return render_tone(Tone{.wave = Waveform::noise,
                                .start_hz = 20000.0f,
                                .end_hz = 20000.0f,
                                .release = 0.05f,
                                .filter = Filter::bandpass,
                                .cutoff_hz = cutoff,
                                .resonance = resonance},
                           0.06);
    };
    CHECK(noise(1000.0f, 100.0f) == noise(1000.0f, 40.0f));
    CHECK(noise(1000.0f, 0.01f) == noise(1000.0f, 0.5f));
    CHECK(noise(1e6f, 2.0f) == noise(0.45f * float(rate), 2.0f));
    CHECK(noise(1.0f, 2.0f) == noise(kinetra::min_tone_hz, 2.0f));
}

TEST_CASE("a tone without a filter ignores its cutoff and resonance") {
    const Tone plain{.wave = Waveform::saw, .start_hz = 300.0f, .end_hz = 900.0f, .release = 0.05f};
    Tone tuned = plain;
    tuned.cutoff_hz = 60.0f;
    tuned.resonance = 30.0f;
    CHECK(render_tone(tuned, 0.06) == render_tone(plain, 0.06));
}

TEST_CASE("the filter and the exponential release keep their response at another sample rate") {
    using kinetra::Filter;
    constexpr int low = 16000;
    const double open = 0.1 / std::sqrt(2.0);
    CHECK(settled_rms(render_tone(held_sine(1000.0f, Filter::bandpass, 1000.0f, 5.0f), 0.5, low), low) ==
          doctest::Approx(open).epsilon(0.02));
    CHECK(settled_rms(render_tone(held_sine(4000.0f, Filter::lowpass, 1000.0f, 0.707f), 0.5, low), low) <
          open * 0.1);
    const auto samples = render_tone(Tone{.wave = Waveform::square,
                                          .start_hz = 100.0f,
                                          .end_hz = 100.0f,
                                          .attack = 0.001f,
                                          .release = 0.3f,
                                          .volume = 0.8f,
                                          .decay = kinetra::Decay::exponential},
                                     0.4, low);
    CHECK(std::abs(samples[std::size_t(0.101 * low)]) ==
          doctest::Approx(0.8 * (0.1 - 0.001) / 0.999).epsilon(0.01));
}

TEST_CASE("a filtered tone with an exponential release plays the same twice and the same in pieces") {
    const Tone tone{.wave = Waveform::square,
                    .start_hz = 400.0f,
                    .end_hz = 150.0f,
                    .attack = 0.002f,
                    .release = 0.08f,
                    .volume = 0.5f,
                    .decay = kinetra::Decay::exponential,
                    .filter = kinetra::Filter::lowpass,
                    .cutoff_hz = 800.0f,
                    .resonance = 8.0f};
    const auto run = [&tone](std::size_t piece) {
        SoundMixer mixer = loud_mixer();
        std::vector<float> first(std::size_t(0.1 * rate)), second(first.size());
        mixer.play(one(tone));
        for (std::size_t at = 0; at < first.size(); at += piece)
            mixer.mix(std::span<float>(first).subspan(at, std::min(piece, first.size() - at)));
        REQUIRE(mixer.playing() == 0);
        mixer.play(one(tone));
        mixer.mix(second);
        CHECK(second == first);
        return first;
    };
    const auto whole = run(std::size_t(0.1 * rate));
    CHECK(run(1) == whole);
    CHECK(run(333) == whole);
}
