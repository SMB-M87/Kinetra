from __future__ import annotations

import re
import signal
import tempfile
import unittest
from pathlib import Path

from test_ci_concurrency import CI, HAVE_YAML, Expression, render
from test_workflow_hardening import outputs, run_step

if HAVE_YAML:
    import yaml

LAB_SHA = "1111111aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
KINETRA_SHA = "2222222bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"
BASE_SHA = "3333333ccccccccccccccccccccccccccccccccc"
SLOWEST_START_OF_QUICK_TESTS_SECONDS = 664
QUICK_TESTS_STOPPED_UNFINISHED_SECONDS = 493
STATUS = re.compile(r"\b(success|failure|cancelled|always)\(\)")
TOOL = """#!/usr/bin/env bash
call="$(basename "$0") $*"
echo "$(basename "$PWD")\t$call" >> "$CALLS"
if [ -n "$STOP" ] && [ "${call%% *}" = ctest ]; then
  eval "$STOP"
fi
[ -n "$BREAKS" ] && [[ "$call" == "$BREAKS"* ]] && exit 8
exit 0
"""
STOPS = {
    "the tests end by themselves after the stop": "kill -INT $STEP",
    "the tests fail after the stop": "kill -INT $STEP; exit 8",
    "the tests ignore the first signal": "kill -INT $STEP; kill -TERM $STEP",
    "the tests get the signal too": "kill -INT $STEP; kill -INT $$",
    "only the tests die of a signal": "kill -KILL $$",
}


class Run:
    def __init__(
        self, job: dict, folder: Path, breaks: str, base: str | None, lab_pull: str, broken_step: str, stop: str
    ) -> None:
        self.folder = folder
        self.stop = stop
        self.red = False
        self.said = ""
        self.summary_file = folder / "summary.md"
        self.calls_file = folder / "calls.txt"
        for file in (self.summary_file, self.calls_file):
            file.touch()
        (folder / "lab").mkdir()
        tools = folder / "bin"
        tools.mkdir()
        for name in ("cmake", "ctest", "ccache"):
            (tools / name).write_text(TOOL, encoding="utf-8")
            (tools / name).chmod(0o755)
        self.env = {
            "PATH": f"{tools}:/usr/bin:/bin",
            "CALLS": str(self.calls_file),
            "BREAKS": breaks,
            "STOP": stop,
            "GITHUB_STEP_SUMMARY": str(self.summary_file),
        }
        pull = {"number": 7, "base": {"ref": "main", "sha": base}} if base else None
        self.values = {
            "github": {
                "event_name": "pull_request" if base else "push",
                "event": {"pull_request": pull},
                "repository": "SMB-M87/Kinetra",
                "server_url": "https://github.com",
            },
            "steps": {},
        }
        given = {
            "lab": {"pull": lab_pull, "ref": "main"},
            "place": {"lab_sha": LAB_SHA, "kinetra_sha": KINETRA_SHA},
        }
        placed = False
        for step in job["steps"]:
            key = step.get("id", "")
            written = {}
            if not self.starts(step):
                outcome = "skipped"
            elif key == broken_step and key:
                outcome = "failure"
            elif placed and "run" in step:
                outcome, written = self.execute(step)
            else:
                outcome = "success"
            placed = placed or key == "place"
            if key:
                self.values["steps"][key] = {"outcome": outcome, "outputs": given.get(key, written)}
            if outcome == "failure" and not step.get("continue-on-error"):
                self.red = True

    def starts(self, step: dict) -> bool:
        condition = str(step.get("if", "success()")).strip()
        inner = re.fullmatch(r"\$\{\{(.*)\}\}", condition, re.S)
        condition = inner.group(1) if inner else condition
        if not STATUS.search(condition):
            condition = f"success() && ({condition})"
        functions = {"success": not self.red, "failure": self.red, "cancelled": False, "always": True}
        return bool(Expression(condition, {**self.values, "functions": functions}).value())

    def execute(self, step: dict) -> tuple[str, dict]:
        env = {name: render(str(value), self.values) for name, value in step.get("env", {}).items()}
        output = self.folder / "output.txt"
        output.write_text("", encoding="utf-8")
        env["GITHUB_OUTPUT"] = str(output)
        script = "export STEP=$$\n" + step["run"]
        result = run_step(script, self.folder / step.get("working-directory", "."), {**self.env, **env})
        self.said += result.stdout
        stopped = self.stop and "ctest" in step["run"]
        return "success" if result.returncode == 0 and not stopped else "failure", outputs(output)

    @property
    def calls(self) -> list[list[str]]:
        lines = self.calls_file.read_text(encoding="utf-8").splitlines()
        return [line.split("\t") for line in lines if "\tccache" not in line]

    @property
    def errors(self) -> list[str]:
        return [line for line in self.said.splitlines() if line.startswith("::error")]

    @property
    def summary(self) -> str:
        return self.summary_file.read_text(encoding="utf-8")


