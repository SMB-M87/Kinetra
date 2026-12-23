#pragma once

#include <kinetra/simulation/math3.h>

#include <array>
#include <cstddef>
#include <optional>
#include <vector>

namespace kinetra::detail {
struct ShadowView {
    Mat4 matrix;
    float texel{};
    constexpr bool operator==(const ShadowView &) const = default;
};

struct ShadowPart {
    ShadowView view;
    Vec4 around;
    Vec2 middle;
};

struct ShadowParts {
    static constexpr std::size_t most = 9;

    static ShadowParts whole(const ShadowView &view);

    std::array<ShadowPart, most> part{};
    std::size_t count{};
    float share{1};
    Vec3 across, above;
};

class CastersFromSun {
  public:
    struct Square {
        Vec2 low, high;
    };

    explicit CastersFromSun(Vec3 toward_sun);

    void add(Vec3 center, float radius);
    void add(const CastersFromSun &others);
    bool empty() const { return empty_; }
    Vec3 across() const { return across_; }
    Vec3 above() const { return above_; }
    Square square() const { return {{low_.x, low_.y}, {high_.x, high_.y}}; }
    float side() const;
    float gap(const CastersFromSun &others) const;
    ShadowView view(int pixels) const;
    ShadowView steady_view(int pixels) const;
    ShadowView part_view(int pixels, int across) const;

  private:
    void cover(Vec3 low, Vec3 high);
    ShadowView view(int pixels, float texel) const;

    Vec3 across_, above_, toward_sun_;
    Vec3 low_, high_;
    bool empty_{true};
};

struct CasterGroups {
    std::vector<CastersFromSun::Square> squares;
    bool divided{};
};

class MovingCasters {
  public:
    MovingCasters(Vec3 toward_sun, const CasterGroups &before);

    void add(Vec3 center, float radius, float from_eye);
    void add_uncounted() { uncounted_ = true; }
    bool empty() const { return all_.empty(); }
    ShadowParts parts(int pixels);
    CasterGroups groups() const;

  private:
    struct Group {
        CastersFromSun casters;
        float nearest;
        unsigned int before;
        bool joined{};
    };

    static void join(Group &group, Group &other);
    void make_groups(int pixels);
    void join_neighbours(float least_gap, int pixels, int across);
    void join_finest_pair();
    bool finer_in_parts(int pixels) const;

    CastersFromSun none_, all_;
    const CasterGroups &before_;
    std::vector<Group> groups_;
    bool uncounted_{}, too_many_{}, divided_{};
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
