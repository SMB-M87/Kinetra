#pragma once

#include <optional>
#include <string>

namespace kinetra {
class Log;
}

namespace kinetra::detail {
struct WindowPart {
    int x{}, y{}, width{}, height{};
};

class SceneTarget {
  public:
    explicit SceneTarget(Log &log) : log_(log) {}
    ~SceneTarget();
    SceneTarget(const SceneTarget &) = delete;
    SceneTarget &operator=(const SceneTarget &) = delete;

    void begin_frame(int width, int height);
    void open() { open({}, 1, 4); }
    void open(const WindowPart &part, float scale, int samples);
    void close(float opacity = 1);

  private:
    struct Scaling {
        unsigned int program{};
        int part{}, drawn{}, limits{};
    };

    struct Refusal {
        std::string reason;
        bool at_any_size{};
    };
    struct RefusedFrom {
        float one_sample{2}, more_samples{2};
    };

    int scaled(int pixels) const;
    bool refused_before() const;
    void scale_up();
    bool ready();
    void make_program();
    std::optional<Refusal> make_buffers();
    void free_buffers();

    Log &log_;
    int width_{}, height_{};
    WindowPart part_{}, drawn_part_{};
    float scale_{1};
    int samples_{4};
    RefusedFrom refused_from_{};
    unsigned int program_{}, vao_{};
    Scaling scaling_{};
    unsigned int drawn_{}, color_{}, depth_{}, resolved_{}, texture_{};
    bool used_{}, open_{};
};
}
