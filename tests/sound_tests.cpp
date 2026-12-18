// Window-free tests for kinetra::SoundMixer and the palette (include/kinetra/runtime/sound.h):
// timing, envelope, pitch, volume, voices, determinism and invalid input, with no device.

#include <kinetra/runtime/sound.h>

#include <doctest/doctest.h>

#include <algorithm>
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

TEST_CASE("an exponential release falls fast, then slowly, and ends in exact silence") {
    SoundMixer mixer = loud_mixer();
    // A square at 100 Hz: |sample| is the envelope times the volume.
    mixer.play(one(Tone{.wave = Waveform::square,
                        .start_hz = 100.0f,
                        .end_hz = 100.0f,
                        .attack = 0.001f,
                        .release = 0.3f,
                        .volume = 0.8f,
                        .decay = kinetra::Decay::exponential}));
    const auto samples = render(mixer, 0.4);
    const auto at = [&](double seconds) { return double(std::abs(samples[std::size_t(seconds * rate)])); };
    // -60 dB over 0.3 s: -20 dB after 0.1 s and -40 dB after 0.2 s, less the small offset that
    // lands the end on zero.
    const double start = 0.001;
    CHECK(at(start + 0.1) == doctest::Approx(0.8 * (0.1 - 0.001) / 0.999).epsilon(0.01));
    CHECK(at(start + 0.2) == doctest::Approx(0.8 * (0.01 - 0.001) / 0.999).epsilon(0.02));
    // A linear release would still be at two thirds of the volume after a third of it.
    CHECK(at(start + 0.1) < 0.8 / 3.0);
    CHECK(sounding(samples).second <= std::size_t((0.301) * rate));
    CHECK(mixer.playing() == 0);
    for (float sample : samples)
        CHECK(std::abs(sample) <= 0.8f);
}

namespace {

/// Root mean square of a held sine at `hz` through `filter`, after the filter settles.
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

} // namespace

