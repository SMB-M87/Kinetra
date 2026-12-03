#pragma once

#include <cstdint>
#include <kinetra/runtime/frame_pacer.h>
#include <kinetra/runtime/frame_reader.h>
#include <kinetra/runtime/renderer.h>
#include <kinetra/view/camera.h>
#include <kinetra/view/input.h>
#include <kinetra/view/timing.h>
#include <memory>
#include <optional>
#include <span>
#include <string>

namespace kinetra {

/// SDL2/OpenGL 3.3 window and input, with three parts: renderer() draws, pacer() spaces the
/// presented frames and reader() reads them back. Own on the main thread; only one Runtime
/// may exist at a time. Throws runtime_error on setup, shader or rendering initialization
/// failures. No simulation dependency. Neither copyable nor movable, so the references to its
/// parts stay valid for its lifetime.
///
/// A frame is poll(), then begin(), any number of drawing calls on renderer(), and end().
/// Drawing calls take world coordinates and go through `camera`. Shapes fill a batch, which a
/// textured draw or end() flushes in call order.
///
/// The drawing, pacing and read-back functions on Runtime itself (circle() to frame()) do
/// exactly what the same function of its part does. They stay until Kinetra-Lab calls the
/// parts (SMB-M87/Kinetra#121); new code calls the parts.
class Runtime {
  public:
    /// Opens a resizable window of `width` x `height` logical pixels with the Kinetra icon.
    /// The icon is not shown where the platform ignores window icons: native Wayland, and
    /// the title bar that WSLg draws (its taskbar entry does show it). Throws
    /// std::invalid_argument for nonpositive dimensions and std::runtime_error when another
    /// Runtime is active or SDL, the OpenGL 3.3 context or the shaders fail; a context older
    /// than 3.3 throws with the version the driver reports.
    explicit Runtime(const std::string &title = "Kinetra", int width = 1280, int height = 800);
    /// Destroys the window and the OpenGL context, and allows a new Runtime.
    ~Runtime();
    Runtime(const Runtime &) = delete;
    Runtime &operator=(const Runtime &) = delete;
    /// Processes pending window events into input() and sets `camera.viewport` to the window
    /// size. Returns false once the window was closed, or this frame when Escape was pressed
    /// and `close_on_escape` is true.
    /// Disable Escape shutdown when the application supplies its own exit action.
    bool poll(bool close_on_escape = true);
    /// Input of the last poll(); the reference stays valid for the Runtime's lifetime.
    const Input &input() const;
    /// Sets the window title; repeating the current title costs nothing.
    void title(const std::string &text);
    /// Starts a frame: clears to `background` and empties the batch. Throws
    /// std::invalid_argument for an invalid camera.
    void begin(Color background = {0.035f, 0.045f, 0.07f, 1});
    /// Uploads and draws the batch, then presents the frame; while reader().read_back() is on
    /// it first waits for the GPU and copies the frame into reader().frame(). Without VSync it
    /// then waits for the frame limiter, unless that was switched off (see pacer()). From the
    /// second frame on, also records the time since the previous end() in
    /// pacer().frame_times(), or the fixed time set by pacer().fix_frame_times().
    void end();

    /// What draws: shapes and images in world coordinates, between begin() and end().
    Renderer &renderer() { return renderer_; }
    /// What spaces the frames that end() presents, and how long they took.
    FramePacer &pacer() { return pacer_; }
    /// What spaces the frames that end() presents, and how long they took.
    const FramePacer &pacer() const { return pacer_; }
    /// The read-back of the frames that end() draws.
    FrameReader &reader() { return reader_; }
    /// The read-back of the frames that end() draws.
    const FrameReader &reader() const { return reader_; }

    /// renderer().circle().
    void circle(Vec2 center, float radius, Color color);
    /// renderer().box().
    void box(Vec2 center, Vec2 half_extents, float angle, Color color);
    /// renderer().polygon().
    void polygon(std::span<const Vec2> vertices, Color color);
    /// renderer().line().
    void line(Vec2 from, Vec2 to, float width, Color color);
    /// renderer().image().
    void image(const std::shared_ptr<const RgbaImage> &image, Vec2 top_left, Vec2 size);
    /// pacer().pacing().
    FramePacing pacing() const;
    /// pacer().vsync().
    bool vsync(bool on);
    /// pacer().limit_frames().
    void limit_frames(bool limited);
    /// pacer().frame_interval().
    double frame_interval() const;
    /// pacer().frame_limit().
    void frame_limit(double frames_per_second);
    /// pacer().refresh_interval().
    double refresh_interval() const;
    /// pacer().frame_times().
    const FrameTimes &frame_times() const;
    /// pacer().fix_frame_times().
    void fix_frame_times(std::optional<double> seconds);
    /// reader().read_back().
    void read_back(bool enabled);
    /// reader().frame().
    const FramePixels &frame() const;

    /// The view used by all drawing calls. poll() sets its viewport; the application owns
    /// position and zoom.
    Camera2D camera;

  private:
    struct Impl;
    /// The window and the internal parts; before the public parts, which refer into it, so
    /// that it is made first.
    std::unique_ptr<Impl> impl_;
    Renderer renderer_;
    FramePacer pacer_;
    FrameReader reader_;
};

} // namespace kinetra
