#pragma once

#include <cstdint>
#include <functional>
#include <kinetra/runtime/audio.h>
#include <kinetra/runtime/file_dialog.h>
#include <kinetra/runtime/frame_history.h>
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

class EyeCamera;
class Log;
class SceneScope;
class RaisedScope;
class Solids;
struct LitScene;
struct SceneView;

class Runtime {
  public:
    explicit Runtime(const std::string &title = "Kinetra", int width = default_window_width,
                     int height = default_window_height, Log *log = nullptr);
    ~Runtime();
    Runtime(const Runtime &) = delete;
    Runtime &operator=(const Runtime &) = delete;
    bool poll(bool close_on_escape = true);
    const Input &input() const;
    const Actions<> &actions() const;
    void title(const std::string &text);
    bool can_open_file() const;
    bool open_file(const FileRequest &request);
    void begin(Color background = {0.035f, 0.045f, 0.07f, 1});
    void end();
    void draw_over(std::function<void()> draw);
    void draw_into(ui::Rect rect, Camera2D &camera, const std::function<void()> &draw);
    [[nodiscard]] SceneScope scene(const SceneView &view);
    [[nodiscard]] RaisedScope raised(float height, BehindSolids behind = BehindSolids::shown);
    Solids solids();
    void draw(const LitScene &scene, const EyeCamera &eye);

    Renderer &renderer() { return renderer_; }
    FramePacer &pacer() { return pacer_; }
    const FramePacer &pacer() const { return pacer_; }
    FrameReader &reader() { return reader_; }
    const FrameReader &reader() const { return reader_; }
    FrameHistory &history() { return history_; }
    const FrameHistory &history() const { return history_; }
    Audio &audio();

    const ui::Theme &theme() const { return theme_; }
    void set_theme(const ui::Theme &theme) { theme_ = theme; }

    Camera2D camera;

  private:
    void draw_over_frame();

    struct Impl;
    std::unique_ptr<Impl> impl_;
    Renderer renderer_;
    FramePacer pacer_;
    FrameReader reader_;
    FrameHistory history_;
    ui::Theme theme_{ui::default_theme()};
};

}
