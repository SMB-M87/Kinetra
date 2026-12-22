#pragma once

#include <cstddef>
#include <kinetra/runtime/sound.h>
#include <memory>
#include <string>

namespace kinetra {

class HeldSound;

class Audio {
  public:
    Audio();
    ~Audio();
    Audio(const Audio &) = delete;
    Audio &operator=(const Audio &) = delete;

    void play(const SoundEffect &effect, float gain = 1.0f);

    [[nodiscard]] HeldSound hold(const HeldTone &tone);
    std::size_t holding() const;

    void apply(const SoundSettings &settings);
    const SoundSettings &settings() const { return settings_; }

    bool available() const;
    const std::string &error() const { return error_; }

  private:
    friend class HeldSound;
    struct Device;
    void open();

    std::shared_ptr<Device> device_;
    SoundSettings settings_{};
    std::string error_;
    bool tried_{};
};

class HeldSound {
  public:
    HeldSound() = default;
    ~HeldSound();
    HeldSound(HeldSound &&other) noexcept;
    HeldSound &operator=(HeldSound &&other) noexcept;
    HeldSound(const HeldSound &) = delete;
    HeldSound &operator=(const HeldSound &) = delete;

    void change(const HeldControls &controls);
    void stop();
    bool held() const { return id_ != HeldToneId::none && !device_.expired(); }

  private:
    friend class Audio;
    HeldSound(std::weak_ptr<Audio::Device> device, HeldToneId id);

    std::weak_ptr<Audio::Device> device_;
    HeldToneId id_{};
};

}
