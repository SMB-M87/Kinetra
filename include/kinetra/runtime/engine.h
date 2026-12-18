#pragma once

#include <cstdint>
#include <functional>
#include <kinetra/runtime/audio.h>
#include <kinetra/runtime/frame_pacer.h>
#include <kinetra/runtime/frame_reader.h>
#include <kinetra/runtime/renderer.h>
#include <kinetra/view/actions.h>
#include <kinetra/view/camera.h>
#include <kinetra/view/input.h>
#include <kinetra/view/timing.h>
#include <kinetra/view/ui/layout.h>
#include <kinetra/view/ui/theme.h>
#include <memory>
#include <optional>
#include <span>
#include <string>

namespace kinetra {

class Log;

/// SDL2/OpenGL 3.3 window and input (OpenGL ES 3.0 in a KINETRA_GLES3 build), with four
/// parts: renderer() draws, pacer() spaces the presented frames, reader() reads them back and
/// audio() plays sound effects. Own on the main thread; only one Runtime may exist at a time.
/// Throws runtime_error on setup, shader or rendering initialization failures. No simulation
/// dependency. Neither copyable nor movable, so the references to its parts stay valid for its
/// lifetime.
///
/// A frame is poll(), then begin(), any number of drawing calls on renderer(), and end().
/// Drawing calls take world coordinates and go through `camera`. Shapes fill a batch, which a
/// textured draw or end() flushes in call order.
class Runtime {
  public:
    /// Opens a resizable window of `width` x `height` logical pixels with the Kinetra icon.
    /// The icon is not shown where the platform ignores window icons: native Wayland, and
    /// the title bar that WSLg draws (its taskbar entry does show it). Throws
    /// std::invalid_argument for nonpositive dimensions and std::runtime_error when another
    /// Runtime is active or SDL, the OpenGL context or the shaders fail; a context older
    /// than 3.3 (ES 3.0 with KINETRA_GLES3) throws with the version the driver reports.
    /// Writes what it does without, such as VSync (`runtime.pacer`) or the icon
    /// (`runtime.window`), as warnings to `log` (simulation/log.h), which the caller owns and
    /// keeps alive for the Runtime's lifetime; without one, to a log of its own that writes
    /// warnings and errors to stderr.
    explicit Runtime(const std::string &title = "Kinetra", int width = 1280, int height = 800,
                     Log *log = nullptr);
    /// Destroys the window and the OpenGL context, and allows a new Runtime.
    ~Runtime();
    Runtime(const Runtime &) = delete;
    Runtime &operator=(const Runtime &) = delete;
    /// Processes pending window events into input() and actions(), and sets `camera.viewport`
    /// to the window size. Returns false once the window was closed, or this frame when Escape was pressed
    /// and `close_on_escape` is true.
    /// Disable Escape shutdown when the application supplies its own exit action.
    bool poll(bool close_on_escape = true);
    /// Input of the last poll(); the reference stays valid for the Runtime's lifetime.
    const Input &input() const;
    /// Kinetra's actions of the last poll() (view/actions.h): the overlay actions, and the
    /// pointer, movement, pan and zoom with their default bindings. An application with
    /// actions of its own reads them with read_actions(). The reference stays valid for the
    /// Runtime's lifetime.
    const Actions<> &actions() const;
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
    /// Draws a whole frame of someone else's, such as a session's Session::render(), into
    /// `rect` (logical window pixels) of the frame begun here, as a picture inside it. During
    /// `draw`, `camera` is the Runtime's camera, and its viewport the window the drawing sees:
    /// it is shrunk or stretched into `rect`. A begin() there flushes what this frame drew so
    /// far, clears only `rect` to its background and clips every later drawing to `rect`; an
    /// end() there draws the batch and presents, reads back and times nothing. Afterwards the
    /// frame goes on over the whole window, and `camera` holds what `draw` left in the
    /// Runtime's camera. Call between begin() and end(); `draw` must call begin() before it
    /// draws. Throws std::logic_error when called inside another draw_into(), and
    /// std::invalid_argument for an empty or nonfinite `rect`; exceptions from `draw` pass on
    /// after the window's frame is restored.
    void draw_into(ui::Rect rect, Camera2D &camera, const std::function<void()> &draw);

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
    /// The sound: procedural effects on SDL's audio device, which opens on the first play().
    Audio &audio();

    /// The look the application draws its UI in, and that Kinetra's overlays read through
    /// ui::overlay_theme() (runtime/ui/draw.h): ui::default_theme() until set_theme(). The
    /// reference stays valid for the Runtime's lifetime; set_theme() changes what it shows.
    const ui::Theme &theme() const { return theme_; }
    /// Makes `theme` the look from the next drawing call on. Calm mode is the caller's to
    /// apply: pass ui::theme_for(its Accessibility, its theme). run_launcher() sets a
    /// registered application's theme when it starts and its own when it returns.
    void set_theme(const ui::Theme &theme) { theme_ = theme; }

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
    ui::Theme theme_{ui::default_theme()};
};

} // namespace kinetra
