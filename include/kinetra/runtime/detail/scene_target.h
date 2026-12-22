#pragma once

#include <string>

namespace kinetra {
class Log;
}

namespace kinetra::detail {
class SceneTarget {
  public:
    explicit SceneTarget(Log &log) : log_(log) {}
    ~SceneTarget();
    SceneTarget(const SceneTarget &) = delete;
    SceneTarget &operator=(const SceneTarget &) = delete;

    void begin_frame(int width, int height);
    void open();
    void close(float opacity = 1);

  private:
    bool ready();
    std::string make_buffers();
    void free_buffers();

    Log &log_;
    int width_{}, height_{};
    unsigned int program_{}, vao_{};
    unsigned int drawn_{}, color_{}, depth_{}, resolved_{}, texture_{};
    bool used_{}, open_{}, refused_{};
};
}
