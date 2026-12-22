#pragma once

#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace kinetra {
class RgbaImage;
}

namespace kinetra::detail {
class MuralTextures {
  public:
    MuralTextures() = default;
    ~MuralTextures();
    MuralTextures(const MuralTextures &) = delete;
    MuralTextures &operator=(const MuralTextures &) = delete;

    void free_released();
    unsigned int of(const std::shared_ptr<const RgbaImage> &image);

  private:
    struct Kept {
        std::weak_ptr<const RgbaImage> image;
        unsigned int texture;
    };

    static unsigned int created(int width, int height, std::span<const std::uint8_t> pixels);

    std::vector<Kept> kept_;
    unsigned int empty_{};
};
}
