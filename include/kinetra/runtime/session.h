#pragma once
#include <kinetra/runtime/engine.h>

namespace kinetra {

enum class SessionRequest { none, menu, configurations, exit };

class Session {
  public:
    virtual ~Session() = default;
    virtual void advance(double elapsed, const Input &input, Camera2D &camera) = 0;
    virtual void render(Runtime &runtime) = 0;
    virtual std::string title() = 0;
    virtual SessionRequest request() const { return SessionRequest::none; }
    virtual bool close_on_escape() const { return true; }
};

int run_session(Runtime &runtime, Session &session, int frame_limit = 0);
}
