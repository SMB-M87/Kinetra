from __future__ import annotations

import re
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import merge_pr as mp  # noqa: E402
from test_ci_concurrency import CI, HAVE_YAML, Expression, render  # noqa: E402
from test_workflow_hardening import run_step  # noqa: E402

if HAVE_YAML:
    import yaml

HEAVY = ("linux", "windows", "web", "lab")
DOCS_STEP = "Documentation links (no build needed)"


def context(base: str | None, changes: str = "success", skip_build: str = "false") -> dict:
    pull = {"number": 7, "base": {"ref": base}} if base else None
    return {
        "github": {"event": {"pull_request": pull}},
        "needs": {"changes": {"result": changes, "outputs": {"skip_build": skip_build}}},
        "steps": {"decide": {"outputs": {"skip_build": skip_build}}},
        "functions": {"cancelled": False, "always": True},
    }


def holds(condition: str, values: dict) -> bool:
    inner = re.fullmatch(r"\$\{\{(.*)\}\}", condition.strip())
    return bool(Expression(inner.group(1) if inner else condition, values).value())


@unittest.skipUnless(HAVE_YAML, "PyYAML is missing")
class TrainStepCi(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.jobs = yaml.safe_load(CI.read_text(encoding="utf-8"))["jobs"]

    def heavy(self, values: dict) -> set[str]:
        return {job for job in HEAVY if holds(self.jobs[job]["if"], values)}

    def gate_name(self, base: str | None) -> str:
        return render(self.jobs["checks"]["name"], context(base))

    def gate(self, step: str, changes: str, skip: str, result: str, **other: str) -> int:
        script = self.jobs["checks"]["steps"][0]["run"]
        env = {"CHANGES": changes, "SKIP": skip, "TRAIN_STEP": step,
               **{job.upper(): other.get(job, result) for job in HEAVY}}
        with tempfile.TemporaryDirectory() as folder:
            return run_step(script, Path(folder), env).returncode

    def test_every_job_but_the_light_ones_is_heavy(self) -> None:
        self.assertEqual(set(self.jobs) - {"changes", "checks"}, set(HEAVY))

    def test_a_step_never_starts_a_heavy_job(self) -> None:
        for changes in ("success", "failure"):
            for skip_build in ("true", "false", ""):
                with self.subTest(changes=changes, skip_build=skip_build):
                    self.assertEqual(self.heavy(context("integration/views", changes, skip_build)), set())

    def test_main_a_stack_and_a_push_start_every_heavy_job(self) -> None:
        for base in ("main", "feat/integration/x", "integration", None):
            for changes, skip_build in (("success", "false"), ("success", ""), ("failure", "true")):
                with self.subTest(base=base, changes=changes, skip_build=skip_build):
                    self.assertEqual(self.heavy(context(base, changes, skip_build)), set(HEAVY))

    def test_a_docs_only_pull_request_into_main_starts_no_heavy_job(self) -> None:
        self.assertEqual(self.heavy(context("main", "success", "true")), set())

    def test_the_docs_check_runs_where_linux_does_not(self) -> None:
        step = next(s for s in self.jobs["changes"]["steps"] if s.get("name") == DOCS_STEP)
        for base, skip_build, runs in (("integration/views", "false", True), ("integration/views", "", True),
                                       ("main", "true", True), ("main", "false", False), (None, "false", False)):
            with self.subTest(base=base, skip_build=skip_build):
                self.assertEqual(holds(step["if"], context(base, skip_build=skip_build)), runs)

    def test_a_step_never_reports_the_check_that_main_requires(self) -> None:
        self.assertEqual(self.gate_name("integration/views"), mp.TRAIN_STEP)
        for base in ("main", "feat/x", None):
            with self.subTest(base=base):
                self.assertEqual(self.gate_name(base), mp.GATE)

    def test_the_gate_of_a_step_passes_on_green_light_checks_only(self) -> None:
        self.assertEqual(self.gate("true", "success", "false", "skipped"), 0)
        self.assertNotEqual(self.gate("true", "failure", "false", "skipped"), 0)
        self.assertNotEqual(self.gate("true", "cancelled", "", "skipped"), 0)

    def test_the_gate_of_main_is_unchanged(self) -> None:
        self.assertEqual(self.gate("false", "success", "false", "success"), 0)
        self.assertEqual(self.gate("false", "success", "true", "skipped"), 0)
        self.assertNotEqual(self.gate("false", "success", "false", "skipped"), 0)
        for job in HEAVY:
            for result in ("failure", "skipped", "cancelled"):
                with self.subTest(job=job, result=result):
                    self.assertNotEqual(self.gate("false", "success", "false", "success", **{job: result}), 0)


if __name__ == "__main__":
    unittest.main()
