#pragma once

#include <kinetra/simulation/math3.h>

#include <optional>

namespace kinetra::detail {
struct ShadowView {
    Mat4 matrix;
    float texel{};
    constexpr bool operator==(const ShadowView &) const = default;
};

class CastersFromSun {
  public:
    explicit CastersFromSun(Vec3 toward_sun);

    void add(Vec3 center, float radius);
    bool empty() const { return empty_; }
    ShadowView view(int pixels) const;
    ShadowView steady_view(int pixels) const;

  private:
    ShadowView view(int pixels, float side) const;
    float side() const;

    Vec3 across_, above_, toward_sun_;
    Vec3 low_, high_;
    bool empty_{true};
};

class ShadowMap {
  public:
    explicit ShadowMap(int pixels);
    ~ShadowMap();
    ShadowMap(const ShadowMap &) = delete;
    ShadowMap &operator=(const ShadowMap &) = delete;

    void open(const ShadowView &view);
    void outdate() { view_.reset(); }
    bool shows(const ShadowView &view) const { return view_ == view; }
    const ShadowView &view() const { return *view_; }
    int pixels() const { return pixels_; }
    unsigned int texture() const { return texture_; }

  private:
    void free();

    int pixels_;
    unsigned int texture_{}, framebuffer_{};
    std::optional<ShadowView> view_;
};
}
