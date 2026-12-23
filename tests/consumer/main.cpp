#include <kinetra/experiment/cma_es.h>
#include <kinetra/experiment/runner.h>
#include <kinetra/experiment/statistics.h>
#include <kinetra/film/gif.h>
#include <kinetra/network/mqtt_broker.h>
#include <kinetra/network/mqtt_client.h>
#include <kinetra/network/mqtt_memory.h>
#include <kinetra/network/mqtt_packet.h>
#include <kinetra/network/mqtt_topic.h>
#include <kinetra/simulation/avoidance.h>
#include <kinetra/simulation/box_route.h>
#include <kinetra/simulation/broad_phase.h>
#include <kinetra/simulation/chunk_cache.h>
#include <kinetra/simulation/clock.h>
#include <kinetra/simulation/contacts.h>
#include <kinetra/simulation/diagnostic_record.h>
#include <kinetra/simulation/events.h>
#include <kinetra/simulation/geometry.h>
#include <kinetra/simulation/make_way.h>
#include <kinetra/simulation/navigation.h>
#include <kinetra/simulation/occupancy_raster.h>
#include <kinetra/simulation/passing.h>
#include <kinetra/simulation/passing_coordinator.h>
#include <kinetra/simulation/pipeline.h>
#include <kinetra/simulation/point_index.h>
#include <kinetra/simulation/progress_windows.h>
#include <kinetra/simulation/random.h>
#include <kinetra/simulation/right_of_way.h>
#include <kinetra/simulation/route_follower.h>
#include <kinetra/simulation/stall_detector.h>
#include <kinetra/simulation/state_machine.h>
#include <kinetra/simulation/steering.h>
#include <kinetra/simulation/traffic.h>
#include <kinetra/simulation/undo_history.h>
#include <kinetra/simulation/weighted_grid.h>
#include <kinetra/view/camera.h>
#include <kinetra/view/edge_mark.h>
#include <kinetra/view/label_stack.h>
#include <kinetra/view/layer_set.h>
#include <kinetra/view/mesh.h>
#include <kinetra/view/modal_pause.h>
#include <kinetra/view/motion.h>
#include <kinetra/view/scene_camera.h>
#include <kinetra/view/synthetic_input.h>
#include <kinetra/view/timing.h>
#include <kinetra/view/view_switch.h>
#include <kinetra/view/zoom_control.h>

#include <array>
#include <cmath>
#include <cstdint>
#include <random>
#include <span>
#include <sstream>
#include <vector>

#ifdef CONSUMER_GRAPHICS
#include <kinetra/runtime/body_view.h>
#include <kinetra/runtime/debug_menu.h>
#include <kinetra/runtime/debug_shapes.h>
#include <kinetra/runtime/effects.h>
#include <kinetra/runtime/frame_history.h>
#include <kinetra/runtime/frame_pacer.h>
#include <kinetra/runtime/frame_reader.h>
#include <kinetra/runtime/frame_time_graph.h>
#include <kinetra/runtime/inspector_layout.h>
#include <kinetra/runtime/inspector_view.h>
#include <kinetra/runtime/launcher.h>
#include <kinetra/runtime/lit_scene.h>
#include <kinetra/runtime/renderer.h>
#include <kinetra/runtime/scene.h>
#include <kinetra/runtime/session.h>
#include <kinetra/runtime/settings_view.h>
#include <kinetra/runtime/solids.h>
#include <kinetra/view/solid_picker.h>
auto consumer_run_launcher = &kinetra::run_launcher;
auto consumer_run_session = &kinetra::run_session;
void (*consumer_draw_body)(kinetra::Runtime &, const kinetra::Body &, kinetra::Color) = &kinetra::draw_body;
void (*consumer_draw_solid_body)(kinetra::Runtime &, const kinetra::Body &, kinetra::SolidHeight,
                                 kinetra::Color) = &kinetra::draw_body;
auto consumer_raised = &kinetra::Runtime::raised;
void (kinetra::Runtime::*consumer_draw_lit_scene)(const kinetra::LitScene &,
                                                  const kinetra::EyeCamera &) = &kinetra::Runtime::draw;
