#include <kinetra/runtime/scene.h>

#include <kinetra/runtime/detail/batch_renderer.h>
#include <kinetra/runtime/solids.h>

#include <stdexcept>

namespace kinetra {

SceneScope::SceneScope(Renderer &renderer, const SceneView &view)
    : renderer_(renderer), eye_(renderer.camera_, view) {
    if (renderer_.in_scene())
        throw std::logic_error("A scene inside a scene");
    renderer_.batch_.free_released_meshes();
    if (eye_.view().mode != ViewMode::flat)
        renderer_.batch_.begin_scene(eye_.matrix());
    renderer_.scene_ = &eye_;
}

SceneScope::~SceneScope() {
    if (eye_.view().mode != ViewMode::flat)
        renderer_.batch_.end_scene();
    renderer_.scene_ = nullptr;
}

SceneScope Runtime::scene(const SceneView &view) {
    return SceneScope{renderer_, view};
}

Solids Runtime::solids() {
    return Solids{renderer_};
}

}
