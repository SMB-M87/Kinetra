#pragma once

#include <kinetra/runtime/engine.h>
#include <kinetra/view/scene_camera.h>

namespace kinetra {

class SceneScope {
  public:
    ~SceneScope();
    SceneScope(const SceneScope &) = delete;
    SceneScope &operator=(const SceneScope &) = delete;

  private:
    friend class Runtime;
    SceneScope(Renderer &renderer, const SceneView &view);

    Renderer &renderer_;
    const SceneCamera eye_;
};

class RaisedScope {
  public:
    ~RaisedScope();
    RaisedScope(const RaisedScope &) = delete;
    RaisedScope &operator=(const RaisedScope &) = delete;

  private:
    friend class Runtime;
    RaisedScope(Renderer &renderer, float height, BehindSolids behind);

    Renderer &renderer_;
    const float previous_height_;
    const BehindSolids previous_behind_;
};

}
