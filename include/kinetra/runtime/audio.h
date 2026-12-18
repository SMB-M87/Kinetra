#pragma once

#include <kinetra/runtime/sound.h>
#include <memory>
#include <string>

namespace kinetra {

class Audio {
  public:
    Audio();
    ~Audio();
    Audio(const Audio &) = delete;
    Audio &operator=(const Audio &) = delete;

    void play(const SoundEffect &effect, float gain = 1.0f);

    void apply(const SoundSettings &settings);
    const SoundSettings &settings() const { return settings_; }

    bool available() const;
    const std::string &error() const { return error_; }

  private:
    struct Device;
    void open();

    std::unique_ptr<Device> device_;
    SoundSettings settings_{};
    std::string error_;
    bool tried_{};
};

}
