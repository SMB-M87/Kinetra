#include <algorithm>
#include <chrono>
#include <functional>
#include <kinetra/runtime/detail/frame_loop.h>
#include <kinetra/runtime/error_view.h>
#include <kinetra/runtime/launcher.h>
#include <kinetra/runtime/sound.h>
#include <kinetra/runtime/ui/cards.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/actions.h>
#include <kinetra/view/ui/theme.h>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

namespace kinetra {
namespace {
/// The page's frame in panel pixels: the margin around everything, the top bar's height, a page
/// arrow's width and height, the gap between cards and around the shelf, the band of the page
/// dots and their spacing and radius, and the width of a top-bar button.
constexpr float margin = 12;
constexpr float bar_height = 24;
constexpr Vec2 arrow_size{24, 64};
constexpr float shelf_gap = 12;
constexpr float dots_height = 16;
constexpr float dot_spacing = 12;
constexpr float dot_radius = 3;
constexpr float button_width = 110;
/// The narrowest card that takes more columns: below it a page takes fewer, larger cards.
constexpr float min_card_width = 100;

/// The theme whose sizes the menu lays out and draws in, so it picks without a Runtime.
const ui::Theme &sizes() {
    static const ui::Theme theme = ui::default_theme();
    return theme;
}

/// A picture card's height `width` screen pixels wide at `scale`, as ui::picture_card() draws it.
float card_height(float scale, float width) {
    const Input none;
    ui::FrameState state;
    const ui::Frame frame(none, sizes(), scale, state);
    return ui::picture_card_height(frame, width);
}

/// Whether `configuration` exists for `choice`: zero for one without configurations.
bool known_configuration(const LaunchChoice &choice, std::size_t configuration) {
    const auto count = choice.configurations.size();
    return count == 0 ? configuration == 0 : configuration < count;
}

/// Whether `entries` and the pages below them are valid for a choice of `count` configurations.
bool valid_entries(const std::vector<LaunchEntry> &entries, std::size_t count) {
    if (entries.empty())
        return false;
    return std::ranges::all_of(entries, [count](const LaunchEntry &entry) {
        if (entry.configuration)
            return *entry.configuration < count && entry.entries.empty();
        if (entry.name.empty())
            return false;
        return entry.entries.empty() ? !entry.text.empty() : valid_entries(entry.entries, count);
    });
}

/// Appends to `path` the cards that lead to the card of `entries` that starts `configuration`,
/// the first in reading order; false, with `path` as it was, when no card starts it.
bool find_path(const std::vector<LaunchEntry> &entries, std::size_t configuration,
               std::vector<std::size_t> &path) {
    for (std::size_t row = 0; row < entries.size(); ++row) {
        path.push_back(row);
        if (entries[row].configuration == configuration ||
            find_path(entries[row].entries, configuration, path))
            return true;
        path.pop_back();
    }
    return false;
}

/// Throws std::invalid_argument for a choice that a LaunchMenu cannot show.
void check_choice(const LaunchChoice &choice) {
    if (choice.name.empty() ||
        (choice.configurations.empty() ? choice.default_configuration != 0
                                       : choice.default_configuration >= choice.configurations.size()))
        throw std::invalid_argument("Invalid launcher name or default configuration");
    if (!choice.entries.empty() &&
        (choice.configurations.empty() || !valid_entries(choice.entries, choice.configurations.size())))
        throw std::invalid_argument("Invalid launcher entries for " + choice.name);
}

/// The cards that lead to `configuration` of `choice`: the configuration itself without entries,
/// the cards of the first one that starts it with entries, or the first card when none does;
/// none without configurations.
std::vector<std::size_t> path_to(const LaunchChoice &choice, std::size_t configuration) {
    std::vector<std::size_t> path;
    if (choice.entries.empty()) {
        if (!choice.configurations.empty())
            path.push_back(configuration);
    } else if (!find_path(choice.entries, configuration, path))
        path.push_back(0);
    return path;
}

/// `configuration` when `choice` has it, otherwise its last configuration (zero without any).
std::size_t clamped_configuration(const LaunchChoice &choice, std::size_t configuration) {
    const auto count = choice.configurations.size();
    return count == 0 ? 0 : std::min(configuration, count - 1);
}

/// The part of `path` that still leads through `entries`: each card is one of its page, and each
/// but the last opens a page. The first card past its page's end clamps to that page's last card
/// and ends the path, as does a card that no longer opens a page. Never empty.
std::vector<std::size_t> clamped_path(const std::vector<LaunchEntry> &entries,
                                      std::vector<std::size_t> path) {
    const auto *page = &entries;
    for (std::size_t level = 0; level < path.size(); ++level) {
        if (path[level] >= page->size()) {
            path[level] = page->size() - 1;
            path.resize(level + 1);
            break;
        }
        if (level + 1 == path.size())
            break;
        const auto &below = (*page)[path[level]].entries;
        if (below.empty()) {
            path.resize(level + 1);
            break;
        }
        page = &below;
    }
    if (path.empty())
        path.push_back(0);
    return path;
}

/// The card of `entries` at the end of `path`.
const LaunchEntry &card_at(const std::vector<LaunchEntry> &entries, const std::vector<std::size_t> &path) {
    const auto *page = &entries;
    for (std::size_t level = 0; level + 1 < path.size(); ++level)
        page = &(*page)[path[level]].entries;
    return (*page)[path.back()];
}

/// `choice` as the menu shows it: with the accent of `theme` when it names none.
LaunchChoice menu_choice(LaunchChoice choice, const std::optional<ui::Theme> &theme) {
    if (!choice.accent && theme)
        choice.accent = theme->colors.accent;
    return choice;
}

const std::vector<LaunchEntry> no_entries;
const std::shared_ptr<const RgbaImage> no_preview;

/// Whether UiAction::menu asks to leave the running session this frame.
bool menu_requested(const LauncherBindings &bindings, const Runtime &runtime) {
    return bindings.menu_action && runtime.actions()[UiAction::menu].started;
}
} // namespace

MenuLayout::MenuLayout(Vec2 viewport, std::size_t cards) {
    if (!finite(viewport) || viewport.x <= 0 || viewport.y <= 0)
        throw std::invalid_argument("Invalid menu viewport");
    scale = std::min({2.f, viewport.x / 480, viewport.y / 360});
    const float edge = margin * scale;
    gap_ = shelf_gap * scale;
    top_bar = {{edge, edge}, {std::max(0.f, viewport.x - 2 * edge), bar_height * scale}};
    const Vec2 button{std::min(button_width * scale, top_bar.size.x / 2), top_bar.size.y};
    launcher_button = {top_bar.corner, button};
    exit_button = {{top_bar.right() - button.x, top_bar.top()}, button};
    pages = std::max<std::size_t>(1, (cards + page_size - 1) / page_size);

    // The shelf between the arrows, under the bar and over the dots.
    const float side = edge + arrow_size.x * scale + gap_;
    const Vec2 room{std::max(0.f, viewport.x - 2 * side),
                    std::max(0.f, viewport.y - top_bar.bottom() - gap_ - dots_height * scale - edge)};
    const Vec2 room_corner{side, top_bar.bottom() + gap_};
    // The grid of the most columns whose cards keep min_card_width, the largest cards when none
    // does: a card's height grows with its width past the padding, by the picture's 9/16, so the
    // width a row's height allows follows from it.
    const std::size_t shown = std::clamp<std::size_t>(cards, 1, page_size);
    const float padding = 2 * sizes().metrics.padding * scale;
    const float bare = card_height(scale, padding);
    float best = -1;
    for (const std::size_t across : {page_size, std::size_t{3}, std::size_t{2}, std::size_t{1}}) {
        // Three across only for three cards: four would leave one alone on a second row.
        if (across > shown || (across == 3 && shown != 3))
            continue;
        const std::size_t down = (shown + across - 1) / across;
        const float by_width = (room.x - static_cast<float>(across - 1) * gap_) / static_cast<float>(across);
        const float row = (room.y - static_cast<float>(down - 1) * gap_) / static_cast<float>(down);
        const float by_height = padding + std::max(0.f, row - bare) * 16 / 9;
        const float width = std::max(0.f, std::min(by_width, by_height));
        if (width > best) {
            best = width;
            columns = across;
            rows = down;
        }
        if (width >= min_card_width * scale)
            break;
    }
    card_size_ = {best, card_height(scale, best)};
    const Vec2 grid{static_cast<float>(columns) * card_size_.x + static_cast<float>(columns - 1) * gap_,
                    static_cast<float>(rows) * card_size_.y + static_cast<float>(rows - 1) * gap_};
    shelf_ = {room_corner + (room - grid) / 2, grid};
    const Vec2 arrow{arrow_size.x * scale, std::min(arrow_size.y * scale, std::max(grid.y, 1.f))};
    const float arrow_top = shelf_.center().y - arrow.y / 2;
    previous_page = {{edge, arrow_top}, arrow};
    next_page = {{viewport.x - edge - arrow.x, arrow_top}, arrow};
}
ui::Rect MenuLayout::card(std::size_t slot) const {
    const auto column = static_cast<float>(slot % columns), row = static_cast<float>(slot / columns);
    return {shelf_.corner + Vec2{column * (card_size_.x + gap_), row * (card_size_.y + gap_)}, card_size_};
}
std::optional<std::size_t> MenuLayout::slot_at(Vec2 point) const {
    for (std::size_t slot = 0; slot < columns * rows; ++slot)
        if (card(slot).contains(point))
            return slot;
    return std::nullopt;
}
Vec2 MenuLayout::dot(std::size_t page) const {
    const float offset = static_cast<float>(page) - static_cast<float>(pages - 1) / 2;
    return {shelf_.center().x + offset * dot_spacing * scale, shelf_.bottom() + dots_height * scale / 2};
}
LaunchMenu::LaunchMenu(std::vector<LaunchChoice> choices, std::string heading, LauncherButton launcher)
    : choices_(std::move(choices)), heading_(std::move(heading)), launcher_(launcher) {
    if (choices_.empty())
        throw std::invalid_argument("Launcher requires at least one application");
    for (const auto &choice : choices_) {
        check_choice(choice);
        configurations_.push_back(choice.default_configuration);
        paths_.push_back(path_to(choice, choice.default_configuration));
    }
}
void LaunchMenu::replace_choice(std::size_t application, LaunchChoice choice) {
    const auto &old = choices_.at(application);
    check_choice(choice);
    if (choice.name != old.name)
        throw std::invalid_argument("A refreshed launcher choice keeps its name " + old.name);
    // The configuration and the cards that led to it where they still exist; a path of the other
    // shape (entries against none) means nothing in the new choice, so it starts anew.
    std::size_t configuration = clamped_configuration(choice, configurations_[application]);
    std::vector<std::size_t> path;
    if (choice.configurations.empty())
        configuration = 0;
    else if (choice.entries.empty())
        path = {configuration};
    else if (old.entries.empty())
        path = path_to(choice, configuration);
    else {
        path = clamped_path(choice.entries, paths_[application]);
        if (const auto &card = card_at(choice.entries, path); card.configuration)
            configuration = *card.configuration;
    }
    // Nothing above throws past this point.
    choices_[application] = std::move(choice);
    configurations_[application] = configuration;
    paths_[application] = std::move(path);
    if (application_ == application && depth_ > 0) {
        depth_ = std::min(depth_, paths_[application].size());
        overlay_.reset();
    }
}
const std::vector<LaunchEntry> &LaunchMenu::page_entries() const {
    const auto &choice = choices_[application_];
    if (depth_ == 0 || choice.entries.empty())
        return no_entries;
    const auto *page = &choice.entries;
    for (std::size_t level = 0; level + 1 < depth_; ++level)
        page = &(*page)[paths_[application_][level]].entries;
    return *page;
}
void LaunchMenu::highlight(std::size_t row) {
    if (depth_ == 0) {
        application_ = row;
        return;
    }
    auto &path = paths_[application_];
    if (path[depth_ - 1] != row) {
        path[depth_ - 1] = row;
        path.resize(depth_);
    }
    const auto &entries = page_entries();
    if (entries.empty())
        configurations_[application_] = row;
    else if (entries[row].configuration)
        configurations_[application_] = *entries[row].configuration;
}
std::size_t LaunchMenu::selected() const {
    return depth_ == 0 ? application_ : paths_[application_][depth_ - 1];
}
std::size_t LaunchMenu::row_count() const {
    if (depth_ == 0)
        return choices_.size();
    const auto &entries = page_entries();
    return entries.empty() ? choices_[application_].configurations.size() : entries.size();
}
std::string_view LaunchMenu::row_name(std::size_t row) const {
    if (depth_ == 0)
        return choices_.at(row).name;
    const auto &choice = choices_[application_];
    if (choice.entries.empty())
        return choice.configurations.at(row);
    const auto &entry = page_entries().at(row);
    return entry.name.empty() ? std::string_view(choice.configurations[*entry.configuration]) : entry.name;
}
std::string_view LaunchMenu::row_text(std::size_t row) const {
    if (row >= row_count())
        throw std::out_of_range("Unknown menu row");
    if (depth_ == 0)
        return choices_[row].description;
    const auto &entries = page_entries();
    return entries.empty() ? std::string_view{} : entries[row].text;
}
const std::shared_ptr<const RgbaImage> &LaunchMenu::row_preview(std::size_t row) const {
    if (row >= row_count())
        throw std::out_of_range("Unknown menu row");
    if (depth_ == 0)
        return choices_[row].preview;
    const auto &entries = page_entries();
    return entries.empty() ? no_preview : entries[row].preview;
}
std::string_view LaunchMenu::page_title() const {
    if (depth_ == 0)
        return {};
    if (depth_ == 1)
        return choices_[application_].name;
    const auto *page = &choices_[application_].entries;
    for (std::size_t level = 0; level + 2 < depth_; ++level)
        page = &(*page)[paths_[application_][level]].entries;
    return (*page)[paths_[application_][depth_ - 2]].name;
}
std::string_view LaunchMenu::description() const {
    return choices_[application_].description;
}
void LaunchMenu::show_configurations(LaunchSelection selection) {
    const auto &choice = choices_.at(selection.application);
    if (!known_configuration(choice, selection.configuration))
        throw std::out_of_range("Unknown application configuration");
    application_ = selection.application;
    configurations_[application_] = selection.configuration;
    auto &path = paths_[application_];
    if (choice.configurations.empty())
        depth_ = 0;
    else if (choice.entries.empty()) {
        path = {selection.configuration};
        depth_ = 1;
    } else {
        std::vector<std::size_t> found;
        if (find_path(choice.entries, selection.configuration, found))
            path = std::move(found);
        else
            path.resize(1);
        depth_ = path.size();
    }
    overlay_.reset();
    settle_pointer_ = true;
}
bool LaunchMenu::shows(FooterButton button) const {
    return button == FooterButton::exit || depth_ > 0 || launcher_ == LauncherButton::every_page;
}
MenuLayout LaunchMenu::layout(Vec2 viewport) const {
    return MenuLayout(viewport, row_count());
}
std::optional<ui::CardOverlayLayout> LaunchMenu::overlay(Vec2 viewport) const {
    if (!overlay_)
        return std::nullopt;
    const auto menu_layout = layout(viewport);
    const Input none;
    ui::FrameState state;
    const ui::Frame frame(none, sizes(), menu_layout.scale, state);
    return ui::card_overlay_layout(frame, menu_layout.card(*overlay_ % MenuLayout::page_size), viewport,
                                   row_text(*overlay_));
}
std::optional<LaunchSelection> LaunchMenu::overlay_selection() const {
    if (!overlay_)
        return std::nullopt;
    const std::size_t row = *overlay_;
    if (depth_ == 0) {
        if (choices_[row].configurations.empty())
            return LaunchSelection{row, 0};
        return std::nullopt;
    }
    const auto &entries = page_entries();
    if (entries.empty())
        return LaunchSelection{application_, row};
    if (const auto configuration = entries[row].configuration)
        return LaunchSelection{application_, *configuration};
    return std::nullopt;
}
std::optional<LaunchSelection> LaunchMenu::start() {
    if (depth_ == 0) {
        if (choices_[application_].configurations.empty())
            return LaunchSelection{application_, 0};
        depth_ = 1;
        overlay_.reset();
        return std::nullopt;
    }
    const auto &entries = page_entries();
    if (!entries.empty()) {
        const auto &entry = entries[selected()];
        if (!entry.configuration) {
            // A card that opens a page goes down to it, where the path remembers its card; a card
            // that only informs keeps the focus and shows its text.
            if (entry.entries.empty()) {
                overlay_ = selected();
                return std::nullopt;
            }
            if (paths_[application_].size() == depth_++)
                paths_[application_].push_back(0);
            highlight(selected());
            overlay_.reset();
            return std::nullopt;
        }
        configurations_[application_] = *entry.configuration;
    }
    depth_ = 0;
    overlay_.reset();
    return LaunchSelection{application_, configuration()};
}
std::optional<LaunchSelection> LaunchMenu::update(const Input &frame, Vec2 viewport, std::string_view error) {
    // A new message starts at its first line; the wheel scrolls one that does not fit.
    if (error != error_text_) {
        error_text_ = error;
        error_first_line_ = 0;
    }
    const auto panel = error_panel::update(frame, error, viewport, std::nullopt, error_first_line_);
    error_closed_ = panel.close;
    took_click_ = panel.close;
    error_first_line_ = panel.first_line;
    // After show_configurations the pointer is wherever the session left it; it counts as
    // resting there, so it does not hover away the configuration that ran. Movement is the
    // real pointer's: the panel coming or going moves nothing.
    const bool pointer_moved = !settle_pointer_ && frame.mouse != real_pointer_;
    settle_pointer_ = false;
    real_pointer_ = frame.mouse;
    // Over the error panel the pointer is the panel's: for the menu it is off the window and
    // did not click, so no card or button below the panel reacts to it.
    Input input = frame;
    if (panel.captured) {
        input.mouse = {-1, -1};
        input.clicked = false;
        input.fingers.clear();
    }
    const Actions<> actions = ui_actions(input);
    pointer_ = actions.point.position;
    if (depth_ > 0 && actions[UiAction::menu].started) {
        --depth_;
        overlay_.reset();
        return std::nullopt;
    }
    const auto rows = row_count();
    const auto menu_layout = layout(viewport);
    const std::size_t page_size = MenuLayout::page_size, columns = menu_layout.columns;
    // Left and right step through the list, across the page edges; up and down move a row of the
    // grid within the page. A move shows the overlay of the card it reaches.
    bool keyed = false;
    const auto move_to = [&](std::size_t row) {
        highlight(row);
        overlay_ = row;
        keyed = true;
    };
    const std::size_t at = selected();
    if (actions[UiAction::right].started)
        move_to((at + 1) % rows);
    else if (actions[UiAction::left].started)
        move_to((at + rows - 1) % rows);
    else if (actions[UiAction::down].started) {
        if (at % page_size + columns < page_size && at + columns < rows)
            move_to(at + columns);
        else
            move_to(at);
    } else if (actions[UiAction::up].started)
        move_to(at % page_size >= columns ? at - columns : at);
    const std::size_t first = page() * page_size;
    const auto card_at = [&](Vec2 point) -> std::optional<std::size_t> {
        const auto slot = menu_layout.slot_at(point);
        if (slot && *slot < page_size && first + *slot < rows)
            return first + *slot;
        return std::nullopt;
    };
    const auto on_overlay = [&](Vec2 point) {
        const auto parts = overlay(viewport);
        return parts && parts->panel.contains(point);
    };
    const bool touch = actions.device == Device::touch;
    // The mouse shows the overlay of the card under it, and keeps it while over the overlay. A
    // resting pointer must not undo keyboard navigation on the next frame.
    if (pointer_moved && !keyed && !touch && !on_overlay(pointer_)) {
        if (const auto card = card_at(pointer_)) {
            highlight(*card);
            overlay_ = *card;
        } else
            overlay_.reset();
    }
    bool confirm = actions[UiAction::confirm].started;
    if (actions.point.started) {
        const Vec2 point = actions.point.position;
        const auto hit = [&](const ui::Rect &rect) {
            const bool on = rect.contains(point);
            took_click_ = took_click_ || on;
            return on;
        };
        // The page arrows first: they lie over the overlay where it reaches them, and are drawn
        // over it. Then the overlay: it lies over the cards beside its own and, in a small window,
        // the top bar, and is drawn over them.
        const std::size_t last = (menu_layout.pages - 1) * page_size;
        if (menu_layout.pages > 1 && hit(menu_layout.previous_page)) {
            highlight(first == 0 ? last : first - page_size);
            overlay_.reset();
            return std::nullopt;
        }
        if (menu_layout.pages > 1 && hit(menu_layout.next_page)) {
            highlight(first == last ? 0 : first + page_size);
            overlay_.reset();
            return std::nullopt;
        }
        if (on_overlay(point)) {
            took_click_ = true;
            highlight(*overlay_);
            return start();
        }
        if (hit(menu_layout.exit_button)) {
            exit_requested_ = true;
            return std::nullopt;
        }
        if (shows(FooterButton::launcher) && hit(menu_layout.launcher_button)) {
            // The launcher's own menu goes back to the list; a nested menu leaves through its owner.
            if (launcher_ == LauncherButton::every_page)
                launcher_requested_ = true;
            else
                depth_ = 0;
            overlay_.reset();
            return std::nullopt;
        }
        if (const auto card = card_at(point)) {
            // A mouse starts the card it clicks; touch has no hover, so a first tap shows the
            // overlay, and a tap on that starts it.
            took_click_ = true;
            highlight(*card);
            overlay_ = *card;
            confirm = confirm || !touch;
        } else if (touch)
            overlay_.reset();
    }
    if (!confirm)
        return std::nullopt;
    return start();
}
void LaunchMenu::draw(Runtime &runtime, std::string_view error,
                      const std::function<void(Runtime &, ui::Rect)> &picture) const {
    const Vec2 viewport = runtime.camera.viewport;
    const auto layout = this->layout(viewport);
    const float scale = layout.scale;
    // The launcher's sizes, so drawing and picking agree, in the colors of the Runtime's theme.
    ui::Theme look = sizes();
    look.colors = ui::overlay_theme(runtime).colors;
    runtime.begin();
    Input input;
    input.mouse = pointer_; // the hover look; update() has acted on the input already
    ui::FrameState state;
    ui::Frame frame(input, look, scale, state, &runtime);
    const auto parts = overlay(viewport);
    // The cards under the overlay do not light under the pointer that is on the overlay.
    frame.cover(parts ? parts->panel : ui::Rect{});

    // A control under the overlay does not light: the pointer there is the overlay's. The page
    // arrows lie over it, so they light under the pointer.
    const auto lit = [&](const ui::Rect &rect) {
        return rect.contains(pointer_) && !(parts && parts->panel.contains(pointer_));
    };
    const auto arrow_lit = [&](const ui::Rect &rect) { return rect.contains(pointer_); };
    const float text_y = layout.top_bar.center().y;
    if (shows(FooterButton::launcher))
        ui::draw_text_button(runtime, look, layout.launcher_button, "< LAUNCHER", scale,
                             lit(layout.launcher_button));
    else
        ui::draw_text(
            runtime, look, ui::TextRole::heading, heading_,
            {layout.top_bar.left(), text_y - ui::text_height(look, ui::TextRole::heading) * scale / 2}, scale,
            look.colors.bright);
    const auto title = page_title();
    ui::draw_text(runtime, look, ui::TextRole::heading, title,
                  Vec2{layout.top_bar.center().x -
                           ui::drawn_text_width(runtime, look, ui::TextRole::heading, title) * scale / 2,
                       text_y - ui::text_height(look, ui::TextRole::heading) * scale / 2},
                  scale, look.colors.bright);
    ui::draw_icon_text_button(runtime, look, layout.exit_button, ui::Icon::close, "EXIT", scale,
                              lit(layout.exit_button));

    const Color plain{0, 0, 0, 0};
    const auto accent = [&](std::size_t row) {
        return depth_ == 0 ? choices_[row].accent.value_or(plain) : plain;
    };
    const std::size_t first = page() * MenuLayout::page_size;
    for (std::size_t slot = 0; slot < MenuLayout::page_size && first + slot < row_count(); ++slot) {
        const std::size_t row = first + slot;
        ui::picture_card(frame, layout.card(slot), row_preview(row), row_name(row), row_text(row),
                         accent(row), row == selected(), "launcher.card");
    }
    if (layout.pages > 1) {
        for (std::size_t page = 0; page < layout.pages; ++page) {
            const float radius = dot_radius * scale;
            ui::draw_frame(
                runtime, {layout.dot(page) - Vec2{radius, radius}, Vec2{radius, radius} * 2},
                {.fill = page == this->page() ? look.colors.accent : look.colors.dim, .radius = dot_radius},
                scale);
        }
    }
    if (parts) {
        frame.cover({});
        const std::size_t row = *overlay_;
        const auto &entries = page_entries();
        // What starting the card does: open a page (an application with configurations, or a
        // card with cards of its own), start, or nothing for a card that only informs.
        const bool opens = entries.empty() ? depth_ == 0 && !choices_[row].configurations.empty()
                                           : !entries[row].entries.empty();
        const bool informs = !entries.empty() && !entries[row].configuration && entries[row].entries.empty();
        static const std::shared_ptr<const RgbaImage> no_still;
        ui::card_overlay(frame, layout.card(row % MenuLayout::page_size), viewport,
                         picture ? no_still : row_preview(row), row_name(row), row_text(row), accent(row),
                         informs ? "NOTHING TO START"
                         : opens ? "OPENS ITS PAGE"
                                 : "ENTER OR A STARTS",
                         "launcher.overlay");
        // In a low window or under a long text the slot can shrink to nothing; then nothing plays.
        if (picture && parts->picture.size.x > 0 && parts->picture.size.y > 0)
            picture(runtime, parts->picture);
    }
    // Over the overlay, as update() gives them the click there.
    if (layout.pages > 1) {
        ui::draw_text_button(runtime, look, layout.previous_page, "<", scale,
                             arrow_lit(layout.previous_page));
        ui::draw_text_button(runtime, look, layout.next_page, ">", scale, arrow_lit(layout.next_page));
    }
    // Last, so the panel covers what it overlaps, as update() gives it the pointer there.
    error_panel::draw(runtime, error, real_pointer_, std::nullopt,
                      error == error_text_ ? error_first_line_ : 0);
    runtime.end();
}
SessionHost::SessionHost(std::vector<ApplicationRegistration> applications)
    : applications_(std::move(applications)) {
    LaunchMenu validate(choices());
    for (const auto &application : applications_)
        if (!application.create)
            throw std::invalid_argument("Missing application factory");
}
std::vector<LaunchChoice> SessionHost::choices() const {
    std::vector<LaunchChoice> result;
    for (const auto &application : applications_)
        result.push_back(menu_choice(application.choice, application.theme));
    return result;
}
void SessionHost::refresh(std::size_t application, LaunchMenu &menu) {
    auto &entry = applications_.at(application);
    if (!entry.refresh)
        return;
    LaunchChoice choice = entry.refresh();
    // The menu validates first, so a choice it refuses changes neither.
    menu.replace_choice(application, menu_choice(choice, entry.theme));
    entry.choice = std::move(choice);
    if (preview_selection_ && preview_selection_->application == application)
        release_preview();
}
void SessionHost::start(LaunchSelection selection, Camera2D &camera) {
    const auto &entry = applications_.at(selection.application);
    if (!known_configuration(entry.choice, selection.configuration))
        throw std::out_of_range("Unknown application configuration");
    release_preview();
    auto next_camera = camera;
    auto next = entry.create(next_camera, selection.configuration);
    if (!next)
        throw std::runtime_error("Application factory returned no session");
    session_ = std::move(next);
    selection_ = selection;
    camera = next_camera;
    fresh_ = true;
}
void SessionHost::return_to_menu() {
    session_.reset();
    selection_.reset();
    fresh_ = false;
}
void SessionHost::advance(double elapsed, const Input &input, Camera2D &camera) {
    if (!session_)
        return;
    if (fresh_) {
        session_->advance(0, {}, camera);
        fresh_ = false;
    } else
        session_->advance(elapsed, input, camera);
}
namespace {
/// The overlay's picture slot is 16:9: a preview sees the largest such window in `window`.
Vec2 preview_viewport(Vec2 window) {
    const float height = std::min(window.y, window.x * 9 / 16);
    return {height * 16 / 9, height};
}
} // namespace
void SessionHost::release_preview() {
    preview_.reset();
    preview_selection_.reset();
    preview_frames_ = 0;
}
void SessionHost::preview(std::optional<LaunchSelection> card, double elapsed, const Camera2D &camera) {
    if (session_)
        return;
    const bool same = card && preview_selection_ && card->application == preview_selection_->application &&
                      card->configuration == preview_selection_->configuration;
    if (!same) {
        // The last card's preview goes first, so two previews never coexist.
        release_preview();
        if (!card)
            return;
        const auto &entry = applications_.at(card->application);
        if (!known_configuration(entry.choice, card->configuration))
            throw std::out_of_range("Unknown application configuration");
        auto view = camera;
        view.viewport = preview_viewport(camera.viewport);
        const auto &create = entry.preview ? entry.preview : entry.create;
        // A preview is decoration: a factory that fails keeps the card's still, as one that
        // opts out does, and is not asked again until the focus comes back. Starting the card
        // shows the failure.
        preview_selection_ = card;
        try {
            preview_ = create(view, card->configuration);
        } catch (const std::exception &) {
            preview_.reset();
        }
        preview_camera_ = view;
        return;
    }
    if (!preview_)
        return;
    preview_camera_.viewport = preview_viewport(camera.viewport);
    preview_->advance(preview_frames_ == 0 ? 0 : elapsed, {}, preview_camera_);
    ++preview_frames_;
}
void SessionHost::draw_preview(Runtime &runtime, ui::Rect picture) {
    if (!preview_ready() || !(picture.size.x > 0 && picture.size.y > 0))
        return;
    const auto &theme = applications_[preview_selection_->application].theme;
    const ui::Theme menu_theme = runtime.theme();
    if (theme)
        runtime.set_theme(*theme);
    try {
        runtime.draw_into(picture, preview_camera_, [&] { preview_->render(runtime); });
    } catch (...) {
        runtime.set_theme(menu_theme);
        throw;
    }
    runtime.set_theme(menu_theme);
}
SessionStep SessionHost::step(double elapsed, const Input &input, Camera2D &camera, LaunchMenu &menu) {
    if (!session_)
        return SessionStep::menu;
    advance(elapsed, input, camera);
    const SessionRequest request = session_->request();
    if (request == SessionRequest::exit)
        return SessionStep::exit;
    if (request != SessionRequest::menu && request != SessionRequest::configurations)
        return SessionStep::running;
    const auto ran = selection_;
    // Destroyed before the menu draws, so a session never coexists with the next one.
    return_to_menu();
    if (!ran)
        return SessionStep::menu;
    refresh(ran->application, menu);
    if (request == SessionRequest::configurations)
        menu.show_configurations(
            {ran->application,
             clamped_configuration(applications_[ran->application].choice, ran->configuration)});
    return SessionStep::menu;
}
namespace {
/// The state of one run_launcher() between frames. On the heap and owned by the frame step,
/// because a browser calls the step after run_launcher() was left (detail::run_frames).
class LauncherLoop {
  public:
    LauncherLoop(Runtime &runtime, std::vector<ApplicationRegistration> applications,
                 std::optional<LaunchSelection> initial, int frame_limit, LauncherBindings bindings)
        : restore_{runtime, runtime.theme()}, themes_(themes_of(applications)),
          host_(std::move(applications)), menu_(host_.choices()), bindings_(bindings),
          frame_limit_(frame_limit) {
        if (initial) {
            host_.start(*initial, runtime.camera);
            apply_theme();
        }
        previous_ = Clock::now();
    }

