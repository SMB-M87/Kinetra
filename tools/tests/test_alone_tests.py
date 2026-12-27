from __future__ import annotations

import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


@unittest.skipIf(shutil.which("cmake") is None, "CMake is not installed")
class AloneTests(unittest.TestCase):
    def properties(self, *options: str) -> str:
        with tempfile.TemporaryDirectory() as folder:
            source = (ROOT / "cmake/KinetraTesting.cmake").read_text(encoding="utf-8")
            stubs = "".join(f"function({name})\nendfunction()\n" for name in
                            ("add_executable", "target_link_libraries", "doctest_discover_tests", "set_property"))
            script = Path(folder) / "run.cmake"
            script.write_text(stubs + re.sub(r"^include\(.*\)$", "", source, flags=re.M)
                              + f"\nkinetra_add_doctest(sample PREFIX sample SOURCES a.cpp LABELS graphics {' '.join(options)})\n",
                              encoding="utf-8")
            done = subprocess.run(["cmake", "-P", str(script)], cwd=folder, capture_output=True, text=True)
            self.assertEqual(done.returncode, 0, done.stderr)
            return (Path(folder) / "sample_properties.cmake").read_text(encoding="utf-8")

    def test_only_a_suite_that_asks_for_it_runs_alone(self) -> None:
        self.assertIn("RUN_SERIAL TRUE", self.properties("ALONE"))
        self.assertIn('LABELS "unit;graphics"', self.properties("ALONE"))
        self.assertNotIn("RUN_SERIAL", self.properties())

    def test_the_tests_that_read_the_focus_run_alone_on_windows(self) -> None:
        text = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
        self.assertRegex(text, r"if\(WIN32\)\s+set\(shares_the_desktop ALONE\)")
        self.assertRegex(text, r"kinetra_add_doctest\(kinetra_engine_runtime_tests [^)]*LABELS graphics \$\{shares_the_desktop\}\)")


if __name__ == "__main__":
    unittest.main()
