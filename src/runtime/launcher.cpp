#include <algorithm>
#include <chrono>
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/detail/frame_loop.h>
#include <kinetra/runtime/error_view.h>
#include <kinetra/runtime/launcher.h>
#include <kinetra/runtime/sound.h>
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
constexpr Vec2 preview_size{270, 214};
constexpr Vec2 preview_inset{10, 10};
/// Half the size of a row of the list, and the width of an application's stripe on its row, in
/// panel pixels.
constexpr Vec2 row_half_size{140, 16};
constexpr float row_stripe_width = 3;
constexpr Vec2 image_slot{250, 140};
constexpr float panel_gap = 18;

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

/// Appends to `path` the rows that lead to the row of `entries` that starts `configuration`,
/// the first in reading order; false, with `path` as it was, when no row starts it.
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

/// The panel beside the list, in panel pixels from `origin`, framed as a panel of the theme.
void draw_panel_box(Runtime &runtime, Vec2 origin, float scale) {
    ui::draw_frame(runtime, {origin, preview_size * scale}, ui::panel_frame(ui::overlay_theme(runtime)),
                   scale);
}

/// Draws up to `lines` lines of `text` from `at` (panel pixels from `origin`), wrapped to the
/// panel's width.
void draw_wrapped(Runtime &runtime, std::string_view text, Vec2 origin, Vec2 at, float scale, int lines) {
    // Keep the panel size fixed as choices change, preferring word boundaries and honoring
    // explicit line breaks; a line holds one character at least, so drawing moves forward.
    for (int row = 0; row < lines && !text.empty(); ++row) {
        const auto line_end = std::min(text.find('\n'), text.size());
        auto length = fitting_prefix(text.substr(0, line_end), image_slot.x).size();
        if (length == 0 && line_end > 0)
            font::next_code_point(text, length);
        if (length < line_end && text[length] != ' ') {
            const auto space = text.rfind(' ', length);
            if (space != 0 && space != std::string_view::npos)
                length = space;
        }
        draw_text(runtime, text.substr(0, length), origin + at * scale, scale,
                  ui::overlay_theme(runtime).colors.text);
        text.remove_prefix(length);
        while (text.starts_with(' '))
            text.remove_prefix(1);
        if (text.starts_with('\n'))
            text.remove_prefix(1);
        at.y += 11;
    }
}

void draw_preview(Runtime &runtime, const LaunchChoice &choice, Vec2 origin, float scale) {
    draw_panel_box(runtime, origin, scale);
    Vec2 description_origin = preview_inset;
    if (choice.preview) {
        const float units = scale / runtime.camera.pixels_per_unit;
        const Vec2 pixels{static_cast<float>(choice.preview->width()),
                          static_cast<float>(choice.preview->height())};
        const Vec2 size = pixels * std::min(image_slot.x / pixels.x, image_slot.y / pixels.y);
        runtime.renderer().image(
            choice.preview,
            runtime.camera.screen_to_world(origin + (preview_inset + (image_slot - size) / 2) * scale),
            size * units);
        description_origin.y += image_slot.y + preview_inset.y;
    }
    draw_wrapped(runtime, choice.description, origin, description_origin, scale, 4);
}

/// The preview card of a page's highlighted row, named `title`: a card with the row's text, and
/// below it the row's picture, fitted into what the text leaves of the panel.
void draw_card(Runtime &runtime, std::string_view title, const LaunchEntry &entry, Vec2 origin, float scale) {
    Input input;
    input.mouse = {-1, -1}; // the card only shows; nothing on it answers the pointer
    const ui::Theme &theme = ui::overlay_theme(runtime);
    ui::FrameState state;
    ui::Frame frame(input, theme, scale, state, &runtime);
    const ui::Rect rect{origin, preview_size * scale};
    ui::card(frame, rect, title, entry.text, {});
    if (!entry.preview)
        return;
    const float top = rect.top() + ui::card_height(frame, rect.size.x, title, entry.text);
    const Vec2 slot{image_slot.x * scale, rect.bottom() - preview_inset.y * scale - top};
    if (slot.y <= 0)
        return;
    const Vec2 pixels{static_cast<float>(entry.preview->width()),
                      static_cast<float>(entry.preview->height())};
    const Vec2 size = pixels * std::min(slot.x / pixels.x, slot.y / pixels.y);
    const Vec2 corner = Vec2{rect.left() + preview_inset.x * scale, top} + (slot - size) / 2;
    runtime.renderer().image(entry.preview, runtime.camera.screen_to_world(corner),
                             size / runtime.camera.pixels_per_unit);
}

