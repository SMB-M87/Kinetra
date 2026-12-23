#pragma once

#include <kinetra/simulation/solid_scene.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numbers>
#include <optional>
#include <span>
#include <utility>
#include <variant>
#include <vector>

namespace kinetra::testing {

class SceneByLoop {
  public:
    void insert(const Solid &solid, SolidHandle handle) {
        Placed placed{bounds(solid), order_of(solid), solid, handle, {}};
        placed.alone.insert(solid);
        const auto place =
            std::ranges::upper_bound(placed_, placed.order, std::ranges::less{}, &Placed::order);
        placed_.insert(place, std::move(placed));
    }
    void remove(SolidHandle handle) {
        std::erase_if(placed_, [&](const Placed &placed) { return placed.handle == handle; });
    }
    std::size_t size() const { return placed_.size(); }

    std::vector<SceneSurface> surfaces_within(Vec3 point, float reach) const {
        std::vector<SceneSurface> found;
        for (const auto &placed : placed_) {
            if (gap_to(placed.box, point) > std::max(reach, 0.f))
                continue;
            const SurfacePoint surface = nearest_surface(placed.solid, point);
            if (!(surface.distance <= reach))
                continue;
            const auto place =
                std::ranges::upper_bound(found, surface.distance, std::ranges::less{},
                                         [](const SceneSurface &other) { return other.surface.distance; });
            found.insert(place, {placed.handle, surface});
        }
        return found;
    }
    std::optional<SceneSurface> nearest(Vec3 point, float reach) const {
        std::optional<SceneSurface> best;
        for (const auto &placed : placed_) {
            if (gap_to(placed.box, point) > std::max(best ? best->surface.distance : reach, 0.f))
                continue;
            const SurfacePoint surface = nearest_surface(placed.solid, point);
            if (surface.distance <= reach && (!best || surface.distance < best->surface.distance))
                best = SceneSurface{placed.handle, surface};
        }
        return best;
    }
    std::optional<SceneHit> cast(const Ray3 &ray, float reach) const {
        return first([&](const SolidScene &alone) { return alone.cast(ray, reach); });
    }
    std::optional<SceneHit> sweep(Vec3 from, Vec3 to, float radius) const {
        return first([&](const SolidScene &alone) { return alone.sweep(from, to, radius); });
    }
    template <class Ask> std::optional<SceneHit> seam_at(Vec3 point, float reach, Ask ask) const {
        SolidScene touching;
        std::vector<std::pair<SolidHandle, SolidHandle>> handles;
        for (const auto &placed : placed_)
            if (nearest_surface(placed.solid, point).distance <= reach)
                handles.emplace_back(touching.insert(placed.solid), placed.handle);
        if (handles.size() < 2)
            return std::nullopt;
        std::optional<SceneHit> hit = ask(touching);
        if (hit)
            hit->solid =
                std::ranges::find(handles, hit->solid, [](const auto &pair) { return pair.first; })->second;
        return hit;
    }

    static constexpr int lanes = 16;
    using Lanes = std::array<std::optional<SceneHit>, lanes>;

    static bool closed(const Lanes &hits) {
        for (std::size_t lane = 0; lane < hits.size(); ++lane)
            if (!hits[lane] && !hits[(lane + 1) % hits.size()])
                return false;
        return true;
    }
    static std::ptrdiff_t lanes_into(const Lanes &hits, Vec3 normal) {
        return std::ranges::count_if(
            hits, [&](const auto &hit) { return hit && dot(hit->surface.normal, normal) > 0.999f; });
    }
    Lanes lanes_at(Vec3 point, Vec3 way, float travelled) const {
        const auto largest = [](Vec3 v) { return std::max({std::abs(v.x), std::abs(v.y), std::abs(v.z)}); };
        const Vec3 along = normalized(way);
        const Vec3 side = normalized(cross(along, std::abs(along.x) < 0.7f ? Vec3{1, 0, 0} : Vec3{0, 1, 0}));
        const Vec3 other = cross(along, side);
        float rounding = largest(point);
        for (const auto &placed : placed_)
            if (nearest_surface(placed.solid, point).distance <= 1e-3f)
                rounding = std::max({rounding, largest(placed.box.min), largest(placed.box.max)});
        const float aside = 1.6e-5f * rounding, back = 4 * aside, before = std::min(travelled, back);
        Lanes hits;
        for (int lane = 0; lane < lanes; ++lane) {
            const float angle = 2 * std::numbers::pi_v<float> * static_cast<float>(lane) / lanes;
            const Vec3 around = side * kinetra::cos(angle) + other * kinetra::sin(angle);
            hits[static_cast<std::size_t>(lane)] =
                cast({point + around * aside - along * before, along}, before + back);
        }
        return hits;
    }

  private:
    struct Placed {
        Aabb3 box;
        std::vector<std::uint32_t> order;
        Solid solid;
        SolidHandle handle;
        SolidScene alone;
    };

    static float gap_to(const Aabb3 &box, Vec3 point) {
        const auto beside = [](float low, float high, float at) {
            return std::max(std::max(low - at, at - high), 0.f);
        };
        return length(Vec3{beside(box.min.x, box.max.x, point.x), beside(box.min.y, box.max.y, point.y),
                           beside(box.min.z, box.max.z, point.z)}) *
               (1 - 1e-6f);
    }

    static std::vector<std::uint32_t> order_of(const Solid &solid) {
        std::vector<std::uint32_t> order;
        const auto add = [&](std::size_t value) { order.push_back(static_cast<std::uint32_t>(value)); };
        const auto add_all = [&](std::span<const float> values) {
            for (const float value : values)
                order.push_back(std::bit_cast<std::uint32_t>(value));
        };
        const auto add_counted = [&](std::span<const float> values) {
            add(values.size());
            add_all(values);
        };
        const auto add_floats = [&](auto... values) { add_all(std::array{values...}); };
        const auto [at, turn] = solid.pose();
        const Vec3 axis = turn.vector();
        add(solid.shape().index());
        add_floats(at.x, at.y, at.z, turn.w, axis.x, axis.y, axis.z);
        if (const auto *block = std::get_if<Block>(&solid.shape())) {
            add(block->corners().size());
            for (const Vec3 corner : block->corners())
                add_floats(corner.x, corner.y, corner.z);
            for (const auto &edge : block->slide_edges()) {
                add(edge.start);
                add(edge.end);
            }
        } else if (const auto *basin = std::get_if<Basin>(&solid.shape())) {
            const auto &size = basin->size();
            add_floats(size.flat_half_extents.x, size.flat_half_extents.y, size.radius,
                       size.slab_half_extents.x, size.slab_half_extents.y, size.slab_depth);
        } else if (const auto *curve = std::get_if<Curve>(&solid.shape())) {
            const auto &size = curve->size();
            add_floats(size.radius, size.height, size.width, size.arc);
        } else if (const auto *tube = std::get_if<Tube>(&solid.shape())) {
            const auto &size = tube->size();
            add_floats(size.radius, size.length, size.bend);
        } else if (const auto *field = std::get_if<Field>(&solid.shape())) {
            add_counted(field->grid().x);
            add_counted(field->grid().y);
            add_floats(field->grid().bottom);
            add_counted(field->heights());
        }
        return order;
    }

    template <class Ask> std::optional<SceneHit> first(Ask ask) const {
        std::optional<SceneHit> first;
        for (const auto &placed : placed_)
            if (auto hit = ask(placed.alone); hit && (!first || hit->distance < first->distance)) {
                hit->solid = placed.handle;
                first = hit;
            }
        return first;
    }

    std::vector<Placed> placed_;
};

}
