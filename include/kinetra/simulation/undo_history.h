#pragma once

#include <concepts>
#include <cstddef>
#include <deque>
#include <utility>

namespace kinetra {

template <std::move_constructible Value> class UndoHistory {
  public:
    UndoHistory(Value initial, std::size_t bound) : bound_(bound) { values_.push_back(std::move(initial)); }

    const Value &current() const { return values_[position_]; }
    bool can_undo() const { return position_ > 0; }
    bool can_redo() const { return position_ + 1 < values_.size(); }

    void record(Value next) {
        drop_redo();
        values_.push_back(std::move(next));
        if (position_ == bound_)
            values_.pop_front();
        else
            ++position_;
    }
    bool undo() {
        if (!can_undo())
            return false;
        --position_;
        return true;
    }
    bool redo() {
        if (!can_redo())
            return false;
        ++position_;
        return true;
    }
    void clear() {
        drop_redo();
        for (; position_ > 0; --position_)
            values_.pop_front();
    }

  private:
    void drop_redo() {
        while (can_redo())
            values_.pop_back();
    }

    std::deque<Value> values_;
    std::size_t position_{};
    std::size_t bound_;
};

}
