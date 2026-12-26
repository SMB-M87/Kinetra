from __future__ import annotations

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CORES = 4
MERGED = ("environment", "cacheVariables")


def resolved(presets: dict[str, dict], name: str) -> dict:
    own = presets[name]
    parents = own.get("inherits", [])
    result = {key: value for key, value in own.items() if key not in ("inherits", "hidden", "name")}
    for parent in [parents] if isinstance(parents, str) else parents:
        for key, value in resolved(presets, parent).items():
            if key in MERGED:
                result[key] = {**value, **result.get(key, {})}
            else:
                result.setdefault(key, value)
    return result


class NativeTestPresetsOfCi(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        data = json.loads((ROOT / "CMakePresets.json").read_text(encoding="utf-8"))
        tests = {preset["name"]: preset for preset in data["testPresets"]}
        workflows = {preset["name"]: preset["steps"] for preset in data["workflowPresets"]}
        ci = (ROOT / ".github/workflows/ci.yml").read_text(encoding="utf-8")
        names = {step["name"] for workflow in re.findall(r"cmake --workflow --preset ([\w-]+)", ci)
                 for step in workflows[workflow] if step["type"] == "test"}
        cls.presets = {name: resolved(tests, name) for name in names - {"web"}}

    def test_every_native_suite_uses_all_cores_of_the_runner(self) -> None:
        self.assertLessEqual({"ci", "headless", "gles3", "windows-native", "windows-headless"}, set(self.presets))
        for name, preset in self.presets.items():
            with self.subTest(preset=name):
                self.assertEqual(preset["execution"].get("jobs"), CORES)

    def test_a_parallel_suite_still_shows_a_failure_and_refuses_to_run_nothing(self) -> None:
        for name, preset in self.presets.items():
            with self.subTest(preset=name):
                self.assertEqual(preset["execution"].get("noTestsAction"), "error")
                self.assertIs(preset["output"].get("outputOnFailure"), True)

    def test_a_parallel_suite_still_draws_in_software(self) -> None:
        for name in ("ci", "gles3"):
            with self.subTest(preset=name):
                self.assertEqual(self.presets[name]["environment"],
                                 {"SDL_VIDEODRIVER": "offscreen", "LIBGL_ALWAYS_SOFTWARE": "1"})


if __name__ == "__main__":
    unittest.main()
