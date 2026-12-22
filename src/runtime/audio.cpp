#include <kinetra/runtime/audio.h>

#include <SDL2/SDL.h>
#include <span>
#include <utility>

namespace kinetra {

namespace {

constexpr int sample_rate = 48000;
constexpr Uint16 buffer_samples = 512;

}

struct Audio::Device {
    SoundMixer mixer{sample_rate};
    SDL_AudioDeviceID id{};
    bool subsystem{};

    static void callback(void *userdata, Uint8 *stream, int bytes) {
        auto &mixer = static_cast<Device *>(userdata)->mixer;
        mixer.mix(std::span<float>(reinterpret_cast<float *>(stream), std::size_t(bytes) / sizeof(float)));
    }

    Device() = default;
    Device(const Device &) = delete;
    Device &operator=(const Device &) = delete;
    ~Device() { close(); }

    void close() {
        if (id != 0)
            SDL_CloseAudioDevice(id);
        id = 0;
        if (subsystem)
            SDL_QuitSubSystem(SDL_INIT_AUDIO);
        subsystem = false;
    }

    template <typename Use> auto locked(Use use) {
        struct Lock {
            SDL_AudioDeviceID id;
            explicit Lock(SDL_AudioDeviceID device) : id(device) {
                if (id != 0)
                    SDL_LockAudioDevice(id);
            }
            Lock(const Lock &) = delete;
            Lock &operator=(const Lock &) = delete;
            ~Lock() {
                if (id != 0)
                    SDL_UnlockAudioDevice(id);
            }
        };
        const Lock lock(id);
        return use(mixer);
    }
};

Audio::Audio() : device_(std::make_shared<Device>()) {
}
Audio::~Audio() = default;

void Audio::open() {
    tried_ = true;
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
        error_ = SDL_GetError();
        return;
    }
    device_->subsystem = true;
    SDL_AudioSpec want{};
    want.freq = sample_rate;
    want.format = AUDIO_F32SYS;
    want.channels = 1;
    want.samples = buffer_samples;
    want.callback = &Device::callback;
    want.userdata = device_.get();
    SDL_AudioSpec have{};
    device_->id = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
    if (device_->id == 0) {
        error_ = SDL_GetError();
        device_->close();
        return;
    }
    SDL_PauseAudioDevice(device_->id, 0);
}

void Audio::play(const SoundEffect &effect, float gain) {
    if (!settings_.on)
        return;
    if (!tried_)
        open();
    if (!available())
        return;
    device_->locked([&](SoundMixer &mixer) { mixer.play(effect, gain); });
}

HeldSound Audio::hold(const HeldTone &tone) {
    if (settings_.on && !tried_)
        open();
    return {device_, device_->locked([&](SoundMixer &mixer) { return mixer.hold(tone); })};
}

std::size_t Audio::holding() const {
    return device_->locked([](const SoundMixer &mixer) { return mixer.holding(); });
}

void Audio::apply(const SoundSettings &settings) {
    settings_ = settings;
    device_->locked([&](SoundMixer &mixer) { mixer.apply(settings); });
    if (settings_.on && !tried_ && holding() > 0)
        open();
}

bool Audio::available() const {
    return device_->id != 0;
}

HeldSound::HeldSound(std::weak_ptr<Audio::Device> device, HeldToneId id)
    : device_(std::move(device)), id_(id) {
}

HeldSound::~HeldSound() {
    stop();
}

HeldSound::HeldSound(HeldSound &&other) noexcept
    : device_(std::move(other.device_)), id_(std::exchange(other.id_, HeldToneId::none)) {
}

HeldSound &HeldSound::operator=(HeldSound &&other) noexcept {
    if (this != &other) {
        stop();
        device_ = std::move(other.device_);
        id_ = std::exchange(other.id_, HeldToneId::none);
    }
    return *this;
}

void HeldSound::change(const HeldControls &controls) {
    if (const auto device = device_.lock())
        device->locked([&](SoundMixer &mixer) { mixer.change(id_, controls); });
}

void HeldSound::stop() {
    if (const auto device = device_.lock())
        device->locked([&](SoundMixer &mixer) { mixer.release(id_); });
    id_ = HeldToneId::none;
}

}
