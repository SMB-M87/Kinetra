#include <kinetra/runtime/detail/shadow_map.h>

#include <glad/glad.h>

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>

namespace kinetra::detail {
namespace {
constexpr int empty_border = 1, spare_of_map = 6, spare_of_part = 3;

int texels_across(int pixels, int spare) {
    return std::max(pixels - spare, 1);
}

float steady(float side) {
    return std::exp2(std::ceil(std::log2(side)));
}

float reach(const CastersFromSun &casters, float texel) {
    constexpr float lift_and_filter = 5, rounding = 1e-6f;
    const auto [low, high] = casters.square();
    const float farthest = std::max({std::abs(low.x), std::abs(low.y), std::abs(high.x), std::abs(high.y)});
    return lift_and_filter * texel + rounding * farthest;
}

Vec4 row(Vec3 direction, float middle, float half) {
    return {direction.x / half, direction.y / half, direction.z / half, -middle / half};
}

Vec4 around(const CastersFromSun &casters, float texel) {
    const float room = reach(casters, texel);
    const auto [low, high] = casters.square();
    return {low.x - room, low.y - room, high.x + room, high.y + room};
}

float map_texel(float side, int pixels) {
    return steady(side) / static_cast<float>(texels_across(pixels, spare_of_map));
}

float part_texel(float side, int pixels, int across) {
    const int in_map = texels_across(pixels, spare_of_map),
              in_part = texels_across(pixels / across, spare_of_part);
    return map_texel(side * static_cast<float>(in_map) / static_cast<float>(in_part), pixels);
}

int divisions(std::size_t groups) {
    return groups <= 1 ? 1 : groups <= 4 ? 2 : 3;
}
}

ShadowParts ShadowParts::whole(const ShadowView &view) {
    constexpr float everywhere = std::numeric_limits<float>::max();
    ShadowParts parts;
    parts.part[0] = {view, {-everywhere, -everywhere, everywhere, everywhere}, {}};
    parts.count = 1;
    return parts;
}

CastersFromSun::CastersFromSun(Vec3 toward_sun) : toward_sun_(normalized(toward_sun)) {
    constexpr float nearly_overhead = 0.99f;
    const Vec3 aside = toward_sun_.z < nearly_overhead ? Vec3{0, 0, 1} : Vec3{0, 1, 0};
    across_ = normalized(cross(aside, toward_sun_));
    above_ = cross(toward_sun_, across_);
}

void CastersFromSun::add(Vec3 center, float radius) {
    const Vec3 middle{dot(center, across_), dot(center, above_), dot(center, toward_sun_)};
    const Vec3 around{radius, radius, radius};
    cover(middle - around, middle + around);
}

void CastersFromSun::add(const CastersFromSun &others) {
    if (!others.empty_)
        cover(others.low_, others.high_);
}

void CastersFromSun::cover(Vec3 low, Vec3 high) {
    low_ = empty_ ? low : Vec3{std::min(low_.x, low.x), std::min(low_.y, low.y), std::min(low_.z, low.z)};
    high_ =
        empty_ ? high : Vec3{std::max(high_.x, high.x), std::max(high_.y, high.y), std::max(high_.z, high.z)};
    empty_ = false;
}

float CastersFromSun::side() const {
    constexpr float smallest = 0.01f;
    return std::max({high_.x - low_.x, high_.y - low_.y, smallest});
}

float CastersFromSun::gap(const CastersFromSun &others) const {
    return std::max(
        {others.low_.x - high_.x, low_.x - others.high_.x, others.low_.y - high_.y, low_.y - others.high_.y});
}

ShadowView CastersFromSun::view(int pixels) const {
    return view(pixels, side() / static_cast<float>(texels_across(pixels, spare_of_map)));
}

ShadowView CastersFromSun::steady_view(int pixels) const {
    return view(pixels, map_texel(side(), pixels));
}

ShadowView CastersFromSun::part_view(int pixels, int across) const {
    return view(pixels / across, part_texel(side(), pixels, across));
}

ShadowView CastersFromSun::view(int pixels, float texel) const {
    const float half = texel * static_cast<float>(pixels) / 2;
    const auto middle = [&](float low, float high) { return std::round((low + high) / 2 / texel) * texel; };
    constexpr float slack_texels = 4, slack_share = 0.01f;
    const float deep = high_.z - low_.z;
    const float half_deep = deep / 2 + texel * slack_texels + deep * slack_share;
    return ShadowView{Mat4::from_rows(row(across_, middle(low_.x, high_.x), half),
                                      row(above_, middle(low_.y, high_.y), half),
                                      row(toward_sun_, (low_.z + high_.z) / 2, -half_deep), {0, 0, 0, 1}),
                      texel};
}

MovingCasters::MovingCasters(Vec3 toward_sun, const CasterGroups &before)
    : none_(toward_sun), all_(none_), before_(before) {
}

void MovingCasters::add(Vec3 center, float radius, float from_eye) {
    Group &group = groups_.emplace_back(Group{none_, std::max(from_eye - radius, radius), 0});
    group.casters.add(center, radius);
    all_.add(center, radius);
    const Vec2 middle{dot(center, all_.across()), dot(center, all_.above())};
    for (std::size_t i = 0; i < before_.squares.size(); ++i) {
        const auto [low, high] = before_.squares[i];
        if (middle.x >= low.x && middle.x <= high.x && middle.y >= low.y && middle.y <= high.y)
            group.before |= 1u << i;
    }
}

void MovingCasters::join(Group &group, Group &other) {
    group.casters.add(other.casters);
    group.nearest = std::min(group.nearest, other.nearest);
    group.before |= other.before;
    other.joined = true;
}

void MovingCasters::join_neighbours(float least_gap, int pixels, int across) {
    constexpr float to_join = 1.f / 8, to_stay = 1.f / 2;
    const auto room = [&](const Group &group) {
        return pixels > 0 ? reach(group.casters, part_texel(group.casters.side(), pixels, across)) : 0.f;
    };
    for (bool joined = true; std::exchange(joined, false);) {
        std::ranges::sort(groups_, {}, [](const Group &group) { return group.casters.square().low.x; });
        float widest = 0, most_room = 0;
        for (const Group &group : groups_) {
            widest = std::max(widest, group.casters.side());
            most_room = std::max(most_room, room(group));
        }
        const float farthest = std::max(least_gap, to_stay * widest) + 2 * most_room;
        for (std::size_t i = 0; i < groups_.size(); ++i) {
            Group &group = groups_[i];
            for (std::size_t j = i + 1; !group.joined && j < groups_.size(); ++j) {
                Group &other = groups_[j];
                if (other.casters.square().low.x - group.casters.square().high.x > farthest)
                    break;
                const float share = (group.before & other.before) != 0 ? to_stay : to_join;
                const float narrower = std::min(group.casters.side(), other.casters.side());
                const float together = std::max(least_gap, share * narrower) + room(group) + room(other);
                if (other.joined || group.casters.gap(other.casters) > together)
                    continue;
                join(group, other);
                joined = true;
            }
        }
        std::erase_if(groups_, [](const Group &group) { return group.joined; });
    }
}

void MovingCasters::join_finest_pair() {
    constexpr float favor_for_joined = 0.8f;
    float finest = std::numeric_limits<float>::infinity();
    std::pair<std::size_t, std::size_t> pair{0, 1};
    for (std::size_t i = 0; i < groups_.size(); ++i)
        for (std::size_t j = i + 1; j < groups_.size(); ++j) {
            const Group &a = groups_[i], &b = groups_[j];
            CastersFromSun both = a.casters;
            both.add(b.casters);
            const float seen = both.side() / std::min(a.nearest, b.nearest) *
                               ((a.before & b.before) != 0 ? favor_for_joined : 1.f);
            if (seen < finest) {
                finest = seen;
                pair = {i, j};
            }
        }
    join(groups_[pair.first], groups_[pair.second]);
    groups_.erase(groups_.begin() + static_cast<std::ptrdiff_t>(pair.second));
}

void MovingCasters::make_groups(int pixels) {
    constexpr std::size_t most_compared = 64;
    join_neighbours(0, 0, 1);
    for (float gap = all_.side() / most_compared; groups_.size() > most_compared; gap *= 2)
        join_neighbours(gap, 0, 1);
    for (std::size_t before = 0; before != groups_.size();) {
        for (; groups_.size() > ShadowParts::most; too_many_ = true)
            join_finest_pair();
        before = groups_.size();
        join_neighbours(0, pixels, divisions(groups_.size()));
    }
}

bool MovingCasters::fine_in_parts(int pixels) const {
    constexpr float room_to_grow = 9.f / 8, favor_for_whole = 5.f / 4;
    const bool was_whole = !before_.divided && !before_.squares.empty();
    const float room = was_whole ? room_to_grow : 1.f, favor = was_whole && too_many_ ? favor_for_whole : 1.f;
    const auto seen = [this](float texel, float nearest) { return too_many_ ? texel / nearest : texel; };
    float coarsest = 0, nearest = std::numeric_limits<float>::infinity();
    for (const Group &group : groups_) {
        const float texel = part_texel(group.casters.side() * room, pixels, divisions(groups_.size()));
        coarsest = std::max(coarsest, seen(texel, group.nearest));
        nearest = std::min(nearest, group.nearest);
    }
    return coarsest * favor <= seen(map_texel(all_.side() / room, pixels), nearest);
}

ShadowParts MovingCasters::parts(int pixels) {
    make_groups(pixels);
    divided_ = groups_.size() > 1 && fine_in_parts(pixels);
    if (!divided_) {
        ShadowParts one = ShadowParts::whole(all_.steady_view(pixels));
        one.across = all_.across();
        one.above = all_.above();
        if (!uncounted_)
            one.part[0].around = around(all_, one.part[0].view.texel);
        return one;
    }
    const int across = divisions(groups_.size());
    ShadowParts parts;
    parts.across = all_.across();
    parts.above = all_.above();
    parts.count = groups_.size();
    parts.share = static_cast<float>(pixels / across) / static_cast<float>(pixels);
    const auto middle = [&](std::size_t place) {
        return static_cast<float>(2 * place + 1) * parts.share - 1;
    };
    for (std::size_t i = 0; i < groups_.size(); ++i) {
        const CastersFromSun &casters = groups_[i].casters;
        const ShadowView view = casters.part_view(pixels, across);
        const auto row_length = static_cast<std::size_t>(across);
        parts.part[i] = {view, around(casters, view.texel), {middle(i % row_length), middle(i / row_length)}};
    }
    return parts;
}

CasterGroups MovingCasters::groups() const {
    CasterGroups groups;
    for (const Group &group : groups_)
        groups.squares.push_back(group.casters.square());
    groups.divided = divided_;
    return groups;
}

ShadowMap::ShadowMap(int pixels) : pixels_(pixels) {
    while (glGetError() != GL_NO_ERROR) {
    }
    glGenTextures(1, &texture_);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture_);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT16, pixels, pixels, 0, GL_DEPTH_COMPONENT,
                 GL_UNSIGNED_SHORT, nullptr);
    glBindTexture(GL_TEXTURE_2D, 0);
    glGenFramebuffers(1, &framebuffer_);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, texture_, 0);
    constexpr GLenum no_color = GL_NONE;
    glDrawBuffers(1, &no_color);
    glReadBuffer(GL_NONE);
    const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    const GLenum error = glGetError();
    if (error == GL_NO_ERROR && status == GL_FRAMEBUFFER_COMPLETE)
        return;
    free();
    while (glGetError() != GL_NO_ERROR) {
    }
    throw std::runtime_error(error != GL_NO_ERROR ? "OpenGL error " + std::to_string(error)
                                                  : "Framebuffer status " + std::to_string(status));
}

ShadowMap::~ShadowMap() {
    free();
}

void ShadowMap::free() {
    glDeleteFramebuffers(1, &framebuffer_);
    glDeleteTextures(1, &texture_);
}

void ShadowMap::open(const ShadowView &view) {
    view_ = view;
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_);
    glDisable(GL_SCISSOR_TEST);
    glViewport(0, 0, pixels_, pixels_);
    glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_SCISSOR_TEST);
    glScissor(empty_border, empty_border, pixels_ - 2 * empty_border, pixels_ - 2 * empty_border);
}

}
