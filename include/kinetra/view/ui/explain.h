#pragma once

#include <kinetra/view/actions.h>
#include <kinetra/view/solid_height.h>
#include <kinetra/view/ui/layout.h>

#include <algorithm>
#include <cstddef>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace kinetra::ui {

struct ExplainEntry {
    Rect rect{};
    std::string card;
    bool world{};
    std::size_t first{};
    std::size_t count{};
    float radius{};
    std::optional<SolidHeight> rise{};
    bool operator==(const ExplainEntry &) const = default;
};

class ExplainRegistry {
  public:
    void add(Rect rect, std::string_view card) {
        entries_.push_back({rect, std::string(card), false, 0, 0, 0, {}});
    }
    void add_world(std::span<const Vec2> core, float radius, std::string_view card,
                   std::optional<SolidHeight> rise = {}) {
        if (rise)
            kinetra::detail::require_rise(*rise);
        if (core.empty())
            return;
        entries_.push_back(
            {Rect{}, std::string(card), true, world_points_.size(), core.size(), radius, rise});
        world_points_.insert(world_points_.end(), core.begin(), core.end());
    }
    const std::vector<ExplainEntry> &entries() const { return entries_; }
    const std::vector<Vec2> &world_points() const { return world_points_; }
    std::span<const Vec2> core(const ExplainEntry &entry) const {
        if (!entry.world)
            return {};
        return std::span<const Vec2>(world_points_).subspan(entry.first, entry.count);
    }
    void clear() {
        entries_.clear();
        world_points_.clear();
    }

  private:
    std::vector<ExplainEntry> entries_;
    std::vector<Vec2> world_points_;
};

struct ExplainCard {
    std::string id;
    std::string title;
    std::string what;
    std::string why;
    std::string try_this;
    std::string source;

    bool operator==(const ExplainCard &) const = default;
};

class CardCatalog {
  public:
    CardCatalog() = default;
    explicit CardCatalog(std::vector<ExplainCard> cards) : cards_(std::move(cards)) {}

    const ExplainCard *find(std::string_view id) const {
        const auto found = std::find_if(cards_.begin(), cards_.end(),
                                        [id](const ExplainCard &card) { return card.id == id; });
        return found == cards_.end() ? nullptr : &*found;
    }
    bool contains(std::string_view id) const { return find(id) != nullptr; }
    const std::vector<ExplainCard> &cards() const { return cards_; }

  private:
    std::vector<ExplainCard> cards_;
};

}
