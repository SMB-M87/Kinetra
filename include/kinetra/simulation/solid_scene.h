#pragma once

#include <kinetra/simulation/math3.h>
#include <kinetra/simulation/solid3.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <vector>

namespace kinetra {

struct Aabb3 {
    Vec3 min{}, max{};
    constexpr bool operator==(const Aabb3 &) const = default;
};

Aabb3 bounds(const Solid &solid);

struct SolidHandle {
    std::uint32_t slot{};
    std::uint32_t generation{};
    friend bool operator==(SolidHandle, SolidHandle) = default;
};

struct SceneSurface {
    SolidHandle solid{};
    SurfacePoint surface{};
};

struct SceneHit {
    SolidHandle solid{};
    float distance{};
    Vec3 center{};
    SurfacePoint surface{};
    constexpr Vec3 point() const { return surface.on_surface(center); }
};

class SolidScene {
  public:
    static constexpr float unlimited = std::numeric_limits<float>::infinity();

    SolidHandle insert(Solid solid);
    void remove(SolidHandle handle);
    bool contains(SolidHandle handle) const noexcept;
    const Solid &solid(SolidHandle handle) const;
    std::size_t size() const { return placed_.size(); }

    void surfaces_within(Vec3 point, float reach, std::vector<SceneSurface> &found) const;
    std::optional<SceneSurface> nearest(Vec3 point, float reach = unlimited) const;
    std::optional<SceneHit> cast(const Ray3 &ray, float reach = unlimited) const;
    std::optional<SceneHit> sweep(Vec3 from, Vec3 to, float radius) const;

  private:
    struct Slot {
        std::optional<Solid> solid;
        std::vector<std::uint32_t> order;
        std::uint32_t generation{};
    };
    struct Placed {
        Aabb3 bounds;
        float rounding{};
        std::uint32_t slot{};
    };
    struct Met {
        const Placed *placed{};
        float distance{};
    };
    class Strips {
      public:
        void reserve(std::size_t solids);
        void insert(std::span<const Placed> placed, std::size_t place) noexcept;
        void remove(std::span<const Placed> placed, std::size_t place) noexcept;
        template <class Area, class Visit> void visit(std::size_t solids, Area area, Visit visit) const;

      private:
        static constexpr std::size_t count = 64, word_bits = 64, fewest_solids = 9;
        using Lines = std::array<float, count - 1>;
        using Rows = std::array<const std::uint64_t *, 4>;

        static std::size_t words_for(std::size_t solids) { return solids * 5 / 4 / word_bits + 1; }
        static std::size_t strip_of(const Lines &lines, float at);
        bool outgrown(std::size_t solids) const;
        void rebuild(std::span<const Placed> placed) noexcept;
        void draw_lines(std::span<const Placed> placed) noexcept;
        void mark(const Aabb3 &box, std::size_t place) noexcept;
        std::uint64_t *row(std::size_t kind, std::size_t strip) {
            return bits_.data() + (kind * count + strip) * words_;
        }
        Rows rows_near(const Aabb &area) const;

        std::array<Lines, 2> lines_{};
        std::vector<float> edges_;
        std::vector<std::uint64_t> bits_;
        std::size_t words_{}, drawn_for_{};
    };
    SolidHandle handle_of(const Placed &placed) const {
        return {placed.slot, slots_[placed.slot].generation};
    }
    template <class Meet> void visit_beside(const Ray3 &ray, float start, const float &end, Meet meet) const;
    std::optional<float> first_beside(const Ray3 &ray, float start, float end) const;
    std::optional<Met> first_seam(const Ray3 &ray, float reach, const std::optional<Met> &hit) const;
    std::optional<SceneHit> first_hit(Vec3 from, Vec3 direction, float reach, float radius) const;

    std::vector<Slot> slots_;
    std::vector<std::uint32_t> free_;
    std::vector<Placed> placed_;
    Strips strips_;
};

}