auto consumer_solid_line = &kinetra::Solids::line;
auto consumer_draw_heading = &kinetra::draw_heading;
auto consumer_renderer = &kinetra::Runtime::renderer;
auto consumer_draw_circle = &kinetra::Renderer::circle;
auto consumer_draw_ellipse = &kinetra::Renderer::ellipse;
auto consumer_draw_ellipse_outline = &kinetra::Renderer::ellipse_outline;
auto consumer_draw_image = &kinetra::Renderer::image;
auto consumer_vsync = &kinetra::FramePacer::vsync;
auto consumer_frame_times = &kinetra::FramePacer::frame_times;
auto consumer_read_back = &kinetra::FrameReader::read_back;
auto consumer_read_frame = &kinetra::FrameReader::frame;
auto consumer_keep_frames = &kinetra::FrameHistory::keep;
auto consumer_kept_frames = &kinetra::FrameHistory::frames;
auto consumer_draw_over = &kinetra::Runtime::draw_over;
auto consumer_draw_pulse_ring = &kinetra::draw_pulse_ring;
auto consumer_draw_text_pop = &kinetra::draw_text_pop;
#endif

namespace {
struct CountTick {
    void run(int &ticks) { ++ticks; }
};

using SeenRecord = kinetra::DiagnosticRecord<int, kinetra::NoForces, std::size_t>;

struct ReplaySeen {
    SeenRecord *seen{};
    std::size_t kept{};
    SeenRecord &record(int &) { return *seen; }
    void run(int &refills) {
        ++refills;
        for (std::size_t body = 0; body < kept; ++body)
            if (seen->aided(body))
                seen->start_aids(body) = int(kept);
    }
};

struct Resting {};
struct Searching {
    struct Memory {
        int searches{};
    };
    Memory memory;
    void on_enter(int &entries) { ++entries; }
};

enum class Layer { paths, routes };
constexpr Layer parent_layer(Layer layer) {
    return layer == Layer::routes ? Layer::paths : layer;
}
}

