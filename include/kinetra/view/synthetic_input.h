#pragma once

#include <kinetra/simulation/math.h>
#include <kinetra/view/input.h>

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace kinetra {

class SyntheticInput {
  public:
    SyntheticInput &press(Key key) {
        bool &held = input_.held.at(index(key));
        if (held)
            throw std::logic_error("SyntheticInput::press: the key is already down; release it first");
        held = input_.pressed[index(key)] = true;
        return *this;
    }

    SyntheticInput &release(Key key) {
        bool &held = input_.held.at(index(key));
        if (!held)
            throw std::logic_error("SyntheticInput::release: the key is not down");
        held = false;
        return *this;
    }

    SyntheticInput &tap(Key key) { return press(key).release(key); }

    SyntheticInput &press_other() {
        input_.other_pressed = true;
        return *this;
    }

    SyntheticInput &press_button(MouseButton button) {
        bool &down = this->down(button);
        if (down)
            throw std::logic_error(
                "SyntheticInput::press_button: the button is already down; release it first");
        down = clicked(button) = true;
        return *this;
    }

    SyntheticInput &release_button(MouseButton button) {
        bool &down = this->down(button);
        if (!down)
            throw std::logic_error("SyntheticInput::release_button: the button is not down");
        down = false;
        return *this;
    }

    SyntheticInput &click(MouseButton button = MouseButton::left) {
        return press_button(button).release_button(button);
    }

    SyntheticInput &move_to(Vec2 position) {
        input_.mouse = position;
        return *this;
    }

    SyntheticInput &scroll(float notches) {
        input_.wheel += notches;
        return *this;
    }

    SyntheticInput &type(std::string_view text) {
        input_.text += text;
        return *this;
    }

    SyntheticInput &drop(std::string_view path) {
        input_.dropped.emplace_back(path);
        return *this;
    }

    SyntheticInput &choose_file(std::string_view path) {
        return answer({FileOutcome::chosen, std::string(path), {}});
    }
    SyntheticInput &cancel_file() { return answer({}); }
    SyntheticInput &fail_file(std::string_view reason) {
        return answer({FileOutcome::failed, {}, std::string(reason)});
    }

    SyntheticInput &touch_down(std::int64_t id, Vec2 position) {
        if (!kinetra::touch_down(input_, id, position))
            throw std::logic_error("SyntheticInput::touch_down: the finger is already down; lift it first");
        return *this;
    }
    SyntheticInput &touch_move(std::int64_t id, Vec2 position) {
        if (!kinetra::touch_move(input_, id, position))
            throw std::logic_error("SyntheticInput::touch_move: the finger is not down");
        return *this;
    }
    SyntheticInput &touch_up(std::int64_t id) {
        const Finger *finger = finger_down(input_, id);
        if (!finger)
            throw std::logic_error("SyntheticInput::touch_up: the finger is not down");
        kinetra::touch_up(input_, id, finger->position);
        return *this;
    }
    SyntheticInput &touch_tap(std::int64_t id, Vec2 position) {
        return touch_down(id, position).touch_up(id);
    }
    SyntheticInput &lose_focus() {
        input_.fingers.clear();
        input_.held.fill(false);
        input_.mouse_down = input_.right_mouse_down = false;
        input_.focus_lost = true;
        return *this;
    }

    Input next_frame() {
        Input frame = input_;
        next_touch_frame(input_);
        input_.pressed.fill(false);
        input_.clicked = input_.right_clicked = false;
        input_.wheel = 0;
        input_.text.clear();
        input_.dropped.clear();
        input_.file.reset();
        input_.focus_lost = false;
        input_.other_pressed = false;
        return frame;
    }

  private:
    SyntheticInput &answer(FileAnswer given) {
        if (input_.file)
            throw std::logic_error("SyntheticInput: this frame already has a file dialog's answer");
        input_.file = std::move(given);
        return *this;
    }
    static std::size_t index(Key key) { return static_cast<std::size_t>(key); }
    bool &down(MouseButton button) {
        return button == MouseButton::left ? input_.mouse_down : input_.right_mouse_down;
    }
    bool &clicked(MouseButton button) {
        return button == MouseButton::left ? input_.clicked : input_.right_clicked;
    }

    Input input_;
};

}
