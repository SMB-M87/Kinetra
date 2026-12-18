# Comments of include/kinetra/runtime/engine.h

Raw material, not published: the comments removed from `include/kinetra/runtime/engine.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 24

````cpp
/// SDL2/OpenGL 3.3 window and input (OpenGL ES 3.0 in a KINETRA_GLES3 build), with four
````

Before: `class Runtime {`

## Line 25

````cpp
/// parts: renderer() draws, pacer() spaces the presented frames, reader() reads them back and
````

Before: `class Runtime {`

## Line 26

````cpp
/// audio() plays sound effects. Own on the main thread; only one Runtime may exist at a time.
````

Before: `class Runtime {`

## Line 27

````cpp
/// Throws runtime_error on setup, shader or rendering initialization failures. No simulation
````

Before: `class Runtime {`

## Line 28

````cpp
/// dependency. Neither copyable nor movable, so the references to its parts stay valid for its
````

Before: `class Runtime {`

## Line 29

````cpp
/// lifetime.
````

Before: `class Runtime {`

## Line 30

````cpp
///
````

Before: `class Runtime {`

## Line 31

````cpp
/// A frame is poll(), then begin(), any number of drawing calls on renderer(), and end().
````

Before: `class Runtime {`

## Line 32

````cpp
/// Drawing calls take world coordinates and go through `camera`. Shapes fill a batch, which a
````

Before: `class Runtime {`

## Line 33

````cpp
/// textured draw or end() flushes in call order.
````

Before: `class Runtime {`

## Line 36

````cpp
/// Opens a resizable window of `width` x `height` logical pixels with the Kinetra icon.
````

Before: `explicit Runtime(const std::string &title = "Kinetra", int width = 1280, int height = 800,`

## Line 37

````cpp
/// The icon is not shown where the platform ignores window icons: native Wayland, and
````

Before: `explicit Runtime(const std::string &title = "Kinetra", int width = 1280, int height = 800,`

## Line 38

````cpp
/// the title bar that WSLg draws (its taskbar entry does show it). Throws
````

Before: `explicit Runtime(const std::string &title = "Kinetra", int width = 1280, int height = 800,`

## Line 39

````cpp
/// std::invalid_argument for nonpositive dimensions and std::runtime_error when another
````

Before: `explicit Runtime(const std::string &title = "Kinetra", int width = 1280, int height = 800,`

## Line 40

````cpp
/// Runtime is active or SDL, the OpenGL context or the shaders fail; a context older
````

Before: `explicit Runtime(const std::string &title = "Kinetra", int width = 1280, int height = 800,`

## Line 41

````cpp
/// than 3.3 (ES 3.0 with KINETRA_GLES3) throws with the version the driver reports.
````

Before: `explicit Runtime(const std::string &title = "Kinetra", int width = 1280, int height = 800,`

## Line 42

````cpp
/// Writes what it does without, such as VSync (`runtime.pacer`) or the icon
````

Before: `explicit Runtime(const std::string &title = "Kinetra", int width = 1280, int height = 800,`

## Line 43

````cpp
/// (`runtime.window`), as warnings to `log` (simulation/log.h), which the caller owns and
````

Before: `explicit Runtime(const std::string &title = "Kinetra", int width = 1280, int height = 800,`

## Line 44

````cpp
/// keeps alive for the Runtime's lifetime; without one, to a log of its own that writes
````

Before: `explicit Runtime(const std::string &title = "Kinetra", int width = 1280, int height = 800,`

## Line 45

````cpp
/// warnings and errors to stderr.
````

Before: `explicit Runtime(const std::string &title = "Kinetra", int width = 1280, int height = 800,`

## Line 48

````cpp
/// Destroys the window and the OpenGL context, and allows a new Runtime.
````

Before: `~Runtime();`

## Line 52

````cpp
/// Processes pending window events into input() and actions(), and sets `camera.viewport`
````

Before: `bool poll(bool close_on_escape = true);`

## Line 53

````cpp
/// to the window size. Returns false once the window was closed, or this frame when Escape was pressed
````

Before: `bool poll(bool close_on_escape = true);`

## Line 54

````cpp
/// and `close_on_escape` is true.
````

Before: `bool poll(bool close_on_escape = true);`

## Line 55

````cpp
/// Disable Escape shutdown when the application supplies its own exit action.
````

Before: `bool poll(bool close_on_escape = true);`

## Line 57

````cpp
/// Input of the last poll(); the reference stays valid for the Runtime's lifetime.
````

Before: `const Input &input() const;`

## Line 59

````cpp
/// Kinetra's actions of the last poll() (view/actions.h): the overlay actions, and the
````

Before: `const Actions<> &actions() const;`

## Line 60

````cpp
/// pointer, movement, pan and zoom with their default bindings. An application with
````

Before: `const Actions<> &actions() const;`

## Line 61

````cpp
/// actions of its own reads them with read_actions(). The reference stays valid for the
````

Before: `const Actions<> &actions() const;`

## Line 62

````cpp
/// Runtime's lifetime.
````

Before: `const Actions<> &actions() const;`

## Line 64

````cpp
/// Sets the window title; repeating the current title costs nothing.
````

Before: `void title(const std::string &text);`

## Line 66

````cpp
/// Starts a frame: clears to `background` and empties the batch. Throws
````

Before: `void begin(Color background = {0.035f, 0.045f, 0.07f, 1});`

## Line 67

````cpp
/// std::invalid_argument for an invalid camera.
````

Before: `void begin(Color background = {0.035f, 0.045f, 0.07f, 1});`

## Line 69

````cpp
/// Uploads and draws the batch, then presents the frame; while reader().read_back() is on
````

Before: `void end();`

## Line 70

````cpp
/// it first waits for the GPU and copies the frame into reader().frame(). Without VSync it
````

Before: `void end();`

## Line 71

````cpp
/// then waits for the frame limiter, unless that was switched off (see pacer()). From the
````

Before: `void end();`

## Line 72

````cpp
/// second frame on, also records the time since the previous end() in
````

Before: `void end();`

## Line 73

````cpp
/// pacer().frame_times(), or the fixed time set by pacer().fix_frame_times().
````

Before: `void end();`

## Line 75

````cpp
/// Draws a whole frame of someone else's, such as a session's Session::render(), into
````

Before: `void draw_into(ui::Rect rect, Camera2D &camera, const std::function<void()> &draw);`

## Line 76

````cpp
/// `rect` (logical window pixels) of the frame begun here, as a picture inside it. During
````

Before: `void draw_into(ui::Rect rect, Camera2D &camera, const std::function<void()> &draw);`

## Line 77

````cpp
/// `draw`, `camera` is the Runtime's camera, and its viewport the window the drawing sees:
````

Before: `void draw_into(ui::Rect rect, Camera2D &camera, const std::function<void()> &draw);`

## Line 78

````cpp
/// it is shrunk or stretched into `rect`. A begin() there flushes what this frame drew so
````

Before: `void draw_into(ui::Rect rect, Camera2D &camera, const std::function<void()> &draw);`

## Line 79

````cpp
/// far, clears only `rect` to its background and clips every later drawing to `rect`; an
````

Before: `void draw_into(ui::Rect rect, Camera2D &camera, const std::function<void()> &draw);`

## Line 80

````cpp
/// end() there draws the batch and presents, reads back and times nothing. Afterwards the
````

Before: `void draw_into(ui::Rect rect, Camera2D &camera, const std::function<void()> &draw);`

## Line 81

````cpp
/// frame goes on over the whole window, and `camera` holds what `draw` left in the
````

Before: `void draw_into(ui::Rect rect, Camera2D &camera, const std::function<void()> &draw);`

## Line 82

````cpp
/// Runtime's camera. Call between begin() and end(); `draw` must call begin() before it
````

Before: `void draw_into(ui::Rect rect, Camera2D &camera, const std::function<void()> &draw);`

## Line 83

````cpp
/// draws. Throws std::logic_error when called inside another draw_into(), and
````

Before: `void draw_into(ui::Rect rect, Camera2D &camera, const std::function<void()> &draw);`

## Line 84

````cpp
/// std::invalid_argument for an empty or nonfinite `rect`; exceptions from `draw` pass on
````

Before: `void draw_into(ui::Rect rect, Camera2D &camera, const std::function<void()> &draw);`

## Line 85

````cpp
/// after the window's frame is restored.
````

Before: `void draw_into(ui::Rect rect, Camera2D &camera, const std::function<void()> &draw);`

## Line 88

````cpp
/// What draws: shapes and images in world coordinates, between begin() and end().
````

Before: `Renderer &renderer() { return renderer_; }`

## Line 90

````cpp
/// What spaces the frames that end() presents, and how long they took.
````

Before: `FramePacer &pacer() { return pacer_; }`

## Line 92

````cpp
/// What spaces the frames that end() presents, and how long they took.
````

Before: `const FramePacer &pacer() const { return pacer_; }`

## Line 94

````cpp
/// The read-back of the frames that end() draws.
````

Before: `FrameReader &reader() { return reader_; }`

## Line 96

````cpp
/// The read-back of the frames that end() draws.
````

Before: `const FrameReader &reader() const { return reader_; }`

## Line 98

````cpp
/// The sound: procedural effects on SDL's audio device, which opens on the first play().
````

Before: `Audio &audio();`

## Line 101

````cpp
/// The look the application draws its UI in, and that Kinetra's overlays read through
````

Before: `const ui::Theme &theme() const { return theme_; }`

## Line 102

````cpp
/// ui::overlay_theme() (runtime/ui/draw.h): ui::default_theme() until set_theme(). The
````

Before: `const ui::Theme &theme() const { return theme_; }`

## Line 103

````cpp
/// reference stays valid for the Runtime's lifetime; set_theme() changes what it shows.
````

Before: `const ui::Theme &theme() const { return theme_; }`

## Line 105

````cpp
/// Makes `theme` the look from the next drawing call on. Calm mode is the caller's to
````

Before: `void set_theme(const ui::Theme &theme) { theme_ = theme; }`

## Line 106

````cpp
/// apply: pass ui::theme_for(its Accessibility, its theme). run_launcher() sets a
````

Before: `void set_theme(const ui::Theme &theme) { theme_ = theme; }`

## Line 107

````cpp
/// registered application's theme when it starts and its own when it returns.
````

Before: `void set_theme(const ui::Theme &theme) { theme_ = theme; }`

## Line 110

````cpp
/// The view used by all drawing calls. poll() sets its viewport; the application owns
````

Before: `Camera2D camera;`

## Line 111

````cpp
/// position and zoom.
````

Before: `Camera2D camera;`

## Line 116

````cpp
/// The window and the internal parts; before the public parts, which refer into it, so
````

Before: `std::unique_ptr<Impl> impl_;`

## Line 117

````cpp
/// that it is made first.
````

Before: `std::unique_ptr<Impl> impl_;`

## Line 125

````cpp
// namespace kinetra
````
