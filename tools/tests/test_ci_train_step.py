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

    def test_the_pull_request_of_the_train_runs_everything(self) -> None:
        values = context("main")
        values["github"]["head_ref"] = "integration/views"
        values["github"]["event"]["pull_request"]["head"] = {"ref": "integration/views"}
        self.assertEqual(self.heavy(values), set(HEAVY))
        self.assertEqual(render(self.jobs["checks"]["name"], values), mp.GATE)
        self.assertNotEqual(self.reported(values, "skipped"), 0)
        self.assertEqual(self.reported(values, "success"), 0)

    def reported(self, values: dict, result: str) -> int:
        for job in HEAVY:
            values["needs"][job] = {"result": result}
        step = self.jobs["checks"]["steps"][0]
        env = {name: render(str(value), values) for name, value in step["env"].items()}
        with tempfile.TemporaryDirectory() as folder:
            return run_step(step["run"], Path(folder), env).returncode

    def test_the_gate_accepts_skipped_builds_by_the_base_of_the_event(self) -> None:
        for base, skip_build, passes in (("integration/views", "false", True), ("integration/views", "", True),
                                         ("integration/views", "true", True), ("main", "true", True),
                                         ("main", "false", False), ("main", "", False),
                                         ("feat/x", "false", False), (None, "false", False)):
            with self.subTest(base=base, skip_build=skip_build):
                self.assertEqual(self.reported(context(base, skip_build=skip_build), "skipped") == 0, passes)

    def test_a_red_light_check_fails_the_gate_of_a_step(self) -> None:
        for changes in ("failure", "cancelled", "skipped"):
            for skip_build in ("true", "false", ""):
                with self.subTest(changes=changes, skip_build=skip_build):
                    self.assertNotEqual(self.reported(context("integration/views", changes, skip_build), "skipped"), 0)

    def test_a_build_that_ran_and_failed_fails_the_gate_of_a_step(self) -> None:
        for job in HEAVY:
            for result in ("failure", "cancelled"):
                with self.subTest(job=job, result=result):
                    self.assertNotEqual(self.gate("true", "success", "false", "skipped", **{job: result}), 0)

    def test_the_gate_reports_after_any_result_of_every_job(self) -> None:
        gate = self.jobs["checks"]
        self.assertEqual(set(gate["needs"]), set(self.jobs) - {"checks"})
        for base in ("integration/views", "main"):
            for cancelled in (False, True):
                with self.subTest(base=base, cancelled=cancelled):
                    values = context(base, "failure")
                    values["functions"]["cancelled"] = cancelled
                    self.assertTrue(holds(gate["if"], values))

    def test_a_step_keeps_the_comment_check_and_actionlint(self) -> None:
        values = context("integration/views")
        values["steps"]["decide"]["outputs"]["workflows"] = "true"
        self.assertTrue(holds(self.jobs["changes"].get("if", "true"), values))
        for tool in ("tools/check_comments.py", "RUNNER_TEMP/actionlint", "tools/check_docs.py"):
            with self.subTest(tool=tool):
                steps = [step for step in self.jobs["changes"]["steps"] if tool in step.get("run", "")]
                self.assertEqual(len(steps), 1)
                self.assertTrue(holds(steps[0].get("if", "true"), values))
                self.assertNotIn("continue-on-error", steps[0])


if __name__ == "__main__":
    unittest.main()
