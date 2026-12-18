#pragma once

namespace kinetra {

class ModalPause {
  public:
    bool update(bool open, bool paused) {
        if (open && !was_open_) {
            paused_before_ = paused;
            paused = true;
        } else if (!open && was_open_)
            paused = paused_before_;
        was_open_ = open;
        return paused;
    }

  private:
    bool was_open_{}, paused_before_{};
};

}
