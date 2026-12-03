"""Runs tools/tests/check_cloud_setup.sh, the stubbed checks of tools/cloud_setup.sh, so the
unittest run of the tools' tests in CI covers them too; no network, no root.

Run: python3 -m unittest discover -s tools/tests
"""

from __future__ import annotations

import shutil
import subprocess
import unittest
from pathlib import Path

CHECK = Path(__file__).resolve().parent / "check_cloud_setup.sh"


@unittest.skipUnless(shutil.which("bash"), "cloud_setup.sh needs bash")
class CloudSetup(unittest.TestCase):
    def test_stubbed_entry_points_and_failures(self):
        result = subprocess.run(["bash", "-x", str(CHECK)], capture_output=True, text=True)
        # The trace (-x) shows the failing check.
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr[-4000:])


if __name__ == "__main__":
    unittest.main()
