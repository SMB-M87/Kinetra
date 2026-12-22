#include <kinetra/runtime/scene.h>

#include <kinetra/runtime/detail/batch_renderer.h>
#include <kinetra/runtime/solids.h>
#include <kinetra/simulation/math.h>

#include <cmath>
#include <stdexcept>

namespace kinetra {

namespace {
float top_margin(const SceneCamera &eye) {
    const Camera2D &camera = eye.camera();
    const float half = camera.world_length(camera.viewport.y) * distinct_height_in_view_heights / 2;
    return eye.view().mode == ViewMode::perspective ? half / kinetra::cos(eye.view().tilt) : half;
}
}

SceneScope::SceneScope(Renderer &renderer, const SceneView &view)
    : renderer_(renderer), eye_(renderer.camera_, view) {
    if (renderer_.in_scene())
        throw std::logic_error("A scene inside a scene");
    renderer_.batch_.free_released_meshes();
    if (eye_.view().mode != ViewMode::flat)
        renderer_.batch_.begin_scene(eye_.matrix(), eye_.matrix(top_margin(eye_)), renderer_.smooth_edges_);
    renderer_.scene_ = &eye_;
}

SceneScope::~SceneScope() {
    if (eye_.view().mode != ViewMode::flat)
        renderer_.batch_.end_scene();
    renderer_.scene_ = nullptr;
}

RaisedScope::RaisedScope(Renderer &renderer, float height, BehindSolids behind)
    : renderer_(renderer), previous_height_(renderer.raised_to_), previous_behind_(renderer.behind_solids_) {
    if (!renderer_.in_scene())
        throw std::logic_error("Shapes can only be raised inside a scene");
    if (!std::isfinite(height))
        throw std::invalid_argument("Raised shapes need a finite height");
    renderer_.raised_to_ = height;
    renderer_.behind_solids_ = behind;
}

RaisedScope::~RaisedScope() {
    renderer_.raised_to_ = previous_height_;
    renderer_.behind_solids_ = previous_behind_;
}

RaisedScope Runtime::raised(float height, BehindSolids behind) {
    return RaisedScope{renderer_, height, behind};
}

SceneScope Runtime::scene(const SceneView &view) {
    return SceneScope{renderer_, view};
}

Solids Runtime::solids() {
    return Solids{renderer_};
}

}