    /// One frame: poll, switch, advance, draw. False when the run ends.
    bool frame(int &frames) {
        Runtime &runtime = restore_.runtime;
        if (!runtime.poll(host_.session() ? host_.session()->close_on_escape()
                                          : bindings_.escape_closes_menu))
            return false;
        const auto now = Clock::now();
        const double elapsed = std::chrono::duration<double>(now - previous_).count();
        previous_ = now;
        bool switched = false;
        if (host_.session() && menu_requested(bindings_, runtime)) {
            const auto ran = host_.selection();
            host_.return_to_menu();
            if (ran)
                host_.refresh(ran->application, menu_);
            switched = true;
        } else if (!host_.session()) {
            const bool listing = !menu_.configuring();
            const auto selection = menu_.update(runtime.input(), runtime.camera.viewport);
            // A card that opened its configuration page shows the application's choice anew.
            if (listing && menu_.configuring())
                host_.refresh(menu_.application(), menu_);
            // Presentation only, through the run's SoundSettings (Audio::apply()): silent while
            // sound or UI sounds are off, and the simulation never waits for it. One UI sound a
            // frame: a start outranks the click that made it, and a click the overlay it shows.
            const auto overlay = menu_.overlay_card();
            const bool hovered = overlay && overlay != overlay_seen_;
            overlay_seen_ = overlay;
            if (runtime.audio().settings().ui) {
                if (selection)
                    runtime.audio().play(sounds::ui::start());
                else if (menu_.took_click())
                    runtime.audio().play(sounds::ui::click());
                else if (hovered)
                    runtime.audio().play(sounds::ui::hover());
            }
            if (selection) {
                host_.start(*selection, runtime.camera);
                switched = true;
            } else
                host_.preview(menu_.overlay_selection(), elapsed, runtime.camera);
        }
        if (menu_.exit_requested())
            return false;
        // World construction must not accrue catch-up simulation time.
        if (switched)
            previous_ = Clock::now();
        if (host_.session()) {
            const SessionStep step = host_.step(elapsed, runtime.input(), runtime.camera, menu_);
            if (step == SessionStep::exit)
                return false;
            if (step == SessionStep::menu)
                switched = true;
        }
        if (switched)
            apply_theme();
        if (host_.session())
            host_.session()->render(runtime);
        else if (host_.preview_ready())
            menu_.draw(runtime, {},
                       [this](Runtime &target, ui::Rect picture) { host_.draw_preview(target, picture); });
        else
            menu_.draw(runtime);
        if (switched || !last_title_ || now - *last_title_ > title_refresh) {
            runtime.title(host_.session() ? host_.session()->title() : std::string(launcher_window_title));
            last_title_ = now;
        }
        return ++frames != frame_limit_;
    }

