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
    static constexpr float room_for_filter = 5, room_for_rounding = 1.f / 4;

    ShadowView view;
    Vec4 around;
    Vec2 middle;
    float share{1};
};

struct ShadowParts {
    static constexpr std::size_t most = 24, most_large = 9;

    static ShadowParts whole(const ShadowView &view);

    std::array<ShadowPart, most> part{};
    std::size_t count{};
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
    float gap(const Square &other) const;
    float gap(const CastersFromSun &others) const { return gap(others.square()); }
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
    unsigned int small{};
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
        unsigned int before{};
        float room{};
        std::vector<CastersFromSun::Square> pieces{};
        bool last{}, joined{}, small{};
    };
    struct Joint {
        Group group;
        std::vector<std::size_t> members;
        float reluctance;
    };

    static bool joined_before(const Group &a, const Group &b) { return (a.before & b.before) != 0; }
    static float together(const Group &a, const Group &b);
    static float rim(const Group &above, const Group &below);
    static float reluctance(const CastersFromSun &casters, float nearest, bool last);
    static float favor(const Group &a, const Group &b);
    static bool hides(const Joint &above, const Group &below);
    bool hides(const Group &above, const Joint &below) const;
    bool was_large(const Group &group) const;
    bool may_be_small(const Group &group) const;
    void make_room(Group &group) const;
    void make_room(int pixels, int across);
    void choose_small();
    std::size_t most_groups() const;
    int across(const Group &group) const;
    void join(Group &group, const Group &other) const;
    void absorb(Joint &joint, float favor, float most) const;
    Joint joint(std::size_t a, std::size_t b, float most) const;
    void replace(const Joint &joint);
    void make_groups(int pixels);
    void join_neighbours();
    void join_for_room(int pixels, bool small_parts);
    void keep_near_eye_apart();
    void join_farthest(std::size_t most);
    void join_finest_pair();
    bool fine_in_parts(int pixels) const;

    CastersFromSun none_, all_;
    const CasterGroups &before_;
    std::vector<Group> groups_;
    int room_in_{}, divided_by_{1};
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
