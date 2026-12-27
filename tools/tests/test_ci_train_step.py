from __future__ import annotations

import re
import subprocess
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


def context(base: str | None, changes: str = "success", skip_build: str = "false", train_run: str = "",
            ref: str = "refs/heads/main", own_gate: str = "false") -> dict:
    pull = {"number": 7, "base": {"ref": base}} if base else None
    return {
        "github": {"event": {"pull_request": pull, "before": "before"}, "repository": "o/r",
                   "event_name": "pull_request" if base else "push", "ref": "refs/pull/7/merge" if base else ref},
        "needs": {"changes": {"result": changes, "outputs": {"skip_build": skip_build, "train_run": train_run}}},
        "steps": {"decide": {"outputs": {"skip_build": skip_build, "own_gate": own_gate}}},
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
        env = {"CHANGES": changes, "SKIP": skip, "TRAIN_STEP": step, "TRAIN_RUN": "", "TRAIN": "skipped",
               **{job.upper(): other.get(job, result) for job in HEAVY}}
        with tempfile.TemporaryDirectory() as folder:
            return run_step(script, Path(folder), env).returncode

    def test_every_job_but_the_light_ones_is_heavy(self) -> None:
        self.assertEqual(set(self.jobs) - {"changes", "checks", "train"}, set(HEAVY))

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

    def test_a_push_to_a_train_runs_everything_under_a_gate_of_its_own(self) -> None:
        values = context(None, ref="refs/heads/integration/views")
        self.assertEqual(self.heavy(values), set(HEAVY))
        self.assertEqual(render(self.jobs["checks"]["name"], values), mp.TRAIN_BRANCH)
        self.assertEqual(self.reported(values, "success"), 0)
        self.assertNotEqual(self.reported(values, "skipped"), 0)

    def test_a_push_to_a_train_is_compared_with_main_and_not_with_the_step_before(self) -> None:
        base = next(s for s in self.jobs["changes"]["steps"] if s.get("id") == "decide")["env"]["BASE"]
        self.assertEqual(render(base, context(None, ref="refs/heads/integration/views")), "origin/main")
        self.assertEqual(render(base, context(None)), "before")

    def test_only_main_saves_the_compiler_cache(self) -> None:
        saves = [step for job in HEAVY for step in self.jobs[job]["steps"]
                 if step.get("name") == "Save the compiler cache (main only)"]
        self.assertEqual(len(saves), 3)
        for step in saves:
            self.assertTrue(holds(step["if"], context(None)))
            self.assertFalse(holds(step["if"], context(None, ref="refs/heads/integration/views")))
            self.assertFalse(holds(step["if"], context("main")))

    def test_a_train_reads_the_run_of_its_branch_and_builds_nothing(self) -> None:
        values = context("main", train_run="42")
        self.assertEqual(self.heavy(values), set())
        self.assertTrue(holds(self.jobs["train"]["if"], values))
        self.assertFalse(holds(self.jobs["train"]["if"], context("main")))
        self.assertEqual(render(self.jobs["checks"]["name"], values), mp.GATE)
        for result, passes in (("success", True), ("failure", False), ("cancelled", False), ("skipped", False)):
            with self.subTest(result=result):
                self.assertEqual(self.reported(values, "skipped", result) == 0, passes)
        self.assertNotEqual(self.reported(context("main", "failure", train_run="42"), "skipped", "success"), 0)

    def test_a_train_that_reads_a_run_is_still_red_when_a_build_of_its_own_did_not_pass(self) -> None:
        for job in HEAVY:
            for result in ("failure", "cancelled"):
                with self.subTest(job=job, result=result):
                    script = self.jobs["checks"]["steps"][0]["run"]
                    env = {"CHANGES": "success", "SKIP": "false", "TRAIN_STEP": "false", "TRAIN_RUN": "42",
                           "TRAIN": "success", **{name.upper(): "skipped" for name in HEAVY}, job.upper(): result}
                    with tempfile.TemporaryDirectory() as folder:
                        self.assertNotEqual(run_step(script, Path(folder), env).returncode, 0)

    def test_a_train_waits_as_long_as_the_run_of_its_branch_may_take(self) -> None:
        longest = (self.jobs["changes"]["timeout-minutes"] + max(self.jobs[job]["timeout-minutes"] for job in HEAVY)
                   + self.jobs["checks"]["timeout-minutes"])
        self.assertGreaterEqual(self.jobs["train"]["timeout-minutes"], longest,
                                "a run that ends green within its own limits would make the train red")

    def test_every_job_that_reads_a_run_may_read_it(self) -> None:
        readers = {name: job for name, job in self.jobs.items()
                   if any("tools/train_run.py" in step.get("run", "") for step in job["steps"])}
        self.assertEqual(set(readers), {"changes", "train"})
        for name, job in readers.items():
            with self.subTest(job=name):
                self.assertEqual(job["permissions"].get("actions"), "read")
                step = next(s for s in job["steps"] if "tools/train_run.py" in s.get("run", ""))
                self.assertEqual(step["env"]["GITHUB_TOKEN"], "${{ github.token }}")
        self.assertEqual(readers["changes"]["permissions"].get("pull-requests"), "read")

    def test_only_a_train_of_this_repository_into_main_looks_for_a_run(self) -> None:
        step = next(s for s in self.jobs["changes"]["steps"] if s.get("id") == "train")
        for base, head, repo, skip, looks in (("main", "integration/views", "o/r", "false", True),
                                              ("main", "feat/x", "o/r", "false", False),
                                              ("main", "integration/views", "fork/r", "false", False),
                                              ("main", "integration/views", "o/r", "true", False),
                                              ("integration/all", "integration/views", "o/r", "false", False)):
            with self.subTest(base=base, head=head, repo=repo, skip=skip):
                values = context(base, skip_build=skip)
                values["github"]["event"]["pull_request"]["head"] = {"ref": head, "repo": {"full_name": repo}}
                self.assertEqual(holds(step["if"], values), looks)

    def test_a_train_that_changes_what_reads_the_run_builds(self) -> None:
        step = next(s for s in self.jobs["changes"]["steps"] if s.get("id") == "train")
        for own_gate, looks in (("false", True), ("true", False), ("", False)):
            with self.subTest(own_gate=own_gate):
                values = context("main", own_gate=own_gate)
                values["github"]["event"]["pull_request"]["head"] = {"ref": "integration/views",
                                                                     "repo": {"full_name": "o/r"}}
                self.assertEqual(holds(step["if"], values), looks)

    def test_a_train_behind_main_does_not_look_for_a_run(self) -> None:
        script = next(s for s in self.jobs["changes"]["steps"] if s.get("id") == "train")["run"]
        for behind in (False, True):
            with self.subTest(behind=behind), tempfile.TemporaryDirectory() as folder:
                root = Path(folder)

                def git(*args: str) -> str:
                    return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com", *args],
                                          cwd=root, check=True, capture_output=True, text=True).stdout.strip()

                def commit(name: str) -> None:
                    (root / name).write_text(name)
                    git("add", name)
                    git("commit", "-q", "-m", name)

                git("init", "-q", "-b", "main")
                commit("base")
                git("checkout", "-q", "-b", "integration/views")
                commit("step")
                head = git("rev-parse", "HEAD")
                git("checkout", "-q", "main")
                if behind:
                    commit("newer")
                git("merge", "-q", "--no-ff", "-m", "merge", "integration/views")
                (root / "bin").mkdir()
                (root / "bin/python3").write_text("#!/bin/sh\necho LOOKED \"$@\"\n")
                (root / "bin/python3").chmod(0o755)
                done = run_step(script, root, {"HEAD": head, "BRANCH": "integration/views", "PR": "7",
                                               "GITHUB_REPOSITORY": "o/r", "PATH": f"{root / 'bin'}:/usr/bin:/bin"})
                self.assertEqual(done.returncode, 0, done.stderr)
                self.assertEqual("LOOKED" in done.stdout, not behind)

    def reported(self, values: dict, result: str, train: str = "skipped") -> int:
        values["needs"]["train"] = {"result": train}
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