/// Whether `sections` hold each kind at most once, in the order of LaunchSectionKind.
bool ordered(const std::vector<LaunchSection> &sections) {
    for (std::size_t i = 0; i < sections.size(); ++i)
        if (sections[i].kind > LaunchSectionKind::build ||
            (i > 0 && sections[i].kind <= sections[i - 1].kind))
            return false;
    return true;
}

const std::vector<LaunchEntry> no_entries;

/// Whether UiAction::menu asks to leave the running session this frame.
bool menu_requested(const LauncherBindings &bindings, const Runtime &runtime) {
    return bindings.menu_action && runtime.actions()[UiAction::menu].started;
}
} // namespace

std::string_view section_name(LaunchSectionKind kind) {
    switch (kind) {
    case LaunchSectionKind::learn:
        return "LEARN";
    case LaunchSectionKind::play:
        return "PLAY";
    case LaunchSectionKind::build:
        return "BUILD";
    }
    throw std::invalid_argument("Unknown launcher section");
}

MenuLayout::MenuLayout(Vec2 viewport, std::size_t rows) : MenuLayout(viewport, rows, false) {
}

MenuLayout::MenuLayout(Vec2 viewport, std::size_t rows, bool with_preview)
    : visible_rows(std::min(rows, page_size)) {
    if (!finite(viewport) || viewport.x <= 0 || viewport.y <= 0)
        throw std::invalid_argument("Invalid menu viewport");
    const Vec2 list{300, 130.f + static_cast<float>(visible_rows * 40)};
    Vec2 bounds = list;
    Vec2 list_offset{}, preview_offset{};
    if (with_preview && viewport.x >= viewport.y) {
        bounds = {list.x + panel_gap + preview_size.x, std::max(list.y, preview_size.y)};
        list_offset.y = (bounds.y - list.y) / 2;
        preview_offset = {list.x + panel_gap, (bounds.y - preview_size.y) / 2};
    } else if (with_preview) {
        bounds.y += panel_gap + preview_size.y;
        preview_offset = {(list.x - preview_size.x) / 2, list.y + panel_gap};
    }
    scale = std::min({2.f, viewport.x / (bounds.x + 20), viewport.y / (bounds.y + 20)});
    const Vec2 group_origin = (viewport - bounds * scale) / 2;
    origin = group_origin + list_offset * scale;
    if (with_preview)
        preview_origin = group_origin + preview_offset * scale;
}
Vec2 MenuLayout::footer_center(float x) const {
    return origin + Vec2{x, 110.f + static_cast<float>(visible_rows * 40)} * scale;
}
Aabb MenuLayout::footer_bounds() const {
    const float y = footer_center(0).y; // every footer button sits at the same height
    return {{origin.x, y - 14 * scale}, {origin.x + 300 * scale, y + 14 * scale}};
}
bool MenuLayout::footer_contains(Vec2 point, float x) const {
    const auto offset = point - footer_center(x);
    return std::abs(offset.x) <= footer_half_width * scale && std::abs(offset.y) <= 14 * scale;
}
Vec2 MenuLayout::row_center(std::size_t index) const {
    return origin + Vec2{150, 80.f + static_cast<float>(index * 40)} * scale;
}
bool MenuLayout::contains(std::size_t index, Vec2 point) const {
    const auto offset = point - row_center(index);
    return std::abs(offset.x) <= 140 * scale && std::abs(offset.y) <= 16 * scale;
}
LaunchMenu::LaunchMenu(std::vector<LaunchChoice> choices, std::string heading, LauncherButton launcher)
    : choices_(std::move(choices)), heading_(std::move(heading)), launcher_(launcher) {
    if (choices_.empty())
        throw std::invalid_argument("Launcher requires at least one application");
    for (auto &choice : choices_) {
        if (choice.name.empty() ||
            (choice.configurations.empty() ? choice.default_configuration != 0
                                           : choice.default_configuration >= choice.configurations.size()))
            throw std::invalid_argument("Invalid launcher name or default configuration");
        if (!choice.sections.empty()) {
            if (choice.configurations.empty() || !choice.entries.empty() || !ordered(choice.sections))
                throw std::invalid_argument("Invalid launcher sections for " + choice.name);
            // A section is a row that opens its page; checked below as any entries are.
            for (const auto &section : choice.sections)
                if (!section.entries.empty())
                    choice.entries.push_back({.name = std::string(section_name(section.kind)),
                                              .entries = section.entries,
                                              .text = section.text});
        }
        if (!choice.entries.empty() &&
            (choice.configurations.empty() || !valid_entries(choice.entries, choice.configurations.size())))
            throw std::invalid_argument("Invalid launcher entries for " + choice.name);
        configurations_.push_back(choice.default_configuration);
        std::vector<std::size_t> path;
        if (choice.entries.empty()) {
            if (!choice.configurations.empty())
                path.push_back(choice.default_configuration);
        } else if (!find_path(choice.entries, choice.default_configuration, path))
            path.push_back(0);
        paths_.push_back(std::move(path));
        has_previews_ = has_previews_ || static_cast<bool>(choice.preview);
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
bool LaunchMenu::page_has_text() const {
    return std::ranges::any_of(page_entries(),
                               [](const LaunchEntry &entry) { return !entry.text.empty() || entry.preview; });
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
    const auto &entries = page_entries();
    return entries.empty() ? std::string_view{} : entries[row].text;
}
std::string_view LaunchMenu::page_title() const {
    if (depth_ == 0)
        return {};
    if (depth_ == 1)
        return "SELECT CONFIGURATION";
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
    settle_pointer_ = true;
}
std::optional<float> LaunchMenu::footer_x(FooterButton button) const {
    const bool launcher = depth_ > 0 || launcher_ == LauncherButton::every_page;
    const bool paged = row_count() > MenuLayout::page_size;
    if (!paged && (button == FooterButton::previous || button == FooterButton::next))
        return std::nullopt;
    // Leaving on the left, paging on the right: LAUNCHER (or BACK), EXIT, PREVIOUS, NEXT, so the
    // button that goes up a page never stands between the two that turn one.
    if (!launcher) {
        if (button == FooterButton::launcher)
            return std::nullopt;
        if (!paged)
            return 150.f; // EXIT alone, in the middle
        // The three slots of a 300-pixel footer.
        return button == FooterButton::exit ? 50.f : button == FooterButton::previous ? 150.f : 250.f;
    }
    if (!paged)
        return button == FooterButton::launcher ? 100.f : 200.f;
    // Four slots, a quarter of the footer each.
    const auto slot = button == FooterButton::launcher   ? 0.f
                      : button == FooterButton::exit     ? 1.f
                      : button == FooterButton::previous ? 2.f
                                                         : 3.f;
    return 37.5f + 75.f * slot;
}
MenuLayout LaunchMenu::layout(Vec2 viewport) const {
    return MenuLayout(viewport, row_count(), depth_ == 0 ? has_previews_ : page_has_text());
}
std::optional<LaunchSelection> LaunchMenu::update(const Input &frame, Vec2 viewport, std::string_view error) {
    // A new message starts at its first line; the wheel scrolls one that does not fit.
    if (error != error_text_) {
        error_text_ = error;
        error_first_line_ = 0;
    }
    const auto panel =
        error_panel::update(frame, error, viewport, layout(viewport).footer_bounds(), error_first_line_);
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
    // did not click, so no row or button below the panel reacts to it.
    Input input = frame;
    if (panel.captured) {
        input.mouse = {-1, -1};
        input.clicked = false;
    }
    const Actions<> actions = ui_actions(input);
    pointer_ = actions.point.position;
    if (depth_ > 0 && actions[UiAction::menu].started) {
        --depth_;
        return std::nullopt;
    }
    const auto rows = row_count();
    const bool down = actions[UiAction::down].started, up = actions[UiAction::up].started;
    if (down)
        highlight((selected() + 1) % rows);
    if (up)
        highlight((selected() + rows - 1) % rows);
    const auto menu_layout = layout(viewport);
    const auto first = selected() / MenuLayout::page_size * MenuLayout::page_size;
    // A resting pointer must not undo keyboard navigation on the next frame.
    if (pointer_moved && !down && !up) {
        for (std::size_t i = 0; i < menu_layout.visible_rows && first + i < rows; ++i)
            if (menu_layout.contains(i, actions.point.position)) {
                highlight(first + i);
                break;
            }
    }
    bool confirm = actions[UiAction::confirm].started;
    if (actions.point.started) {
        const auto on = [&](FooterButton button) {
            const auto x = footer_x(button);
            const bool hit = x && menu_layout.footer_contains(actions.point.position, *x);
            took_click_ = took_click_ || hit;
            return hit;
        };
        if (on(FooterButton::exit)) {
            exit_requested_ = true;
            return std::nullopt;
        }
        if (on(FooterButton::launcher)) {
            // The launcher's own menu goes back a page; a nested menu leaves through its owner.
            if (launcher_ == LauncherButton::every_page)
                launcher_requested_ = true;
            else
                --depth_;
            return std::nullopt;
        }
        if (on(FooterButton::previous)) {
            highlight(first == 0 ? (rows - 1) / MenuLayout::page_size * MenuLayout::page_size
                                 : first - MenuLayout::page_size);
            return std::nullopt;
        }
        if (on(FooterButton::next)) {
            highlight(first + MenuLayout::page_size < rows ? first + MenuLayout::page_size : 0);
            return std::nullopt;
        }
        for (std::size_t i = 0; i < menu_layout.visible_rows && first + i < rows; ++i)
            if (menu_layout.contains(i, actions.point.position)) {
                highlight(first + i);
                took_click_ = true;
                confirm = true;
                break;
            }
    }
    if (!confirm)
        return std::nullopt;
    if (depth_ == 0) {
        if (choices_[application_].configurations.empty())
            return LaunchSelection{application_, 0};
        depth_ = 1;
        return std::nullopt;
    }
    const auto &entries = page_entries();
    if (!entries.empty()) {
        const auto &entry = entries[selected()];
        if (!entry.configuration) {
            // A row that opens a page goes down to it, where the path remembers its row; a row
            // that only informs is already highlighted, which shows its text.
            if (!entry.entries.empty()) {
                if (paths_[application_].size() == depth_++)
                    paths_[application_].push_back(0);
                highlight(selected());
            }
            return std::nullopt;
        }
        configurations_[application_] = *entry.configuration;
    }
    depth_ = 0;
    return LaunchSelection{application_, configuration()};
}
void LaunchMenu::draw(Runtime &runtime, std::string_view error) const {
    const auto layout = this->layout(runtime.camera.viewport);
    const ui::Theme &theme = ui::overlay_theme(runtime);
    runtime.begin();
    draw_text(runtime, heading_, layout.origin + Vec2{10, 10} * layout.scale, layout.scale * 3,
              theme.colors.bright);
    if (depth_ > 0)
        draw_text(runtime, page_title(), layout.origin + Vec2{10, 44} * layout.scale, layout.scale,
                  theme.colors.text);
    const auto first = selected() / MenuLayout::page_size * MenuLayout::page_size;
    if (row_count() > MenuLayout::page_size) {
        // Which page shows, right-aligned on the line under the heading.
        const auto page = "PAGE " + std::to_string(first / MenuLayout::page_size + 1) + "/" +
                          std::to_string((row_count() - 1) / MenuLayout::page_size + 1);
        draw_text(runtime, page,
                  layout.origin + Vec2{290, 44} * layout.scale -
                      Vec2{drawn_text_width(runtime, page), 0} * layout.scale,
                  layout.scale, theme.colors.dim);
    }
    for (std::size_t i = 0; i < layout.visible_rows && first + i < row_count(); ++i) {
        const bool lit = first + i == selected();
        // An application's row on the main list in its own accent: the lit row's edge, a stripe
        // and the name; every other row in the launcher's theme.
        const std::optional<Color> accent = depth_ == 0 ? choices_[first + i].accent : std::nullopt;
        ui::Theme row_theme = theme;
        if (accent)
            row_theme.colors.accent = *accent;
        const ui::Rect row{layout.row_center(i) - row_half_size * layout.scale,
                           row_half_size * (2 * layout.scale)};
        ui::draw_frame(runtime, row, ui::control_frame(row_theme, lit), layout.scale);
        if (accent) {
            // Inside the row's border, its corners following the border's inner curve.
            const float inset = row_theme.metrics.border_width * layout.scale;
            ui::draw_frame(runtime,
                           {row.corner + Vec2{inset, inset},
                            {row_stripe_width * layout.scale, row.size.y - (2 * inset)}},
                           {.fill = *accent, .radius = ui::inner_radius(row_theme)}, layout.scale);
        }
        draw_text(runtime, row_name(first + i), layout.row_center(i) - Vec2{130, 4} * layout.scale,
                  layout.scale, accent ? *accent : (lit ? theme.colors.bright : theme.colors.text));
    }
    auto button = [&](std::string_view label, float x) {
        draw_text(runtime, label,
                  layout.footer_center(x) - Vec2{drawn_text_width(runtime, label) / 2, 4} * layout.scale,
                  layout.scale,
                  layout.footer_contains(pointer_, x) ? theme.colors.accent : theme.colors.text);
    };
    // Below the configuration page the launcher's own LAUNCHER goes up one page.
    const auto *launcher =
        depth_ > 1 && launcher_ == LauncherButton::configuration_page ? "BACK" : "LAUNCHER";
    for (const auto &[label, which] :
         {std::pair{"PREVIOUS", FooterButton::previous}, std::pair{launcher, FooterButton::launcher},
          std::pair{"EXIT", FooterButton::exit}, std::pair{"NEXT", FooterButton::next}})
        if (const auto x = footer_x(which))
            button(label, *x);
    if (layout.preview_origin) {
        if (depth_ == 0)
            draw_preview(runtime, choices_[application_], *layout.preview_origin, layout.scale);
        else
            draw_card(runtime, row_name(selected()), page_entries()[selected()], *layout.preview_origin,
                      layout.scale);
    }
    // Last, so the panel covers what it overlaps, as update() gives it the pointer there.
    error_panel::draw(runtime, error, real_pointer_, layout.footer_bounds(),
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
    for (const auto &application : applications_) {
        result.push_back(application.choice);
        if (!result.back().accent && application.theme)
            result.back().accent = application.theme->colors.accent;
    }
    return result;
}
void SessionHost::start(LaunchSelection selection, Camera2D &camera) {
    const auto &entry = applications_.at(selection.application);
    if (!known_configuration(entry.choice, selection.configuration))
        throw std::out_of_range("Unknown application configuration");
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
    if (request == SessionRequest::configurations && ran)
        menu.show_configurations(*ran);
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
            host_.return_to_menu();
            switched = true;
        } else if (!host_.session()) {
            const auto selection = menu_.update(runtime.input(), runtime.camera.viewport);
            // Presentation only, through the run's SoundSettings (Audio::apply()): silent while
            // sound is off, and the simulation never waits for it.
            if (menu_.took_click())
                runtime.audio().play(sounds::click());
            if (selection) {
                host_.start(*selection, runtime.camera);
                switched = true;
            }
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
