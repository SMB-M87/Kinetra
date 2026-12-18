#include <kinetra/runtime/audio.h>

#include <SDL2/SDL.h>
#include <span>

namespace kinetra {

namespace {

constexpr int sample_rate = 48000;
constexpr Uint16 buffer_samples = 512;

}

struct Audio::Device {
    SoundMixer mixer{sample_rate};
    SDL_AudioDeviceID id{};

    static void callback(void *userdata, Uint8 *stream, int bytes) {
        auto &mixer = static_cast<Device *>(userdata)->mixer;
        mixer.mix(std::span<float>(reinterpret_cast<float *>(stream), std::size_t(bytes) / sizeof(float)));
    }

    ~Device() {
        if (id != 0)
            SDL_CloseAudioDevice(id);
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
};

Audio::Audio() = default;
Audio::~Audio() = default;

void Audio::open() {
    tried_ = true;
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
        error_ = SDL_GetError();
        return;
    }
    auto device = std::make_unique<Device>();
    device->mixer.apply(settings_);
    SDL_AudioSpec want{};
    want.freq = sample_rate;
    want.format = AUDIO_F32SYS;
    want.channels = 1;
    want.samples = buffer_samples;
    want.callback = &Device::callback;
    want.userdata = device.get();
    SDL_AudioSpec have{};
    device->id = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
    if (device->id == 0) {
        error_ = SDL_GetError();
        return;
    }
    SDL_PauseAudioDevice(device->id, 0);
    device_ = std::move(device);
}

void Audio::play(const SoundEffect &effect, float gain) {
    if (!settings_.on)
        return;
    if (!tried_)
        open();
    if (!device_)
        return;
    SDL_LockAudioDevice(device_->id);
    device_->mixer.play(effect, gain);
    SDL_UnlockAudioDevice(device_->id);
}

void Audio::apply(const SoundSettings &settings) {
    settings_ = settings;
    if (!device_)
        return;
    SDL_LockAudioDevice(device_->id);
    device_->mixer.apply(settings);
    SDL_UnlockAudioDevice(device_->id);
}

bool Audio::available() const {
    return device_ != nullptr;
}

}