  private:
    using Clock = std::chrono::steady_clock;
    /// Titles change only on transitions; the periodic refresh covers a session whose title
    /// changes on its own without asking the window manager every frame.
    static constexpr auto title_refresh = std::chrono::milliseconds(500);

    /// Gives the launcher's theme back when the loop ends, by an exception too. The first
    /// member, so the session (in `host_`) is destroyed before.
    struct ThemeRestore {
        Runtime &runtime;
        const ui::Theme theme;
        ~ThemeRestore() { runtime.set_theme(theme); }
    };

    static std::vector<std::optional<ui::Theme>>
    themes_of(const std::vector<ApplicationRegistration> &applications) {
        std::vector<std::optional<ui::Theme>> themes;
        themes.reserve(applications.size());
        for (const auto &application : applications)
            themes.push_back(application.theme);
        return themes;
    }

    /// The launcher draws in the theme the Runtime had when run_launcher() started; a running
    /// application in its own, when it registered one. Set on transitions only, so a session
    /// may change it while it runs.
    void apply_theme() {
        const auto selection = host_.selection();
        const std::optional<ui::Theme> *theme = selection ? &themes_.at(selection->application) : nullptr;
        restore_.runtime.set_theme(theme && *theme ? **theme : restore_.theme);
    }

    ThemeRestore restore_;
    std::vector<std::optional<ui::Theme>> themes_;
    SessionHost host_;
    LaunchMenu menu_;
    LauncherBindings bindings_;
    int frame_limit_;
    Clock::time_point previous_{};
    /// The card whose overlay the menu showed last frame, so that only reaching a new one hovers.
    std::optional<std::size_t> overlay_seen_{};
    std::optional<Clock::time_point> last_title_; // empty until the first frame sets it
};
} // namespace

int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,
                 std::optional<LaunchSelection> initial, int frame_limit, LauncherBindings bindings) {
    if (frame_limit < 0)
        throw std::invalid_argument("Negative frame limit");
    // Shared, because std::function copies its target. Moved in, so the step is the only
    // owner: on the web this function is never left, and a copy here would keep the loop
    // (and its session) alive after the browser ends it.
    auto loop =
        std::make_shared<LauncherLoop>(runtime, std::move(applications), initial, frame_limit, bindings);
    return detail::run_frames([loop = std::move(loop)](int &frames) { return loop->frame(frames); });
}
} // namespace kinetra
