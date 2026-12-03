#include <chrono>
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/error_view.h>
#include <kinetra/runtime/launcher.h>
#include <stdexcept>
#include <utility>

namespace kinetra {
namespace {
constexpr Vec2 preview_size{270, 214};
constexpr Vec2 preview_inset{10, 10};
constexpr Vec2 image_slot{250, 140};
constexpr float panel_gap = 18;

/// Whether `configuration` exists for `choice`: zero for one without configurations.
bool known_configuration(const LaunchChoice &choice, std::size_t configuration) {
    const auto count = choice.configurations.size();
    return count == 0 ? configuration == 0 : configuration < count;
}

void draw_preview(Runtime &runtime, const LaunchChoice &choice, Vec2 origin, float scale) {
    const auto world = [&](Vec2 point) { return runtime.camera.screen_to_world(origin + point * scale); };
    const float units = scale / runtime.camera.pixels_per_unit;
    runtime.renderer().box(world(preview_size / 2), preview_size * (units / 2), 0, {0.06f, 0.1f, 0.16f});
    Vec2 description_origin = preview_inset;
    if (choice.preview) {
        const Vec2 pixels{static_cast<float>(choice.preview->width()),
                          static_cast<float>(choice.preview->height())};
        const Vec2 size = pixels * std::min(image_slot.x / pixels.x, image_slot.y / pixels.y);
        runtime.renderer().image(choice.preview, world(preview_inset + (image_slot - size) / 2),
                                 size * units);
        description_origin.y += image_slot.y + preview_inset.y;
    }
    // The bitmap font advances six units per character. Keep the panel size fixed as
    // choices change, preferring word boundaries and honoring explicit line breaks.
    constexpr std::size_t columns = static_cast<std::size_t>(image_slot.x / 6);
    std::string_view text = choice.description;
    for (int row = 0; row < 4 && !text.empty(); ++row) {
        const auto line_end = std::min(text.find('\n'), text.size());
        auto length = std::min(line_end, columns);
        if (length < line_end && text[length] != ' ') {
            const auto space = text.rfind(' ', length);
            if (space != 0 && space != std::string_view::npos)
                length = space;
        }
        draw_text(runtime, text.substr(0, length), origin + description_origin * scale, scale,
                  {0.85f, 0.9f, 1});
        text.remove_prefix(length);
        while (text.starts_with(' '))
            text.remove_prefix(1);
        if (text.starts_with('\n'))
            text.remove_prefix(1);
        description_origin.y += 11;
    }
}
} // namespace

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
    for (const auto &choice : choices_) {
        if (choice.name.empty() ||
            (choice.configurations.empty() ? choice.default_configuration != 0
                                           : choice.default_configuration >= choice.configurations.size()))
            throw std::invalid_argument("Invalid launcher name or default configuration");
        configurations_.push_back(choice.default_configuration);
        has_previews_ = has_previews_ || static_cast<bool>(choice.preview);
    }
}
std::size_t LaunchMenu::selected() const {
    return configuring_ ? configuration() : application_;
}
std::size_t LaunchMenu::row_count() const {
    return configuring_ ? choices_[application_].configurations.size() : choices_.size();
}
std::string_view LaunchMenu::row_name(std::size_t row) const {
    return configuring_ ? choices_[application_].configurations.at(row) : choices_.at(row).name;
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
    configuring_ = !choice.configurations.empty();
    settle_pointer_ = true;
}
std::optional<float> LaunchMenu::footer_x(FooterButton button) const {
    const bool launcher = configuring_ || launcher_ == LauncherButton::every_page;
    const bool paged = row_count() > MenuLayout::page_size;
    if (!paged && (button == FooterButton::previous || button == FooterButton::next))
        return std::nullopt;
    if (!launcher) {
        if (button == FooterButton::launcher)
            return std::nullopt;
        // The three slots of a 300-pixel footer.
        return button == FooterButton::previous ? 50.f : button == FooterButton::exit ? 150.f : 250.f;
    }
    if (!paged)
        return button == FooterButton::launcher ? 100.f : 200.f;
    // Four slots, a quarter of the footer each, in the order of FooterButton.
    return 37.5f + 75.f * static_cast<float>(button);
}
MenuLayout LaunchMenu::layout(Vec2 viewport) const {
    return MenuLayout(viewport, row_count(), has_previews_ && !configuring_);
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
    pointer_ = input.mouse;
    if (configuring_ && input.hit(Key::m)) {
        configuring_ = false;
        return std::nullopt;
    }
    auto &selection = configuring_ ? configurations_[application_] : application_;
    if (input.hit(Key::down))
        selection = (selection + 1) % row_count();
    if (input.hit(Key::up))
        selection = (selection + row_count() - 1) % row_count();
    const auto menu_layout = layout(viewport);
    const auto first = selection / MenuLayout::page_size * MenuLayout::page_size;
    // A resting pointer must not undo keyboard navigation on the next frame.
    if (pointer_moved && !input.hit(Key::down) && !input.hit(Key::up)) {
        for (std::size_t i = 0; i < menu_layout.visible_rows && first + i < row_count(); ++i)
            if (menu_layout.contains(i, input.mouse)) {
                selection = first + i;
                break;
            }
    }
    bool confirm = input.hit(Key::enter) || input.hit(Key::space);
    if (input.clicked) {
        const auto on = [&](FooterButton button) {
            const auto x = footer_x(button);
            return x && menu_layout.footer_contains(input.mouse, *x);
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
                configuring_ = false;
            return std::nullopt;
        }
        if (on(FooterButton::previous)) {
            selection = first == 0 ? (row_count() - 1) / MenuLayout::page_size * MenuLayout::page_size
                                   : first - MenuLayout::page_size;
            return std::nullopt;
        }
        if (on(FooterButton::next)) {
            selection = first + MenuLayout::page_size < row_count() ? first + MenuLayout::page_size : 0;
            return std::nullopt;
        }
        for (std::size_t i = 0; i < menu_layout.visible_rows && first + i < row_count(); ++i)
            if (menu_layout.contains(i, input.mouse)) {
                selection = first + i;
                confirm = true;
                break;
            }
    }
    if (!confirm)
        return std::nullopt;
    if (!configuring_ && !choices_[application_].configurations.empty()) {
        configuring_ = true;
        return std::nullopt;
    }
    configuring_ = false;
    return LaunchSelection{application_, configuration()};
}
void LaunchMenu::draw(Runtime &runtime, std::string_view error) const {
    const auto layout = this->layout(runtime.camera.viewport);
    runtime.begin();
    draw_text(runtime, heading_, layout.origin + Vec2{10, 10} * layout.scale, layout.scale * 3,
              {0.55f, 1, 0.35f});
    if (configuring_)
        draw_text(runtime, "SELECT CONFIGURATION", layout.origin + Vec2{10, 44} * layout.scale, layout.scale,
                  {0.8f, 0.85f, 1});
    const auto first = selected() / MenuLayout::page_size * MenuLayout::page_size;
    for (std::size_t i = 0; i < layout.visible_rows && first + i < row_count(); ++i) {
        runtime.renderer().box(runtime.camera.screen_to_world(layout.row_center(i)),
                               Vec2{140, 16} * (layout.scale / runtime.camera.pixels_per_unit), 0,
                               first + i == selected() ? Color{0.15f, 0.3f, 0.4f}
                                                       : Color{0.06f, 0.1f, 0.16f});
        draw_text(runtime, row_name(first + i), layout.row_center(i) - Vec2{130, 4} * layout.scale,
                  layout.scale, {0.95f, 0.95f, 1});
    }
    auto button = [&](std::string_view label, float x) {
        draw_text(runtime, label,
                  layout.footer_center(x) -
                      Vec2{(static_cast<float>(label.size()) * 6.f - 1) / 2, 4} * layout.scale,
                  layout.scale,
                  layout.footer_contains(pointer_, x) ? Color{0.25f, 0.65f, 1.f} : Color{0.8f, 0.85f, 1});
    };
    for (const auto &[label, which] :
         {std::pair{"PREVIOUS", FooterButton::previous}, std::pair{"LAUNCHER", FooterButton::launcher},
          std::pair{"EXIT", FooterButton::exit}, std::pair{"NEXT", FooterButton::next}})
        if (const auto x = footer_x(which))
            button(label, *x);
    if (layout.preview_origin)
        draw_preview(runtime, choices_[application_], *layout.preview_origin, layout.scale);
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
    for (const auto &application : applications_)
        result.push_back(application.choice);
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
int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,
                 std::optional<LaunchSelection> initial, int frame_limit, LauncherBindings bindings) {
    if (frame_limit < 0)
        throw std::invalid_argument("Negative frame limit");
    SessionHost host(std::move(applications));
    LaunchMenu menu(host.choices());
    if (initial)
        host.start(*initial, runtime.camera);
    using Clock = std::chrono::steady_clock;
    // Titles change only on transitions; the periodic refresh covers a session whose title
    // changes on its own without asking the window manager every frame.
    constexpr auto title_refresh = std::chrono::milliseconds(500);
    auto previous = Clock::now();
    std::optional<Clock::time_point> last_title; // empty until the first frame sets it
    int frames = 0;
    while (runtime.poll(host.session() ? host.session()->close_on_escape() : bindings.escape_closes_menu)) {
        const auto now = Clock::now();
        const double elapsed = std::chrono::duration<double>(now - previous).count();
        previous = now;
        bool switched = false;
        if (host.session() && bindings.menu_key && runtime.input().hit(*bindings.menu_key)) {
            host.return_to_menu();
            switched = true;
        } else if (!host.session()) {
            if (const auto selection = menu.update(runtime.input(), runtime.camera.viewport)) {
                host.start(*selection, runtime.camera);
                switched = true;
            }
        }
        if (menu.exit_requested())
            break;
        // World construction must not accrue catch-up simulation time.
        if (switched)
            previous = Clock::now();
        if (host.session()) {
            const SessionStep step = host.step(elapsed, runtime.input(), runtime.camera, menu);
            if (step == SessionStep::exit)
                break;
            if (step == SessionStep::menu)
                switched = true;
        }
        if (host.session())
            host.session()->render(runtime);
        else
            menu.draw(runtime);
        if (switched || !last_title || now - *last_title > title_refresh) {
            runtime.title(host.session() ? host.session()->title() : std::string(launcher_window_title));
            last_title = now;
        }
        if (++frames == frame_limit)
            break;
    }
    return frames;
}
} // namespace kinetra
