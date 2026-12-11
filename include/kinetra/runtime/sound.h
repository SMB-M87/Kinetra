#pragma once
// Procedural sound effects (SMB-M87/Kinetra#223): a sound is described by a few numbers and
// synthesized while it plays, so no sound files are made, licensed or packaged. This header is
// the description; the mixer that turns it into samples and Runtime::audio(), which plays it on
// SDL's audio device, follow. Sound belongs to the presentation: the simulation reports events,
// the application maps them to effects, and nothing waits for audio.

#include <array>
#include <cstddef>
#include <cstdint>

namespace kinetra {

/// The shape of one tone's oscillator. `noise` is white noise from a generator seeded per
/// played sound, so the same calls give the same samples.
enum class Waveform : std::uint8_t { sine, square, triangle, saw, noise };

/// One synthesized tone: an oscillator whose pitch slides exponentially from `start_hz` to
/// `end_hz` over the tone's length, shaped by a linear envelope that rises over `attack`, stays
/// at `volume` for `hold` and falls to silence over `release`. Times are in seconds from the
/// start of the effect; the tone sounds from `delay` to `delay + attack + hold + release`.
/// Negative times count as zero; frequencies are clamped to the audible range the mixer's
/// sample rate can carry. For `noise`, the frequency sets how often a new random value is drawn.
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

/// A sound effect: the first `count` of `tones`, mixed together. A plain value that an
/// application keeps as a constant; Kinetra's own palette is in `sounds`.
struct SoundEffect {
    std::array<Tone, max_tones> tones{};
    std::size_t count{};
};

} // namespace kinetra
