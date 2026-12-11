#pragma once
// The sound of one Runtime, reached through Runtime::audio() (SMB-M87/Kinetra#223): plays
// procedural effects (runtime/sound.h) on SDL's audio device.

#include <kinetra/runtime/sound.h>
#include <memory>
#include <string>

namespace kinetra {

/// Plays sound effects for one Runtime. The audio device opens on the first play() that can
/// be heard, not with the window, so a program that plays nothing opens nothing. When the
/// device cannot open (no sound card, a container, an unknown SDL_AUDIODRIVER) the Runtime
/// stays silent: available() is false, error() says why, and nothing throws; it does not try
/// again. Use from the thread that owns the Runtime; the mixing runs on SDL's audio thread.
/// Call it from presentation code: the simulation never waits for sound, so runs stay
/// deterministic whether or not a device plays.
class Audio {
  public:
    Audio();
    ~Audio();
    Audio(const Audio &) = delete;
    Audio &operator=(const Audio &) = delete;

    /// Starts `effect` within one audio buffer (about 11 ms), scaled by `gain` (0 to 1).
    /// Ignored while sound is off. At most SoundMixer::max_voices effects sound at once; a
    /// further one replaces the oldest.
    void play(const SoundEffect &effect, float gain = 1.0f);

    /// Applies the player's settings: whether sound plays and the master volume.
    void apply(const SoundSettings &settings);
    /// The settings that apply now; a default SoundSettings until apply().
    const SoundSettings &settings() const { return settings_; }

    /// Whether the device is open and playing. False before the first play() and after a
    /// device that failed to open.
    bool available() const;
    /// SDL's reason the device did not open; empty while it did or was not tried.
    const std::string &error() const { return error_; }

  private:
    struct Device;
    /// Opens the device once; on failure records error() and leaves device_ empty.
    void open();

    std::unique_ptr<Device> device_;
    SoundSettings settings_{};
    std::string error_;
    bool tried_{};
};

} // namespace kinetra