int main() {
    const kinetra::FeedbackStrength &look = kinetra::feedback_neutral;
    kinetra::Pulse pulse(look.pulse_seconds, look.pulse_growth, look.pulse_ring);
    pulse.trigger();
    pulse.advance(look.pulse_seconds / 4);
    if (!(pulse.scale({}) > 1) || pulse.scale(kinetra::ui::calm_motion) != 1)
        return 68;
    kinetra::TextPop pop(look.text_seconds, look.text_from_scale);
    pop.start();
    if (!(pop.scale({}) > 1) || !pop.highlighted(kinetra::ui::calm_motion))
        return 69;
    kinetra::MakeWay make_way;
    make_way.clear();
    kinetra::TrafficGate crossing;
    const std::uint64_t requester = 4;
    if (crossing.update({&requester, 1}, {}).agent != requester)
        return 17;
    crossing.clear();
    if (crossing.update({&requester, 1}, {}, {&requester, 1}).agent)
        return 18;
    kinetra::ProgressWindows windows({0.1, 1});
    const kinetra::ProgressSample still_agent[] = {{{}, {10, 0}, true}};
    for (int tick = 0; tick <= 20; ++tick)
        windows.observe(still_agent, tick / 100.0);
    if (windows.total_waiting_windows() != 2)
        return 58;
    kinetra::AvoidanceAgent agent;
    const auto avoidance = kinetra::avoid_collisions(agent, {1, 0}, {}, 1.f / 60);
    if (!avoidance.feasible || !kinetra::finite(avoidance.acceleration))
        return 15;
    agent.half_extents = {0.3f, 0.2f};
    kinetra::AvoidanceAgent parked{1, {0, 0.5f}, {}, 0.5f, false, {0.3f, 0.2f}};
    const auto rectangle_avoidance = kinetra::avoid_collisions(agent, {1, 0}, {&parked, 1}, 1.f / 60);
    if (!rectangle_avoidance.feasible)
        return 16;
    const kinetra::AvoidanceAgent walker{0, {}, {2, 0}, 0.3f};
    const kinetra::AvoidanceAgent wall{1, {4, 2}, {}, 3.01f, false, {3, 0.2f}, 0.4f};
    kinetra::AvoidanceSettings shaped;
    shaped.passing_bias = 0;
    const auto as_circle = kinetra::avoid_collisions(walker, {2, 0}, {&wall, 1}, 0.1f, shaped);
    shaped.mixed_pairs = kinetra::MixedPairs::shapes;
    const auto as_shape = kinetra::avoid_collisions(walker, {2, 0}, {&wall, 1}, 0.1f, shaped);
    if (as_circle.velocity == walker.velocity || as_shape.velocity != walker.velocity ||
        !kinetra::first_contact(walker, {&wall, 1}) || kinetra::first_contact(walker, {&wall, 1}, shaped))
        return 53;
    const kinetra::AvoidanceAgent seeker{0, {}, {}, 0.3f};
    const auto seeking = kinetra::reciprocal_steer(seeker, {8, 0}, {&wall, 1}, 0.1f, {}, shaped);
    const auto seeking_parts = kinetra::reciprocal_steer_forces(seeker, {8, 0}, {&wall, 1}, 0.1f, {}, shaped);
    if (!kinetra::finite(seeking.velocity) || seeking.velocity.x <= 0 ||
        seeking_parts.result.velocity != seeking.velocity || seeking_parts.preferred.x <= 0)
        return 54;
    kinetra::AvoidanceSettings guaranteed;
    guaranteed.guarantee = kinetra::AvoidanceGuarantee::hard;
    const std::array<kinetra::AvoidanceAgent, 2> closing{
        kinetra::AvoidanceAgent{0, {}, {3, 0}, 0.3f}, kinetra::AvoidanceAgent{1, {2.5f, 0}, {-3, 0}, 0.3f}};
    const auto kept = kinetra::avoid_collisions(closing[0], {3, 0}, {&closing[1], 1}, 0.1f, guaranteed);
    kinetra::SweptNeighbors swept;
    if (!kinetra::finite(kept.velocity) || kept.velocity.x >= 3 ||
        swept.pairs(closing, 0.1f, guaranteed).size() != 1)
        return 65;
    guaranteed.displacement = kinetra::StepDisplacement::world_step;
    const auto stepped = kinetra::avoid_collisions(closing[0], {3, 0}, {&closing[1], 1}, 0.1f, guaranteed);
    const auto moved =
        kinetra::world_step_position(closing[0].position, closing[0].velocity, stepped.acceleration, 0.1f);
    if (!kinetra::finite(moved) || moved.x <= 0 || stepped.velocity.x >= 3)
        return 65;
    std::mt19937 random(7);
    if (kinetra::uniform_index(random, 3) > 2 || kinetra::ticks_in(0.5, 60) != 30)
        return 26;
    kinetra::Pipeline<int, kinetra::Every<2, CountTick>> pipeline;
    int ticks = 0;
    for (int i = 0; i < 4; ++i)
        pipeline.run(ticks);
    if (ticks != 2)
        return 29;
    SeenRecord seen;
    seen.choose({false, kinetra::AidedBodies::selected, std::size_t{0}});
    seen.begin(std::vector<std::size_t>{0, 1, 2}, kinetra::DiagnosticInputs::kept);
    seen.start_aids(0) = 3;
    seen.select(std::size_t{2});
    kinetra::RefillDiagnostics<ReplaySeen> refill(ReplaySeen{&seen, 3});
    int refills = 0;
    refill.run(refills);
    if (refills != 1 || !seen.current() || seen.aids(0) || !seen.aids(2) || *seen.aids(2) != 3)
        return 55;
    kinetra::StateMachine<Resting, Searching> machine;
    int entries = 0;
    machine.change<Searching>(entries).memory.searches = 3;
    machine.change<Resting>(entries);
    if (machine.change<Searching>(entries).memory.searches != 3 || entries != 2)
        return 30;
    kinetra::ContactTracker contacts;
    kinetra::EventLog<kinetra::ContactPair> started;
    const kinetra::ContactPair touching{1, 0};
    for (int tick = 0; tick < 2; ++tick) {
        contacts.update({&touching, 1});
        for (const auto &pair : contacts.started())
            started.add(pair);
    }
    if (started.size() != 1 || started.events()[0] != kinetra::ContactPair{0, 1})
        return 31;
    int plans = 0;
    const auto straight = [&](kinetra::Vec2, kinetra::Vec2 goal) {
        ++plans;
        return std::vector<kinetra::Vec2>{goal};
    };
    const auto next_waypoint = [](kinetra::Vec2, std::vector<kinetra::Vec2> &route) { return route.front(); };
    kinetra::RouteFollower follower({2, 0.5f, kinetra::ReplanGoal::kept, kinetra::FailedReplan::keeps_route});
    if (!follower.follow({0, 0}, {4, 0}, straight) ||
        follower.advance({0, 0}, 2, straight, next_waypoint) != kinetra::Vec2{4, 0} || plans != 2)
        return 42;
    if (follower.arrive({3, 0}) || !follower.arrive({3.75f, 0}) || follower.following())
        return 43;
    follower.follow({{1, 0}, {4, 0}});
    follower.translate({32, -64});
    if (follower.goal() != kinetra::Vec2{36, -64} || follower.route().front() != kinetra::Vec2{33, -64})
        return 61;
    kinetra::Body left, right;
    left.shape = right.shape = kinetra::Shape::box;
    right.position = {0.75f, 0};
    right.angle = 0.5f;
    kinetra::BoundsCache bounds_of;
    const std::vector<kinetra::Aabb> boxes{bounds_of.of(0, left), bounds_of.of(1, right)};
    kinetra::OverlapSweep sweep;
    const auto overlapping = sweep.pairs(boxes);
    if (overlapping.size() != 1 || overlapping[0] != kinetra::OverlapPair{0, 1})
        return 44;
    kinetra::SpatialGrid fixed_boxes(2);
    fixed_boxes.rebuild(std::vector<kinetra::Aabb>{{{-3, -1}, {-1, 1}}, {{8, 8}, {9, 9}}});
    kinetra::WideQuery near;
    std::vector<std::size_t> found;
    near.query(fixed_boxes, boxes[0].expanded({1, 1}), 0.5f, found);
    if (found != std::vector<std::size_t>{0} || !near.covers(boxes[0]))
        return 45;
    kinetra::PointIndex points(2);
    points.rebuild(std::vector<kinetra::Vec2>{{5, 5}, {0, 0}, {0.5f, 0.5f}});
    points.query({{-1, -1}, {1, 1}}, found);
    std::vector<std::uint32_t> starts, neighbors;
    points.neighbors_within(1, starts, neighbors);
    if (found != std::vector<std::size_t>{1, 2} || neighbors != std::vector<std::uint32_t>{2, 1})
        return 67;
    const kinetra::Vec2 stopped = kinetra::clear_box_move({-5, 0}, {4, 0}, {2, 1}, 0.125f, 0.015625f);
    const auto fixed_box = kinetra::box_body({{-1, -1}, {1, 1}});
    const std::vector<kinetra::Vec2> around{{4, 3}, {4, -3}};
    if (stopped != kinetra::Vec2{2.875f, 0} ||
        kinetra::swept_path_overlaps({-4, 3}, around, {0.5f, 0.5f}, fixed_box))
        return 47;
    const auto pair = kinetra::box_pair_time_of_impact({-5, 0}, {4, 0}, {-4, 0}, {2, 1}, 0.125f, 0.015625f);
    if (pair != kinetra::BoxPairMoves{{1.4375f, 0}, {-1.4375f, 0}})
        return 60;
    const kinetra::Vec2 flush_stop = kinetra::clear_box_move(
        {-2.0625f, 0.9921875f}, {1, 0.001953125f}, {2, 1}, 0.125f, 0.015625f, kinetra::FlushExit::at_touch);
    if (flush_stop != kinetra::Vec2{0, 0.001953125f})
        return 63;
    kinetra::ChunkCache<std::vector<kinetra::Body>> chunks(32, 1024, 16);
    const bool loaded = chunks.update({{-1, 1}, {1, 1}}, 0, [](kinetra::ChunkCoordinate chunk) {
        const kinetra::Vec2 center = kinetra::Vec2{float(chunk.x) + 0.5f, float(chunk.y) + 0.5f} * 32.f;
        return std::vector{kinetra::box_body(center, {2, 1}, kinetra::Motion::fixed),
                           kinetra::circle_body(center + kinetra::Vec2{2, 0}, 1, kinetra::Motion::fixed)};
    });
    if (!loaded || chunks.chunks().size() != 2 ||
        chunks.chunks().begin()->first != kinetra::ChunkCoordinate{-1, 0} ||
        !kinetra::collide(chunks.chunks().begin()->second[0], chunks.chunks().begin()->second[1]))
        return 56;
    const kinetra::WeightedGrid aisle_grid({20, 10}, {1, 1});
    kinetra::Body standing;
    standing.shape = kinetra::Shape::box;
    standing.position = {10, 5};
    standing.half_extents = {1, 1};
    const kinetra::Body *const standing_boxes[]{&standing};
    const std::vector<kinetra::Vec2> straight_on{{18, 4.5f}};
    const auto detour = kinetra::route_around_boxes(aisle_grid, {2, 4.5f}, straight_on, standing_boxes,
                                                    {{0.5f, 0.5f}, {0.25f, 0.25f}, {0.5f, 0.5f}, 256});
    if (detour != std::vector<kinetra::Vec2>{{8, 3}, {12, 3}, {18, 4.5f}} ||
        kinetra::fitting_point(aisle_grid, {0.125f, 0.5f}, {0.25f, 0.25f}) != kinetra::Vec2{0.25f, 0.5f})
        return 48;
    kinetra::ZoomControl zoom;
    kinetra::ModalPause pause;
    if (zoom.entry("ZOOM").label != "ZOOM" || !pause.update(true, false))
        return 27;
    kinetra::LayerSet<Layer, 2, parent_layer> layers{Layer::routes};
    const kinetra::LayerRow<Layer> layer_rows[]{{"PATHS", Layer::paths}, {"ROUTES", Layer::routes}};
    std::vector<kinetra::DebugEntry> layer_entries;
    kinetra::add_layer_rows(layer_entries, layers, layer_rows);
    if (layer_entries.size() != 1 || layers.shows(Layer::routes))
        return 40;
    layer_entries.front().action();
    if (!layers.shows(Layer::routes))
        return 41;
    struct Settings {
        bool safety{};
    } settings;
    const kinetra::DebugSetter<Settings> setter{.get = [&] { return settings; },
                                                .set = [&](Settings next) { settings = next; }};
    setter.check("SAFETY", &Settings::safety).action();
    if (!settings.safety)
        return 50;
    kinetra::LabelStack labels;
    const kinetra::Vec2 first = labels.place({100, 100}, {12, 7});
    if (labels.place({100, 100}, {12, 7}).y >= first.y)
        return 51;
    auto polygon = kinetra::regular_polygon(5, 1);
    if (kinetra::bounding_radius(polygon) < 0.99f)
        return 10;
    auto apart = polygon;
    apart.position = {3, 0};
    if (kinetra::distance(polygon, apart).distance <= 0 || kinetra::penetration(polygon, apart))
        return 64;
#ifdef CONSUMER_GRAPHICS
    kinetra::LaunchMenu menu({{"CONSUMER", "External application", {}, 0}}, "CONSUMER",
                             kinetra::LauncherButton::every_page);
    if (menu.row_count() != 1 || !menu.shows(kinetra::FooterButton::launcher))
        return 3;
    kinetra::SyntheticInput device;
    if (device.next_frame().down(kinetra::Key::enter))
        return 2;
    bool statistics = false;
    kinetra::SettingsOverlay overlay({kinetra::ToggleRow{"STATISTICS", &statistics}}, nullptr,
                                     {"VARIANTS", kinetra::SessionRequest::configurations});
    const kinetra::SceneCamera eye{kinetra::Camera2D{}, kinetra::angled_view};
    const auto solid_bounds = kinetra::screen_bounds(eye, {{-1, -1}, {1, 1}}, 0, 1);
    if (eye.ground({640, 400}) != kinetra::Vec2{} || !solid_bounds || !solid_bounds->contains({640, 390}) ||
        kinetra::box_mesh().indices.size() != 36)
        return 70;
    kinetra::Camera2D camera;
    if (overlay.update(device.next_frame(), camera) || overlay.request() != kinetra::SessionRequest::none)
        return 8;
    kinetra::InspectorView inspector;
    const kinetra::InspectorSnapshot snapshot{"Test agent", {{"Motion", {{"Speed", "0 MM/TICK"}}}}};
    if (!inspector.update(device.move_to({630, 16}).click().next_frame(), snapshot, {{8, 8}, {640, 480}})
             .close)
        return 19;
    if (device.next_frame().clicked)
        return 32;
    const kinetra::LauncherBindings bindings{false, false};
    if (bindings.menu_action)
        return 9;
    if (kinetra::DebugLabelStyle{}.stack.step <= 0)
        return 52;
#endif
    kinetra::WeightedGrid grid({30, 30}, {10, 10});
    if (grid.path({5, 5}, {25, 25}).empty())
        return 4;
    if (grid.path({5, 5}, {25, 25}, {1, 1}).empty() || !grid.clear({5, 5}, {25, 25}, {1, 1}))
        return 6;
    kinetra::OccupancyRaster raster(3, 3, 10);
    raster.set_cell(1, 1, 1);
    if (!raster.navigation().blocked(4) || kinetra::grid_cell({25, 15}, 10) != kinetra::GridCell{1, 2})
        return 28;
    kinetra::Body rectangle;
    rectangle.shape = kinetra::Shape::box;
    const kinetra::PrioritySteering steering{.max_speed = 1,
                                             .max_acceleration = 1,
                                             .arrival_radius = 1,
                                             .border_distance = 0.25f,
                                             .border_strength = 1,
                                             .border_lookahead = 1,
                                             .prediction_steps = 4,
                                             .prediction_step = 1,
                                             .safety_multiplier = 1.05f};
    if (!kinetra::finite(kinetra::priority_steer(rectangle, {10, 0}, {}, {}, steering).acceleration))
        return 5;
    if (!kinetra::finite(kinetra::constrain_borders(rectangle, {}, {}, steering)))
        return 7;
    const kinetra::PassingApproach east{{0, 0}, {1, 1}, {1, 0}, {20, 0}};
    const kinetra::PassingApproach west{{10, 0}, {1, 1}, {-1, 0}, {-10, 0}};
    const auto lanes = kinetra::passing_lane_candidates(east, west, {1, 1, 1});
    if (!kinetra::passing_conflict_time(east, west, 1, 5, 1) || !lanes.front())
        return 20;
    const kinetra::PassingLaneGuard guard(rectangle, (*lanes.front())[0], kinetra::PassingPhase::approach, {},
                                          {1, 1, 5, 1});
    if (!kinetra::finite(guard.braking_target()))
        return 21;
    kinetra::PassingCoordinator coordinator;
    std::vector<kinetra::PassingMover> movers(2);
    movers[0].body = rectangle;
    movers[1].body = rectangle;
    movers[1].body.position = {10, 0};
    movers[0].heading = {1, 0};
    movers[1].heading = {-1, 0};
    movers[0].destination = {30, 0};
    movers[1].destination = {-18, 0};
    const kinetra::PassingCoordination coordination{{1, 1, 1}, {1, 1, 5, 1}, {}, 1, 1, 5, 50, 5, 0.05f};
    const auto events = coordinator.step(movers, coordination, {});
    if (events.size() != 1 || !coordinator.target(0))
        return 22;
    const auto before = coordinator.target(0)->point;
    coordinator.translate({32, -64});
    if (coordinator.target(0)->point != before + kinetra::Vec2{32, -64})
        return 62;
    kinetra::StallDetector stalls;
    std::vector<kinetra::StallMover> stalled(1);
    stalled[0].body = kinetra::ValidBody(rectangle);
    stalled[0].target = {30, 0};
    stalled[0].destination = {30, 0};
    stalled[0].no_progress = 1;
    if (stalls.observe(stalled, {1, 1, 2, 5, {}, 0.1f, -0.8f, 1.6f, 0.2f}, 0).size() != 1 ||
        !stalls.episode(0))
        return 23;
    kinetra::RightOfWay right_of_way;
    if (!right_of_way.step(stalled, {1, 1, 2, 5, {}, 0.1f, -0.8f, 1.6f, 0.2f}, {10}, 0).empty() ||
        right_of_way.granted(0))
        return 24;
    kinetra::StallDetector by_progress;
    const std::vector<kinetra::StallProgress> progress{
        {rectangle.position, {30, 0}, 1, kinetra::StallMoverState::observed}};
    if (by_progress
            .observe(progress, {1, 1, 2, 5, {}, 0.1f, -0.8f, 1.6f, 0.2f}, 0,
                     [&]() -> std::span<const kinetra::StallMover> { return stalled; })
            .size() != 1)
        return 25;
    kinetra::Body circle;
    circle.position = {-3, 0};
    if (!kinetra::sweep_circle(circle, {3, 0}, rectangle))
        return 11;
    rectangle.position = {-3, 0};
    if (!kinetra::sweep_translation(rectangle, {3, 0}, polygon))
        return 12;
    circle.position = {3, 0};
    if (!kinetra::sweep_translation(rectangle, {3, 0}, circle, {-3, 0}))
        return 13;
    kinetra::World world;
    world.add({});
    world.step(1.f / 120);
    if (world.sweep_budget_exhausted())
        return 14;
    const kinetra::BodyHandle handle = world.insert({});
    world.remove(world.handle(0));
    if (!world.contains(handle) || world.index(handle) != 0 || world.contains(kinetra::BodyHandle{}))
        return 46;
    world.gravity = {0, -10};
    world.body(handle).velocity = {1, 0};
    world.sleep(handle);
    world.step(1.f / 120);
    if (!world.asleep(handle) || world.body(handle).position != kinetra::Vec2{} ||
        world.body(handle).velocity != kinetra::Vec2{1, 0})
        return 49;
    world.wake(handle);
    world.step(1.f / 120);
    if (world.body(handle).position.y >= 0)
        return 49;
    const kinetra::Experiment experiment{{"baseline", "candidate"}, {"floor"}, {1, 2, 3}};
    const auto runs = kinetra::experiment_runs(experiment);
    const auto seeds =
        kinetra::run_experiment(runs, 2, [](const kinetra::ExperimentRun &run) { return run.seed; });
    if (seeds != std::vector<std::uint32_t>{1, 2, 3, 1, 2, 3})
        return 59;
    const std::vector<double> baseline_runs{10, 12, 11, 13, 9, 10, 12, 11, 14, 10};
    const std::vector<double> candidate_runs{11, 13, 13, 14, 10, 12, 13, 12, 15, 12};
    const auto bootstrap =
        kinetra::stratified_bootstrap(kinetra::differences(baseline_runs, candidate_runs), {});
    const auto interval = kinetra::percentile_interval(bootstrap);
    if (!interval || interval->low <= 0 || kinetra::equivalent(*interval, 0.5))
        return 57;
    kinetra::CmaEsSettings tuning;
    tuning.dimension = 2;
    tuning.max_generations = 10;
    kinetra::CmaEs strategy(tuning);
    while (!strategy.stopped()) {
        std::vector<double> scores;
        for (const auto &candidate : strategy.ask())
            scores.push_back((candidate[0] - 0.25) * (candidate[0] - 0.25) +
                             (candidate[1] - 0.25) * (candidate[1] - 0.25));
        strategy.tell(scores);
    }
    std::mt19937 normal_random(3);
    if (!strategy.best_value() || *strategy.best_value() > 0.01 ||
        !(std::abs(kinetra::standard_normal(normal_random)) < 10))
        return 66;
    std::ostringstream film;
    kinetra::GifWriter gif(film, 1, 1, 5);
    gif.frame(kinetra::shrunk(std::vector<std::uint8_t>(16, 200), 2, 2, 2));
    gif.finish();
    if (gif.frames() != 1 || !film.str().starts_with("GIF89a"))
        return 71;
    kinetra::UndoHistory<std::vector<int>> edits({1}, 8);
    edits.record({1, 2});
    if (!edits.undo() || edits.current() != std::vector{1} || !edits.redo())
        return 72;
    const auto message = kinetra::mqtt::encode(kinetra::mqtt::Publish{.topic = "a/b", .payload = "c"});
    if (kinetra::mqtt::decode(message, 64).status != kinetra::mqtt::DecodeStatus::complete ||
        !kinetra::mqtt::topic_matches("a/+", "a/b"))
        return 73;
    kinetra::mqtt::MemoryBus bus;
    kinetra::mqtt::MemoryMessenger messenger(bus);
    messenger.subscribe("a/+");
    messenger.publish({"a/b", "c", false});
    const kinetra::mqtt::Client client{kinetra::mqtt::ClientOptions{}};
    if (messenger.poll({}).size() != 1 || client.connected())
        return 74;
    const kinetra::mqtt::Broker broker{kinetra::mqtt::BrokerOptions{.port = 0}};
    if (broker.port() == 0 || broker.connected() != 0)
        return 75;
    kinetra::Navigation navigation;
    navigation.rebuild({{-2, -2}, {2, 2}}, {});
    return navigation.path({}, {1, 1}).empty() ? 1 : 0;
}
