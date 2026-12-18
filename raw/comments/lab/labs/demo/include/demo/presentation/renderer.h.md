# Comments of labs/demo/include/demo/presentation/renderer.h

Raw material, not published: the comments removed from `labs/demo/include/demo/presentation/renderer.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// The colors of a body by its motion, and the player's own: they tell the bodies apart, so
````

Before: `namespace motion_color {`

## Line 19

````cpp
/// they stay kinetra::distinct_distance apart under every color vision (palette_tests).
````

Before: `namespace motion_color {`

## Line 23

````cpp
/// Every motion color: fixed, controlled, dynamic, then the player's.
````

Before: `inline constexpr std::array all{fixed, controlled, dynamic, player};`

## Line 25

````cpp
// namespace motion_color
````

Before: `inline constexpr float arrow_reference = 1.5f;`

## Line 27

````cpp
/// World length of a debug arrow at its limit: a velocity at MAX SPEED and a force at
````

Before: `inline constexpr float arrow_reference = 1.5f;`

## Line 28

````cpp
/// ACCELERATION are this long, a few times an agent's size, so a full arrow reaches clear of
````

Before: `inline constexpr float arrow_reference = 1.5f;`

## Line 29

````cpp
/// the body it starts in and half of it is half as long (kinetra::arrow_vector).
````

Before: `inline constexpr float arrow_reference = 1.5f;`

## Line 32

````cpp
/// What a Demo frame draws in screen space, over the world. Everything is borrowed for the
````

Before: `struct FrameOverlays {`

## Line 33

````cpp
/// call; a null pointer or a false flag leaves that piece out.
````

Before: `struct FrameOverlays {`

## Line 35

````cpp
/// The debug menu and the rows it draws; pass the rows the menu was updated with.
````

Before: `const kinetra::DebugMenu *menu{};`

## Line 38

````cpp
/// The statistics line at the bottom, with `fps` frames per second and, when the UPS row
````

Before: `bool statistics{};`

## Line 39

````cpp
/// is not at real time, the `ups` measured and the `target_ups` it asks for.
````

Before: `bool statistics{};`

## Line 43

````cpp
/// The settings panel or its toolbar.
````

Before: `const kinetra::SettingsOverlay *settings{};`

## Line 45

````cpp
/// The frame-time graph.
````

Before: `const kinetra::FrameTimes *frame_times{};`

## Line 47

````cpp
/// Inspector and its current snapshot, or null when there is no selected agent.
````

Before: `const kinetra::InspectorView *inspector{};`

## Line 50

````cpp
/// The on-screen controls, drawn over the world and the statistics, under the menu and the
````

Before: `const kinetra::ui::TouchControls<Action> *controls{};`

## Line 51

````cpp
/// overlays, while touch shows them (kinetra::ui::TouchControls::shown()); the statistics
````

Before: `const kinetra::ui::TouchControls<Action> *controls{};`

## Line 52

````cpp
/// line then sits in the bottom middle, between them.
````

Before: `const kinetra::ui::TouchControls<Action> *controls{};`

## Line 54

````cpp
/// Drawn last, over everything, before the frame ends: explain mode and the `?` button of
````

Before: `std::function<void(const kinetra::Camera2D &)> on_top{};`

## Line 55

````cpp
/// the session. Gets the camera the world was drawn with.
````

Before: `std::function<void(const kinetra::Camera2D &)> on_top{};`

## Line 59

````cpp
/// Demo's on-screen controls for touch: the move stick bottom left, and the turn buttons bottom
````

Before: `kinetra::ui::TouchControls<Action> touch_controls();`

## Line 60

````cpp
/// right, `>` (turn right) in the corner and `<` (turn left) above it. explain_screen() gives
````

Before: `kinetra::ui::TouchControls<Action> touch_controls();`

## Line 61

````cpp
/// the controls their cards in this order: keep the two the same.
````

Before: `kinetra::ui::TouchControls<Action> touch_controls();`

## Line 63

````cpp
/// Where render() draws the statistics line `text` in a window of `viewport` logical pixels:
````

Before: `struct StatisticsPlace {`

## Line 64

````cpp
/// its band, the top left of its text and the text's scale. At the bottom left, or, while
````

Before: `struct StatisticsPlace {`

## Line 65

````cpp
/// `controls` show, in the bottom middle between the left and the right corner's controls,
````

Before: `struct StatisticsPlace {`

## Line 66

````cpp
/// scaled down where it would not fit between them.
````

Before: `struct StatisticsPlace {`

## Line 75

````cpp
/// Present the latest simulation without changing application state: the bodies between their
````

Before: `void render(kinetra::Runtime &runtime, const Application &application, const Layers &layers = {},`

## Line 76

````cpp
/// last two ticks, the debug `layers` that show (DebugChoices::drawn_layers), and the `overlays`.
````

Before: `void render(kinetra::Runtime &runtime, const Application &application, const Layers &layers = {},`

## Line 77

````cpp
/// FORCES and AIDS draw what the simulation recorded in the last tick, which the frame's commands
````

Before: `void render(kinetra::Runtime &runtime, const Application &application, const Layers &layers = {},`

## Line 78

````cpp
/// asked for. Draws one complete frame, from Runtime::begin() to Runtime::end(); the
````

Before: `void render(kinetra::Runtime &runtime, const Application &application, const Layers &layers = {},`

## Line 79

````cpp
/// runtime's camera is unchanged afterwards.
````

Before: `void render(kinetra::Runtime &runtime, const Application &application, const Layers &layers = {},`

## Line 82

````cpp
/// How far render() moves the camera for this frame: by the drawn minus the simulated position
````

Before: `kinetra::Vec2 drawn_camera_shift(const Application &application);`

## Line 83

````cpp
/// of the body the camera follows (the player in Terrain, or a locked agent), so that body does
````

Before: `kinetra::Vec2 drawn_camera_shift(const Application &application);`

## Line 84

````cpp
/// not jitter; zero when the camera follows none. The UI kit's frame in a session's advance()
````

Before: `kinetra::Vec2 drawn_camera_shift(const Application &application);`

## Line 85

````cpp
/// uses the camera moved by it too, so explain mode sees the screen that is drawn.
````

Before: `kinetra::Vec2 drawn_camera_shift(const Application &application);`

## Line 87

````cpp
/// Registers with `frame`, for explain mode, what render() draws for the same `application`
````

Before: `void explain_screen(kinetra::ui::Frame &frame, const Application &application, const FrameOverlays &overlays,`

## Line 88

````cpp
/// and `overlays` with `camera`, in its drawing order: the bodies in view (terrain, then the
````

Before: `void explain_screen(kinetra::ui::Frame &frame, const Application &application, const FrameOverlays &overlays,`

## Line 89

````cpp
/// movers: the player, agents and props), the statistics line, the touch controls while they
````

Before: `void explain_screen(kinetra::ui::Frame &frame, const Application &application, const FrameOverlays &overlays,`

## Line 90

````cpp
/// show, the debug menu, the inspector, the frame-time graph and the settings panel or its
````

Before: `void explain_screen(kinetra::ui::Frame &frame, const Application &application, const FrameOverlays &overlays,`

## Line 91

````cpp
/// toolbar, each with its card from labs/demo/docs/cards.md. Draws nothing.
````

Before: `void explain_screen(kinetra::ui::Frame &frame, const Application &application, const FrameOverlays &overlays,`

## Line 94

````cpp
/// State summary for DemoSession::status(): agents, pause, chunks, camera, whether `layers`
````

Before: `std::string status_text(const Application &application, const Layers &layers);`

## Line 95

````cpp
/// show PATHS, avoidance, the last pointer action and, while a system of the tick is off, the
````

Before: `std::string status_text(const Application &application, const Layers &layers);`

## Line 96

````cpp
/// `systems off` line (kinetra::systems_off_line).
````

Before: `std::string status_text(const Application &application, const Layers &layers);`

## Line 99

````cpp
// namespace demo
````
