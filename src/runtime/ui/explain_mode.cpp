#include <kinetra/runtime/ui/explain_mode.h>

#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/actions.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <span>

namespace kinetra::ui {
namespace {

/// Squared distance from `point` to the segment from `a` to `b`.
float segment_distance_squared(Vec2 point, Vec2 a, Vec2 b) {
    const Vec2 edge = b - a;
    const float length_squared = edge.x * edge.x + edge.y * edge.y;
    float along = 0;
    if (length_squared > 0)
        along = std::clamp(((point.x - a.x) * edge.x + (point.y - a.y) * edge.y) / length_squared, 0.f, 1.f);
    const Vec2 nearest = a + edge * along;
    const Vec2 delta = point - nearest;
    return delta.x * delta.x + delta.y * delta.y;
}

/// Whether `point` lies in the convex polygon `core` grown by `radius`, edges included, whichever
/// way its points wind. One point is a circle, two a capsule.
bool contains(std::span<const Vec2> core, float radius, Vec2 point) {
    if (core.size() >= 3) {
        bool left = true, right = true;
        for (std::size_t i = 0; i < core.size() && (left || right); ++i) {
            const Vec2 a = core[i];
            const Vec2 b = core[(i + 1) % core.size()];
            const float cross = (b.x - a.x) * (point.y - a.y) - (b.y - a.y) * (point.x - a.x);
            left = left && cross >= 0;
            right = right && cross <= 0;
        }
        if (left || right)
            return true;
    }
    float nearest = std::numeric_limits<float>::infinity();
    for (std::size_t i = 0; i < core.size(); ++i)
        nearest = std::min(nearest, segment_distance_squared(point, core[i], core[(i + 1) % core.size()]));
    return nearest <= radius * radius;
}

} // namespace

bool explains_point(const ExplainRegistry &registry, const ExplainEntry &entry, Vec2 pointer,
                    const Camera2D &camera) {
    if (!entry.world)
        return entry.rect.contains(pointer);
    if (pointer.x < 0 || pointer.y < 0 || pointer.x >= camera.viewport.x || pointer.y >= camera.viewport.y)
        return false;
    return contains(registry.core(entry), entry.radius, camera.screen_to_world(pointer));
}

const ExplainEntry *explained_at(const ExplainRegistry &registry, Vec2 pointer, const Camera2D &camera) {
    const auto &entries = registry.entries();
    for (auto entry = entries.rbegin(); entry != entries.rend(); ++entry)
        if (explains_point(registry, *entry, pointer, camera))
            return &*entry;
    return nullptr;
}

std::vector<ExplainEntry> unexplained(const ExplainRegistry &registry, const CardCatalog &catalog) {
    std::vector<ExplainEntry> missing;
    for (const ExplainEntry &entry : registry.entries())
        if (entry.card.empty() || !catalog.contains(entry.card))
            missing.push_back(entry);
    return missing;
}

std::string card_body(const ExplainCard &card) {
    std::string body;
    const auto paragraph = [&body](std::string_view text) {
        if (text.empty())
            return;
        if (!body.empty())
            body += "\n\n"; // a blank line between paragraphs
        body += text;
    };
    paragraph(card.what);
    paragraph(card.why);
    if (!card.try_this.empty())
        paragraph("Try: " + card.try_this);
    return body;
}

ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,
                          const Camera2D &camera, double elapsed) {
    if (!state.on) {
        state.resting.clear();
        state.rested = 0;
        return {};
    }
    const Vec2 pointer = ui_actions(frame.input()).point.position;
    const ExplainEntry *under = explained_at(frame.explained(), pointer, camera);
    const std::string card_id = under ? under->card : std::string();
    if (card_id != state.resting) {
        state.resting = card_id;
        state.rested = 0;
    }
    state.rested += elapsed;
    const ExplainCard *card = catalog.find(card_id);
    if (card_id.empty() || !card || state.rested < explain_delay)
        return {};

    // Beside the pointer, below and to the right; flipped to the other side where the screen
    // ends, and kept on screen where even that does not fit.
    const std::string body = card_body(*card);
    const float offset = explain_card_offset * frame.scale();
    const float width = std::min(explain_card_width * frame.scale(), camera.viewport.x);
    // A card taller than the screen is cut to it; the card widget leaves out the lines that do
    // not fit.
    const float height = std::min(card_height(frame, width, card->title, body), camera.viewport.y);
    Vec2 corner = pointer + Vec2{offset, offset};
    if (corner.x + width > camera.viewport.x)
        corner.x = pointer.x - offset - width;
    if (corner.y + height > camera.viewport.y)
        corner.y = pointer.y - offset - height;
    corner.x = std::clamp(corner.x, 0.f, std::max(0.f, camera.viewport.x - width));
    corner.y = std::clamp(corner.y, 0.f, std::max(0.f, camera.viewport.y - height));
    const Rect rect = snapped(Rect{corner, {width, height}});
    ui::card(frame, rect, card->title, body, card->id);
    return {card, rect};
}

} // namespace kinetra::ui
