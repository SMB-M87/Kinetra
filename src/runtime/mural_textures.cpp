#include <kinetra/runtime/detail/mural_textures.h>

#include <kinetra/runtime/renderer.h>
#include <kinetra/view/color_vision.h>

#include <glad/glad.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <string>

namespace kinetra::detail {
namespace {
constexpr std::size_t channels = 4;
constexpr float brightest = 255, display_gamma = 2.2f;

std::uint8_t stored(float light) {
    return static_cast<std::uint8_t>(std::lround(std::clamp(from_linear(light), 0.f, 1.f) * brightest));
}

std::vector<std::uint8_t> with_linear_light(std::span<const std::uint8_t> pixels) {
    std::array<float, 256> light;
    for (std::size_t value = 0; value < light.size(); ++value)
        light[value] = std::pow(static_cast<float>(value) / brightest, display_gamma);
    std::array<std::uint8_t, 256> opaque;
    std::ranges::transform(light, opaque.begin(), stored);
    std::vector<std::uint8_t> converted(pixels.begin(), pixels.end());
    for (std::size_t start = 0; start < converted.size(); start += channels) {
        const std::uint8_t alpha = converted[start + channels - 1];
        const float share = static_cast<float>(alpha) / brightest;
        for (std::size_t channel = start; channel < start + channels - 1; ++channel) {
            std::uint8_t &value = converted[channel];
            value = alpha == brightest || alpha == 0
                        ? opaque[value]
                        : stored(light[value] * std::pow(share, 1 - display_gamma));
        }
    }
    return converted;
}
}

MuralTextures::~MuralTextures() {
    for (const Kept &kept : kept_)
        glDeleteTextures(1, &kept.texture);
    glDeleteTextures(1, &empty_);
}

void MuralTextures::free_released() {
    std::erase_if(kept_, [](const Kept &kept) {
        if (!kept.image.expired())
            return false;
        glDeleteTextures(1, &kept.texture);
        return true;
    });
}

unsigned int MuralTextures::of(const std::shared_ptr<const RgbaImage> &image) {
    if (!image) {
        if (!empty_)
            empty_ = created(1, 1, std::array<std::uint8_t, channels>{});
        return empty_;
    }
    for (const Kept &kept : kept_)
        if (kept.image.lock() == image)
            return kept.texture;
    GLint most;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &most);
    if (image->width() > most || image->height() > most)
        throw std::invalid_argument("The image of the murals exceeds the OpenGL texture size limit");
    kept_.reserve(kept_.size() + 1);
    const unsigned int texture = created(image->width(), image->height(), with_linear_light(image->pixels_));
    kept_.push_back({image, texture});
    return texture;
}

unsigned int MuralTextures::created(int width, int height, std::span<const std::uint8_t> pixels) {
    if (const auto error = glGetError(); error != GL_NO_ERROR)
        throw std::runtime_error("OpenGL error before the murals were sent (" + std::to_string(error) + ")");
    GLuint texture;
    glGenTextures(1, &texture);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_SRGB8_ALPHA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                 pixels.data());
    glGenerateMipmap(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, 0);
    if (const auto error = glGetError(); error != GL_NO_ERROR) {
        glDeleteTextures(1, &texture);
        throw std::runtime_error("OpenGL could not store the image of the murals (" + std::to_string(error) +
                                 ")");
    }
    return texture;
}

}
