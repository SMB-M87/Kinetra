"""Tests of tools/check_test_input.py on text and on temporary files; no build.

Run: python3 -m unittest discover -s tools/tests
"""

from __future__ import annotations

import contextlib
import importlib.util
import io
import sys
import tempfile
import unittest
from pathlib import Path

TOOL = Path(__file__).resolve().parents[1] / "check_test_input.py"
spec = importlib.util.spec_from_file_location("check_test_input", TOOL)
check_test_input = importlib.util.module_from_spec(spec)
sys.modules["check_test_input"] = check_test_input
spec.loader.exec_module(check_test_input)


def reasons(code: str) -> list[str]:
    return [reason for _, reason in check_test_input.findings(code)]


class Findings(unittest.TestCase):
    def test_every_field_assigned_through_an_object_is_found(self):
        for line in (
            "input.pressed[std::size_t(Key::up)] = true;",
            "input.held[static_cast<std::size_t>(key)] = true;",
            "input.pressed = {};",
            "click.clicked = true;",
            "input.clicked = input.mouse_down = true;",
            "pick.right_clicked = true;",
            "input.right_mouse_down = right_down_;",
            "wheel.wheel = -100;",
            "typing.text = \"5\";",
            "input.text += characters;",
            "resting.mouse = {1, 1};",
            "resting.mouse.x += 1;",
            "unfocused.focus_lost = true;",
            "frames[2].clicked = true;",
            "session->input.wheel = 1;",
        ):
            with self.subTest(line=line):
                self.assertEqual(reasons(line), ["assigns a field of an Input"])

    def test_filled_keys_are_found(self):
        self.assertEqual(reasons("held.pressed.fill(false);"), ["fills the keys of an Input"])
        self.assertEqual(reasons("in.held.fill(true);"), ["fills the keys of an Input"])

    def test_a_constructed_input_is_found(self):
        for line in (
            "Input click;",
            "    kinetra::Input input;",
            "Input open{};",
            "CHECK_FALSE(error_panel::update(Input{}, message, viewport).captured);",
            "overlay.update(kinetra::Input(), camera);",
        ):
            with self.subTest(line=line):
                self.assertEqual(reasons(line), ["constructs an Input"])

    def test_what_a_test_on_the_device_writes_is_not_found(self):
        for line in (
            "const Input frame = device.next_frame();",
            "Input click = pointer.click().next_frame();",
            "void advance(double elapsed, const Input &input, Camera2D &) override {",
            "bool update(const kinetra::Input &input) { return overlay.update(input, camera); }",
            "CHECK(scripted.pressed == window.pressed);",
            "CHECK(frame.wheel == 0.75f);",
            "CHECK(frame.held[index] == (index == static_cast<std::size_t>(Key::w)));",
            "clicked = input.clicked;",
            "SyntheticInput device;",
            "device.move_to({3, 4}).click().scroll(1);",
            "using kinetra::Input;",
            "std::vector<Input> frames;",
        ):
            with self.subTest(line=line):
                self.assertEqual(reasons(line), [])

    def test_other_types_with_similar_members_are_not_found(self):
        for line in (
            "event.wheel.y = 2;",
            "event.wheel.preciseY = 2.f;",
            "text.type = SDL_TEXTINPUT;",
            "entries = {{.label = \"RATE\", .text = \"5\"}};",
            "h.menu.visible = true;",
        ):
            with self.subTest(line=line):
                self.assertEqual(reasons(line), [])

    def test_comments_are_not_searched(self):
        self.assertEqual(reasons("// input.clicked = true; was how a test wrote a click"), [])
        self.assertEqual(reasons("device.click(); // not input.clicked = true"), [])

    def test_line_numbers_and_one_finding_per_line(self):
        code = "SyntheticInput device;\nInput input;\n\ninput.clicked = input.mouse_down = true;\n"
        self.assertEqual(
            check_test_input.findings(code),
            [(2, "constructs an Input"), (4, "assigns a field of an Input")],
        )


class CommandLine(unittest.TestCase):
    def run_tool(self, *arguments: str) -> tuple[int, str, str]:
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            status = check_test_input.main(list(arguments))
        return status, out.getvalue(), err.getvalue()

    def test_a_directory_is_searched_through_its_subdirectories(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "clean_tests.cpp").write_text("SyntheticInput device;\n", encoding="utf-8")
            (root / "nested").mkdir()
            (root / "nested" / "helper.h").write_text("\nInput input;\n", encoding="utf-8")
            (root / "notes.md").write_text("Input input;\n", encoding="utf-8")
            status, out, err = self.run_tool(directory)
        self.assertEqual(status, 1)
        self.assertEqual(len(out.splitlines()), 1)
        self.assertIn("helper.h:2: constructs an Input", out)
        self.assertIn("1 finding(s)", err)

    def test_clean_files_pass(self):
        with tempfile.TemporaryDirectory() as directory:
            (Path(directory) / "tests.cpp").write_text("SyntheticInput device;\n", encoding="utf-8")
            status, out, _ = self.run_tool(directory)
        self.assertEqual(status, 0)
        self.assertIn("No test makes or fills an Input itself", out)

    def test_a_single_file_can_be_given(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "tests.cpp"
            path.write_text("click.clicked = true;\n", encoding="utf-8")
            status, out, _ = self.run_tool(str(path))
        self.assertEqual(status, 1)
        self.assertIn("tests.cpp:1: assigns a field of an Input", out)

    def test_a_missing_path_is_an_error(self):
        status, _, err = self.run_tool("/no/such/directory")
        self.assertEqual(status, 2)
        self.assertIn("no such path", err)

    def test_this_repository_passes(self):
        status, _, _ = self.run_tool()
        self.assertEqual(status, 0)


if __name__ == "__main__":
    unittest.main()