TEST_CASE("a filter passes what its kind keeps and cuts the rest") {
    using kinetra::Filter;
    const double open = 0.5 / std::sqrt(2.0); // the RMS of an unfiltered sine at volume 0.5
    CHECK(filtered_rms(Filter::none, 2000.0f, 200.0f) == doctest::Approx(open).epsilon(0.01));
    // A bandpass keeps its centre at unit gain and cuts a decade away by about 20 dB or more.
    CHECK(filtered_rms(Filter::bandpass, 1000.0f, 1000.0f) == doctest::Approx(open).epsilon(0.02));
    CHECK(filtered_rms(Filter::bandpass, 100.0f, 1000.0f) < open * 0.15);
    CHECK(filtered_rms(Filter::bandpass, 10000.0f, 1000.0f) < open * 0.15);
    // A lowpass keeps what is far below its cutoff and cuts what is far above it (12 dB an octave).
    CHECK(filtered_rms(Filter::lowpass, 100.0f, 2000.0f) == doctest::Approx(open).epsilon(0.02));
    CHECK(filtered_rms(Filter::lowpass, 8000.0f, 1000.0f) < open * 0.05);
    // A highpass the other way round.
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

namespace {

namespace sets = kinetra::sounds::ui_sets;

struct NamedEffect {
    const char *name;
    SoundEffect effect;
};

/// The candidate UI sets of SMB-M87/Kinetra#421, in the order the listening page shows them.
std::vector<NamedEffect> ui_set_effects() {
    return {{"wood_click", sets::wood::click()},   {"wood_hover", sets::wood::hover()},
            {"wood_start", sets::wood::start()},   {"wood_error", sets::wood::error()},
            {"glass_click", sets::glass::click()}, {"glass_hover", sets::glass::hover()},
            {"glass_start", sets::glass::start()}, {"glass_error", sets::glass::error()},
            {"felt_click", sets::felt::click()},   {"felt_hover", sets::felt::hover()},
            {"felt_start", sets::felt::start()},   {"felt_error", sets::felt::error()}};
}

/// Every sample of `effect` at full volume on a fresh mixer, until its last tone ends.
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

/// A mono 16-bit PCM WAV file of `samples` (each in [-1, 1]) at `sample_rate`.
std::vector<std::uint8_t> wav_bytes(const std::vector<float> &samples, int sample_rate) {
    const auto data_size = std::uint32_t(samples.size() * 2);
    std::vector<std::uint8_t> bytes;
    const auto tag = [&bytes](const char *text) { bytes.insert(bytes.end(), text, text + 4); };
    tag("RIFF");
    put_le(bytes, 36 + data_size, 4);
    tag("WAVE");
    tag("fmt ");
    put_le(bytes, 16, 4);
    put_le(bytes, 1, 2); // PCM
    put_le(bytes, 1, 2); // mono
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
           a.duty == b.duty;
}

} // namespace

TEST_CASE("each candidate UI sound stays within the tone limits and is not today's click") {
    const Tone click = kinetra::sounds::click().tones[0];
    for (const auto &[name, effect] : ui_set_effects()) {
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

TEST_CASE("each candidate UI sound ends within half a second, is audible and peaks at 0.5 at most") {
    for (const auto &[name, effect] : ui_set_effects()) {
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

TEST_CASE("a hover is quieter and shorter than its set's click") {
    for (const auto &[click, hover] : {std::pair{sets::wood::click(), sets::wood::hover()},
                                       std::pair{sets::glass::click(), sets::glass::hover()},
                                       std::pair{sets::felt::click(), sets::felt::hover()}}) {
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

TEST_CASE("each candidate UI sound renders the same samples and the same WAV twice") {
    for (const auto &[name, effect] : ui_set_effects()) {
        CAPTURE(name);
        const auto first = render_effect(effect);
        const auto second = render_effect(effect);
        CHECK(first == second);
        CHECK(wav_bytes(first, rate) == wav_bytes(second, rate));
    }
}

TEST_CASE("a WAV holds a 44-byte PCM header and two bytes per sample") {
    const std::vector<float> samples{0.0f, 1.0f, -1.0f, 0.5f};
    const auto bytes = wav_bytes(samples, rate);
    REQUIRE(bytes.size() == 44 + 2 * samples.size());
    CHECK(std::string(bytes.begin(), bytes.begin() + 4) == "RIFF");
    CHECK(std::string(bytes.begin() + 8, bytes.begin() + 16) == "WAVEfmt ");
    CHECK(std::string(bytes.begin() + 36, bytes.begin() + 40) == "data");
    CHECK(bytes[44] == 0x00);
    CHECK(bytes[45] == 0x00);
    CHECK(bytes[46] == 0xFF); // 32767, little-endian
    CHECK(bytes[47] == 0x7F);
    CHECK(bytes[48] == 0x01); // -32767
    CHECK(bytes[49] == 0x80);
}

/// Writes every candidate UI sound and today's click as WAV files into the directory named by
/// KINETRA_SOUND_WAV_DIR, for the listening page of SMB-M87/Kinetra#421; does nothing without
/// it. Run: `KINETRA_SOUND_WAV_DIR=<dir> ./kinetra_sound_tests -tc='*WAV files*'`.
TEST_CASE("the candidate UI sounds are written as WAV files when KINETRA_SOUND_WAV_DIR is set") {
    const char *dir = std::getenv("KINETRA_SOUND_WAV_DIR");
    if (dir == nullptr || *dir == '\0')
        return;
    auto effects = ui_set_effects();
    effects.push_back({"reference_click", kinetra::sounds::click()});
    for (const auto &[name, effect] : effects) {
        const auto bytes = wav_bytes(render_effect(effect), rate);
        std::ofstream file(std::string(dir) + "/" + name + ".wav", std::ios::binary);
        file.write(reinterpret_cast<const char *>(bytes.data()), std::streamsize(bytes.size()));
        CHECK(file.good());
    }
}

namespace {

/// Little-endian unsigned integer of `size` bytes at `at` in `bytes`.
std::uint32_t read_le(const std::vector<std::uint8_t> &bytes, std::size_t at, int size) {
    std::uint32_t value = 0;
    for (int i = 0; i < size; ++i)
        value |= std::uint32_t(bytes[at + std::size_t(i)]) << (8 * i);
    return value;
}

/// Sign changes per second while `samples` sound: a rough measure of how high an effect is.
double crossings_per_second(const std::vector<float> &samples) {
    const auto [first, last] = sounding(samples);
    return double(zero_crossings(samples, first, last)) * rate / double(last - first);
}

} // namespace

TEST_CASE("every candidate UI sound is heard within 5 ms of play(), as feedback to an action") {
    for (const auto &[name, effect] : ui_set_effects()) {
        CAPTURE(name);
        const auto samples = render_effect(effect);
        const auto [first, last] = sounding(samples);
        REQUIRE(last > first);
        CHECK(first < std::size_t(rate / 200));
    }
}

TEST_CASE("the twelve candidate UI sounds are twelve different sounds") {
    const auto effects = ui_set_effects();
    for (std::size_t a = 0; a < effects.size(); ++a)
        for (std::size_t b = a + 1; b < effects.size(); ++b) {
            CAPTURE(effects[a].name);
            CAPTURE(effects[b].name);
            CHECK(render_effect(effects[a].effect) != render_effect(effects[b].effect));
        }
}

TEST_CASE("the glass set sounds higher than the wood set, and the wood set higher than the felt set") {
    const std::vector<std::vector<SoundEffect>> by_kind{
        {sets::glass::click(), sets::wood::click(), sets::felt::click()},
        {sets::glass::hover(), sets::wood::hover(), sets::felt::hover()},
        {sets::glass::start(), sets::wood::start(), sets::felt::start()},
        {sets::glass::error(), sets::wood::error(), sets::felt::error()}};
    for (const auto &kind : by_kind) {
        const double glass = crossings_per_second(render_effect(kind[0]));
        const double wood = crossings_per_second(render_effect(kind[1]));
        const double felt = crossings_per_second(render_effect(kind[2]));
        CAPTURE(glass);
        CAPTURE(wood);
        CAPTURE(felt);
        CHECK(glass > wood);
        CHECK(wood > felt);
    }
}

TEST_CASE("a WAV's header gives the sizes and format a player reads, and its samples decode back") {
    const auto samples = render_effect(sets::felt::click());
    const auto bytes = wav_bytes(samples, rate);
    const auto n = std::uint32_t(samples.size());
    REQUIRE(bytes.size() == 44 + 2 * std::size_t(n));
    CHECK(read_le(bytes, 4, 4) == 36 + 2 * n); // RIFF chunk: the file minus 8 bytes
    CHECK(read_le(bytes, 16, 4) == 16);        // fmt chunk size
    CHECK(read_le(bytes, 20, 2) == 1);         // PCM
    CHECK(read_le(bytes, 22, 2) == 1);         // mono
    CHECK(read_le(bytes, 24, 4) == 48000);     // sample rate
    CHECK(read_le(bytes, 28, 4) == 48000 * 2); // bytes per second
    CHECK(read_le(bytes, 32, 2) == 2);         // block align
    CHECK(read_le(bytes, 34, 2) == 16);        // bits per sample
    CHECK(read_le(bytes, 40, 4) == 2 * n);     // data chunk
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

// Tester cases for the exponential release and the filters (SMB-M87/Kinetra#450).

namespace {

/// `seconds` of one tone at full mixer volume and `sample_rate`.
std::vector<float> render_tone(const Tone &tone, double seconds, int sample_rate = rate) {
    SoundMixer mixer(sample_rate);
    mixer.set_volume(1.0f);
    mixer.play(one(tone));
    std::vector<float> out(std::size_t(seconds * sample_rate));
    mixer.mix(out);
    return out;
}

/// A held sine at `hz` through `filter` with `cutoff` and `resonance`.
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

/// Root mean square of samples [0.25 s, 0.45 s), after a filter has settled.
double settled_rms(const std::vector<float> &samples, int sample_rate = rate) {
    const auto from = std::size_t(0.25 * sample_rate), to = std::size_t(0.45 * sample_rate);
    double sum = 0.0;
    for (std::size_t i = from; i < to; ++i)
        sum += double(samples[i]) * double(samples[i]);
    return std::sqrt(sum / double(to - from));
}

} // namespace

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
    // No jump where the hold ends: the release's first sample is still the full volume.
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
    // At Q 20 the band is 50 Hz wide: half an octave away is cut by more than 20 dB.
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
        // The second play takes the freed voice: nothing of the first tone's filter carries over.
        mixer.play(one(tone));
        mixer.mix(second);
        CHECK(second == first);
        return first;
    };
    const auto whole = run(std::size_t(0.1 * rate));
    CHECK(run(1) == whole);
    CHECK(run(333) == whole);
}