@unittest.skipUnless(HAVE_YAML, "PyYAML is missing")
class LabJob(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        previous = signal.signal(signal.SIGINT, signal.default_int_handler)
        cls.addClassCleanup(signal.signal, signal.SIGINT, previous)
        cls.job = yaml.safe_load(CI.read_text(encoding="utf-8"))["jobs"]["lab"]

    def run_job(
        self,
        breaks: str = "",
        base: str | None = BASE_SHA,
        lab_pull: str = "",
        broken_step: str = "",
        stop: str = "",
    ) -> Run:
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        return Run(self.job, Path(folder.name), breaks, base, lab_pull, broken_step, stop)

    def test_a_green_job_builds_lab_and_then_runs_its_quick_tests(self) -> None:
        run = self.run_job()
        self.assertFalse(run.red)
        self.assertEqual(
            run.calls,
            [["lab", "cmake --preset dev"], ["lab", "cmake --build --preset dev"], ["lab", "ctest --preset dev-quick"]],
        )
        self.assertEqual(run.errors, [])
        self.assertEqual(run.summary, "")

    def test_a_failing_quick_test_makes_the_job_red(self) -> None:
        for base in (BASE_SHA, None):
            with self.subTest(base=base):
                self.assertTrue(self.run_job("ctest", base).red)

    def test_a_failing_quick_test_is_not_reported_as_a_broken_build(self) -> None:
        for base in (BASE_SHA, None):
            for lab_pull in ("", "1367"):
                with self.subTest(base=base, lab_pull=lab_pull):
                    run = self.run_job("ctest", base, lab_pull)
                    self.assertEqual(len(run.errors), 1)
                    for text in (run.errors[0], run.summary):
                        self.assertIn("fails its quick tests", text)
                        self.assertNotIn("does not build", text)

    def test_tests_stopped_by_the_time_limit_are_reported_as_unfinished(self) -> None:
        for stop, script in STOPS.items():
            for base in (BASE_SHA, None):
                for lab_pull, lab in (("", "Lab main"), ("1367", "SMB-M87/Kinetra-Lab#1367")):
                    with self.subTest(stop=stop, base=base, lab_pull=lab_pull):
                        run = self.run_job(base=base, lab_pull=lab_pull, stop=script)
                        self.assertTrue(run.red)
                        self.assertEqual(len(run.errors), 1)
                        for text in (run.errors[0], run.summary):
                            self.assertIn("its quick tests did not finish", text)
                            self.assertIn("time limit", text)
                            self.assertIn("re-run this job", text)
                            self.assertIn("query=branch%3Amain", text)
                            self.assertIn(f"{lab} at {LAB_SHA[:7]}", text)
                            self.assertIn(KINETRA_SHA[:7], text)
                            self.assertEqual(BASE_SHA[:7] in text, base is not None)
                            self.assertEqual("or that Lab pull request slows" in text, bool(lab_pull))
                            for wrong in ("fails its quick tests", "does not build", "the Lab fix", "dev-quick"):
                                self.assertNotIn(wrong, text)

    def quick_tests_step(self, ctest_status: int) -> tuple[int, dict]:
        step = next(step for step in self.job["steps"] if "ctest" in step.get("run", ""))
        with tempfile.TemporaryDirectory() as name:
            folder = Path(name)
            ctest = folder / "ctest"
            ctest.write_text(f"#!/usr/bin/env bash\nexit {ctest_status}\n", encoding="utf-8")
            ctest.chmod(0o755)
            output = folder / "output.txt"
            output.touch()
            env = {"PATH": f"{folder}:/usr/bin:/bin", "GITHUB_OUTPUT": str(output)}
            return run_step(step["run"], folder, env).returncode, outputs(output)

    def test_the_quick_tests_step_ends_with_the_status_of_ctest(self) -> None:
        for status in (0, 1, 8, 127, 128, 137):
            with self.subTest(status=status):
                self.assertEqual(self.quick_tests_step(status)[0], status)

    def test_only_a_status_below_that_of_a_signal_counts_as_finished(self) -> None:
        for status, finished in ((0, True), (1, True), (8, True), (127, True), (128, False), (130, False), (143, False)):
            with self.subTest(status=status):
                self.assertEqual(self.quick_tests_step(status)[1].get("finished") == "true", finished)

    def test_any_error_ctest_returns_by_itself_is_reported_as_failing_tests(self) -> None:
        for status in (1, 8, 127):
            for base in (BASE_SHA, None):
                for lab_pull in ("", "1367"):
                    with self.subTest(status=status, base=base, lab_pull=lab_pull):
                        run = self.run_job(base=base, lab_pull=lab_pull, stop=f"exit {status}")
                        self.assertEqual(len(run.errors), 1)
                        for text in (run.errors[0], run.summary):
                            self.assertIn("fails its quick tests", text)
                            self.assertNotIn("did not finish", text)
                            self.assertNotIn("time limit", text)

    def test_unfinished_tests_are_searched_for_a_failure_before_a_rerun_and_a_comparison(self) -> None:
        run = self.run_job(stop=STOPS["the tests ignore the first signal"])
        for text in (run.errors[0], run.summary):
            places = [text.index(part) for part in ("first look in its log", "re-run this job", "compare the step's")]
            self.assertEqual(places, sorted(places))

    def test_unfinished_tests_are_searched_for_every_mark_ctest_gives_a_failure(self) -> None:
        run = self.run_job(stop=STOPS["the tests ignore the first signal"])
        for text in (run.errors[0], run.summary):
            for mark in ("Failed", "Timeout", "Exception"):
                with self.subTest(mark=mark):
                    self.assertTrue("***" in text or mark in text, f"a test marked ***{mark} is overlooked")

    def test_unfinished_tests_are_searched_for_one_that_hangs(self) -> None:
        parts = ("started but have no result", "re-run this job", "stops again with the same test unfinished", "hangs")
        for base in (BASE_SHA, None):
            for lab_pull in ("", "1367"):
                with self.subTest(base=base, lab_pull=lab_pull):
                    run = self.run_job(base=base, lab_pull=lab_pull, stop=STOPS["the tests ignore the first signal"])
                    for text in (run.errors[0], run.summary):
                        for part in (*parts, "wiki/Work-workflow#the-lab-check"):
                            self.assertIn(part, text)
                        places = [text.index(part) for part in parts]
                        self.assertEqual(places, sorted(places))

    def test_a_broken_build_runs_no_tests_and_is_reported_as_one(self) -> None:
        for breaks in ("cmake --preset", "cmake --build"):
            for base in (BASE_SHA, None):
                with self.subTest(breaks=breaks, base=base):
                    run = self.run_job(breaks, base)
                    self.assertTrue(run.red)
                    self.assertNotIn(["lab", "ctest --preset dev-quick"], run.calls)
                    self.assertEqual(len(run.errors), 1)
                    for text in (run.errors[0], run.summary):
                        self.assertIn("does not build", text)
                        self.assertNotIn("quick tests", text)

    def test_a_red_lab_names_the_commits_and_the_lab_pull_request(self) -> None:
        for breaks in ("cmake --build", "ctest"):
            for base in (BASE_SHA, None):
                for lab_pull, lab in (("", "Lab main"), ("1367", "SMB-M87/Kinetra-Lab#1367")):
                    with self.subTest(breaks=breaks, base=base, lab_pull=lab_pull):
                        run = self.run_job(breaks, base, lab_pull)
                        for text in (run.errors[0], run.summary):
                            self.assertIn(f"{lab} at {LAB_SHA[:7]}", text)
                            self.assertIn(KINETRA_SHA[:7], text)
                            self.assertEqual(BASE_SHA[:7] in text, base is not None)

    def test_only_a_pull_request_on_lab_main_is_sent_to_an_open_lab_fix_first(self) -> None:
        advice = "first look for an open Lab pull request that moves external/Kinetra"
        for breaks in ("cmake --build", "ctest"):
            for base in (BASE_SHA, None):
                for lab_pull in ("", "1367"):
                    with self.subTest(breaks=breaks, base=base, lab_pull=lab_pull):
                        run = self.run_job(breaks, base, lab_pull)
                        for text in (run.errors[0], run.summary):
                            self.assertEqual(advice in text, base is not None and not lab_pull)
                            if advice in text:
                                self.assertLess(text.index(advice), text.index("Otherwise open the Lab fix"))

    def test_only_failing_tests_of_a_lab_pull_request_mention_a_missing_preset(self) -> None:
        advice = "has no preset dev-quick yet, merge Lab main into it first"
        for breaks in ("cmake --build", "ctest"):
            for base in (BASE_SHA, None):
                for lab_pull in ("", "1367"):
                    with self.subTest(breaks=breaks, base=base, lab_pull=lab_pull):
                        run = self.run_job(breaks, base, lab_pull)
                        for text in (run.errors[0], run.summary):
                            self.assertEqual(advice in text, breaks == "ctest" and bool(lab_pull))

    def test_a_job_that_never_placed_kinetra_in_lab_blames_no_one(self) -> None:
        run = self.run_job(broken_step="place")
        self.assertTrue(run.red)
        self.assertEqual(run.calls, [])
        self.assertEqual(run.errors, [])
        self.assertEqual(run.summary, "")

    def test_hanging_tests_end_before_the_job_does(self) -> None:
        steps = [step for step in self.job["steps"] if "ctest" in step.get("run", "")]
        self.assertEqual(len(steps), 1)
        self.assertLess(steps[0].get("timeout-minutes", 360), self.job["timeout-minutes"])

    def quick_tests_limit_seconds(self) -> int:
        steps = [step for step in self.job["steps"] if "ctest" in step.get("run", "")]
        self.assertEqual(len(steps), 1)
        return steps[0].get("timeout-minutes", 360) * 60

    def test_healthy_quick_tests_have_a_quarter_more_time_than_a_run_that_was_stopped(self) -> None:
        self.assertGreaterEqual(self.quick_tests_limit_seconds(), 1.25 * QUICK_TESTS_STOPPED_UNFINISHED_SECONDS)

    def test_hanging_tests_after_the_slowest_build_leave_a_minute_to_report(self) -> None:
        end = SLOWEST_START_OF_QUICK_TESTS_SECONDS + self.quick_tests_limit_seconds()
        self.assertLessEqual(end + 60, self.job["timeout-minutes"] * 60)


if __name__ == "__main__":
    unittest.main()
