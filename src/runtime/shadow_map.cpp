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
constexpr float to_join = 1.f / 8, to_stay = 1.f / 2;

int texels_across(int pixels, int spare) {
    return std::max(pixels - spare, 1);
}

float steady(float side) {
    return std::exp2(std::ceil(std::log2(side)));
}

float reach(const CastersFromSun &casters, float texel) {
    constexpr float rounding = 1e-6f;
    const auto [low, high] = casters.square();
    const float farthest = std::max({std::abs(low.x), std::abs(low.y), std::abs(high.x), std::abs(high.y)});
    return ShadowPart::room_for_filter * texel + rounding * farthest;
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

constexpr int large_across = 3, small_across = 2 * large_across;

bool has_small_parts(int pixels) {
    constexpr int fewest_in_part = 8;
    return pixels / small_across >= fewest_in_part;
}

float part_texel(float side, int pixels, int across) {
    const auto in_part = [&](int divided) {
        return static_cast<float>(texels_across(pixels / divided, spare_of_part));
    };
    const auto in_map = static_cast<float>(texels_across(pixels, spare_of_map));
    const float texel = map_texel(side * in_map / in_part(across), pixels);
    if (across != small_across)
        return texel;
    return std::min(texel, part_texel(side, pixels, large_across) * in_part(large_across) / in_part(across));
}

int divisions(std::size_t groups) {
    return groups <= 1 ? 1 : groups <= 4 ? 2 : large_across;
}

std::size_t large_parts(std::size_t groups) {
    constexpr std::size_t most = ShadowParts::most_large, gained = 3;
    return groups <= most ? groups : most - (groups - most + gained - 1) / gained;
}

ShadowPart placed(const CastersFromSun &casters, int pixels, int across, Vec2 corner) {
    const int side = pixels / across;
    const ShadowView view = casters.part_view(pixels, across);
    const auto middle = [&](float from) {
        return (2 * from + static_cast<float>(side)) / static_cast<float>(pixels) - 1;
    };
    return {view,
            around(casters, view.texel),
            {middle(corner.x), middle(corner.y)},
            static_cast<float>(side) / static_cast<float>(pixels)};
}

Vec2 corner(std::size_t place, int pixels, int across, std::size_t row) {
    const auto side = static_cast<std::size_t>(pixels / across);
    return {static_cast<float>(place % row * side), static_cast<float>(place / row * side)};
}

Vec2 small_corner(std::size_t place, std::size_t large, int pixels) {
    constexpr std::size_t in_large = 4;
    return corner(large + place / in_large, pixels, large_across, 3) +
           corner(place % in_large, pixels, small_across, 2);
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

float CastersFromSun::gap(const Square &other) const {
    return std::max(
        {other.low.x - high_.x, low_.x - other.high.x, other.low.y - high_.y, low_.y - other.high.y});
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
    Group &group = groups_.emplace_back(Group{none_, std::max(from_eye - radius, radius)});
    group.casters.add(center, radius);
    all_.add(center, radius);
    const Vec2 middle{dot(center, all_.across()), dot(center, all_.above())};
    for (std::size_t i = 0; i < before_.squares.size(); ++i) {
        const auto [low, high] = before_.squares[i];
        if (middle.x >= low.x && middle.x <= high.x && middle.y >= low.y && middle.y <= high.y)
            group.before = 1u << i;
    }
}

bool MovingCasters::was_large(const Group &group) const {
    return (group.before & ~before_.small) != 0;
}

bool MovingCasters::may_be_small(const Group &group) const {
    constexpr float widest_from_eye = 1.f / 2, to_become_small = 4.f / 5;
    const float widest = widest_from_eye * (was_large(group) ? to_become_small : 1.f);
    return !group.last && group.casters.side() <= widest * group.nearest;
}

void MovingCasters::make_room(Group &group) const {
    const int across = divided_by_ == small_across && !may_be_small(group) ? large_across : divided_by_;
    group.room = room_in_ > 0 ? reach(group.casters, part_texel(group.casters.side(), room_in_, across)) : 0;
}

void MovingCasters::make_room(int pixels, int across) {
    room_in_ = pixels;
    divided_by_ = across;
    for (Group &group : groups_)
        make_room(group);
}

void MovingCasters::join(Group &group, const Group &other) const {
    group.casters.add(other.casters);
    group.nearest = std::min(group.nearest, other.nearest);
    group.before |= other.before;
    group.last = group.last || other.last;
    make_room(group);
}

float MovingCasters::together(const Group &a, const Group &b) {
    const float share = joined_before(a, b) ? to_stay : to_join;
    return share * std::min(a.casters.side(), b.casters.side()) + a.room + b.room;
}

float MovingCasters::rim(const Group &above, const Group &below) {
    constexpr float to_stay_joined = 1.f / 4;
    const float share = joined_before(above, below) ? to_stay_joined : 0;
    return share * std::min(above.casters.side(), below.casters.side()) + above.room + below.room;
}

void MovingCasters::join_neighbours() {
    for (bool joined = true; std::exchange(joined, false);) {
        std::ranges::sort(groups_, {}, [](const Group &group) { return group.casters.square().low.x; });
        float widest = 0, most_room = 0;
        for (const Group &group : groups_) {
            widest = std::max(widest, group.casters.side());
            most_room = std::max(most_room, group.room);
        }
        const float farthest = to_stay * widest + 2 * most_room;
        for (std::size_t i = 0; i < groups_.size(); ++i) {
            Group &group = groups_[i];
            for (std::size_t j = i + 1; !group.joined && j < groups_.size(); ++j) {
                Group &other = groups_[j];
                if (other.casters.square().low.x - group.casters.square().high.x > farthest)
                    break;
                if (other.joined || group.casters.gap(other.casters) > together(group, other))
                    continue;
                join(group, other);
                joined = other.joined = true;
            }
        }
        std::erase_if(groups_, [](const Group &group) { return group.joined; });
    }
}

bool MovingCasters::hides(const Group &above, const Joint &below) const {
    const float room = rim(above, below.group);
    if (above.casters.gap(below.group.casters) > room)
        return false;
    return std::ranges::any_of(below.members, [&](std::size_t member) {
        return above.casters.gap(groups_[member].casters) <= room &&
               std::ranges::any_of(groups_[member].pieces, [&](const CastersFromSun::Square &piece) {
                   return above.casters.gap(piece) <= room;
               });
    });
}

bool MovingCasters::hides(const Joint &above, const Group &below) {
    const float room = rim(above.group, below);
    return above.group.casters.gap(below.casters) <= room &&
           std::ranges::any_of(below.pieces, [&](const CastersFromSun::Square &piece) {
               return above.group.casters.gap(piece) <= room;
           });
}

float MovingCasters::reluctance(const CastersFromSun &casters, float nearest, bool last) {
    constexpr float joins_last = 1000;
    return casters.side() / (nearest * nearest) * (last ? joins_last : 1.f);
}

float MovingCasters::favor(const Group &a, const Group &b) {
    constexpr float for_joined = 1.f / 2;
    return joined_before(a, b) ? for_joined : 1.f;
}

void MovingCasters::absorb(Joint &joint, float favor, float most) const {
    const auto look = [&] {
        joint.reluctance = favor * reluctance(joint.group.casters, joint.group.nearest, joint.group.last);
    };
    look();
    std::vector<bool> member(groups_.size());
    for (const std::size_t i : joint.members)
        member[i] = true;
    for (bool grown = true; std::exchange(grown, false);)
        for (std::size_t i = 0; i < groups_.size() && joint.reluctance <= most; ++i) {
            const Group &other = groups_[i];
            const float side = joint.group.casters.side(), other_side = other.casters.side();
            if (member[i] ||
                !((side <= other_side && hides(joint, other)) || (other_side <= side && hides(other, joint))))
                continue;
            join(joint.group, other);
            joint.members.push_back(i);
            member[i] = grown = true;
            look();
        }
}

MovingCasters::Joint MovingCasters::joint(std::size_t a, std::size_t b, float most) const {
    Joint joint{groups_[a], {a, b}, 0};
    join(joint.group, groups_[b]);
    absorb(joint, favor(groups_[a], groups_[b]), most);
    return joint;
}

void MovingCasters::replace(const Joint &joint) {
    Group group = joint.group;
    group.pieces.clear();
    for (const std::size_t member : joint.members) {
        Group &joined = groups_[member];
        group.pieces.insert(group.pieces.end(), joined.pieces.begin(), joined.pieces.end());
        joined.joined = true;
    }
    std::erase_if(groups_, [](const Group &member) { return member.joined; });
    groups_.push_back(std::move(group));
}

void MovingCasters::keep_near_eye_apart() {
    constexpr std::size_t most_as_near = 4;
    constexpr float as_near = 5.f / 4;
    std::ranges::sort(groups_, {}, &Group::nearest);
    Group rest{all_, 0, ~0u};
    make_room(rest);
    std::size_t apart = 1;
    while (apart < most_as_near && groups_[apart].nearest <= as_near * groups_.front().nearest)
        ++apart;
    for (std::size_t i = 0; i < apart; ++i) {
        groups_[i].last = true;
        for (std::size_t j = apart; j < groups_.size() && apart + 1 < ShadowParts::most_large; ++j)
            if (groups_[i].casters.gap(groups_[j].casters) <= rim(groups_[i], rest))
                std::swap(groups_[apart++], groups_[j]);
    }
}

void MovingCasters::join_farthest(std::size_t most) {
    std::ranges::sort(groups_, {}, [](const Group &group) { return std::pair{!group.last, group.nearest}; });
    Joint far{groups_[most - 1], {most - 1}, 0};
    for (std::size_t i = most; i < groups_.size(); ++i) {
        join(far.group, groups_[i]);
        far.members.push_back(i);
    }
    absorb(far, 1, std::numeric_limits<float>::infinity());
    replace(far);
}

void MovingCasters::join_finest_pair() {
    Joint finest = joint(0, 1, std::numeric_limits<float>::infinity());
    for (std::size_t i = 0; i < groups_.size(); ++i)
        for (std::size_t j = i + 1; j < groups_.size(); ++j) {
            const Group &a = groups_[i], &b = groups_[j];
            CastersFromSun both = a.casters;
            both.add(b.casters);
            if (favor(a, b) * reluctance(both, std::min(a.nearest, b.nearest), a.last || b.last) >=
                finest.reluctance)
                continue;
            if (Joint found = joint(i, j, finest.reluctance); found.reluctance < finest.reluctance)
                finest = std::move(found);
        }
    replace(finest);
}

void MovingCasters::join_for_room(int pixels, bool small_parts) {
    for (std::size_t before = 0; before != groups_.size();) {
        before = groups_.size();
        make_room(pixels, before > ShadowParts::most_large && small_parts ? small_across : divisions(before));
        join_neighbours();
    }
}

void MovingCasters::make_groups(int pixels) {
    constexpr std::size_t most_compared = 32;
    join_neighbours();
    const bool small_parts = groups_.size() > ShadowParts::most_large && has_small_parts(pixels);
    const std::vector<Group> neighbours = small_parts ? groups_ : std::vector<Group>{};
    join_for_room(pixels, small_parts);
    if (small_parts && groups_.size() <= ShadowParts::most_large) {
        groups_ = neighbours;
        join_for_room(pixels, false);
    }
    too_many_ = groups_.size() > ShadowParts::most_large;
    if (!too_many_)
        return;
    for (Group &group : groups_)
        group.pieces = {group.casters.square()};
    keep_near_eye_apart();
    if (groups_.size() > most_compared)
        join_farthest(most_compared);
    while (groups_.size() > most_groups())
        join_finest_pair();
    choose_small();
    std::ranges::sort(groups_, std::ranges::greater{},
                      [](const Group &group) { return group.casters.side(); });
}

std::size_t MovingCasters::most_groups() const {
    if (divided_by_ != small_across)
        return ShadowParts::most_large;
    std::size_t groups = ShadowParts::most;
    const auto large = static_cast<std::size_t>(
        std::ranges::count_if(groups_, [&](const Group &group) { return !may_be_small(group); }));
    while (groups > ShadowParts::most_large && large_parts(groups) < large)
        --groups;
    return groups;
}

void MovingCasters::choose_small() {
    constexpr float to_stay_large = 5.f / 4;
    const auto wants_large = [&](const Group &group) {
        return std::pair{!may_be_small(group), reluctance(group.casters, group.nearest, group.last) *
                                                   (was_large(group) ? to_stay_large : 1.f)};
    };
    std::ranges::sort(groups_, std::ranges::greater{}, wants_large);
    for (std::size_t i = large_parts(groups_.size()); i < groups_.size(); ++i)
        groups_[i].small = true;
}

int MovingCasters::across(const Group &group) const {
    return group.small ? small_across : divisions(groups_.size());
}

bool MovingCasters::fine_in_parts(int pixels) const {
    constexpr float room_to_grow = 9.f / 8;
    const float room = !before_.divided && !before_.squares.empty() ? room_to_grow : 1.f;
    const float whole = map_texel(all_.side() / room, pixels);
    return std::ranges::all_of(groups_, [&](const Group &group) {
        return (too_many_ && !group.last) ||
               part_texel(group.casters.side() * room, pixels, across(group)) <= whole;
    });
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
    ShadowParts parts;
    parts.across = all_.across();
    parts.above = all_.above();
    parts.count = groups_.size();
    std::size_t large = 0, small = 0;
    for (std::size_t i = 0; i < groups_.size(); ++i) {
        const Group &group = groups_[i];
        parts.part[i] = placed(
            group.casters, pixels, across(group),
            group.small ? small_corner(small++, large_parts(groups_.size()), pixels)
                        : corner(large++, pixels, across(group), static_cast<std::size_t>(across(group))));
    }
    return parts;
}

CasterGroups MovingCasters::groups() const {
    CasterGroups groups;
    for (const Group &group : groups_) {
        groups.small |= (group.small ? 1u : 0u) << groups.squares.size();
        groups.squares.push_back(group.casters.square());
    }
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
