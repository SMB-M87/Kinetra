from __future__ import annotations

import ast
import subprocess
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import red_main_watch as w  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
REPO = "SMB-M87/Kinetra"
RED_SHA = "b" * 40
GREEN_SHA = "a" * 40
BUILD = "Full build and test (runtime, warnings as errors, graphics tests with software OpenGL)"
SETUP = "Run msys2/setup-msys2@v2"
EVIDENCE = "Keep a failed test's evidence"
RUNNER_STEPS = ("Set up job",)


def job(name: str, conclusion: str | None, steps: list[tuple[str, str]] | None = None) -> dict:
    return {"name": name, "conclusion": conclusion,
            "steps": [{"name": n, "conclusion": c} for n, c in steps or []]}


def main_run(**failed: list[tuple[str, str]]) -> list[dict]:
    names = ["changes", "linux", "web", "windows (UCRT64)", "windows (CLANG64)", "lab"]
    jobs = [job(n, "failure", failed[n]) if n in failed else job(n, "success") for n in names]
    return jobs + [job("checks", "failure" if failed else "success")]


GREEN = main_run()
RED = main_run(linux=[(BUILD, "failure")])
DOCS_ONLY = [job("changes", "success"), job("linux", "skipped"), job("web", "skipped"),
             job("windows (${{ matrix.msystem }})", "skipped"), job("lab", "skipped"),
             job("checks", "success")]
CANCELLED = [job("changes", "success"), job("linux", "cancelled"), job("web", "success")]


class Stub:
    def __init__(self, jobs: dict[int, list[dict]], issues: list[dict] | None = None,
                 earlier: list[tuple[int, str]] | None = None) -> None:
        self.jobs = jobs
        self.issues = issues or []
        self.earlier = earlier or []
        self.writes: list[tuple[str, str, dict]] = []
        self.reads: list[str] = []

    def __call__(self, path: str, method: str = "GET", fields: dict | None = None) -> object:
        if method != "GET":
            self.writes.append((method, path, fields or {}))
            return {"number": 900}
        self.reads.append(path)
        if "/jobs?" in path:
            run = int(path.split("/runs/")[1].split("/")[0])
            return {"jobs": self.jobs[run]}
        if "/issues?" in path:
            return self.issues
        if "/workflows/" in path:
            return {"workflow_runs": [{"id": i, "head_sha": s} for i, s in self.earlier]}
        if "/compare/" in path:
            return {"commits": [{"commit": {"message": "Merge pull request #12 from o/x\n\nt"}},
                                {"commit": {"message": "fix: a commit inside it"}},
                                {"commit": {"message": "Merge pull request #13 from o/y"}}]}
        raise AssertionError(f"unexpected path {path}")


def run(stub: Stub, run_id: int, sha: str = RED_SHA) -> str | None:
    return w.watch(stub, REPO, run_id, sha, log=lambda _: None)


class StateTests(unittest.TestCase):
    def test_states(self) -> None:
        self.assertEqual(w.main_state(GREEN), "green")
        self.assertEqual(w.main_state(RED), "red")
        self.assertEqual(w.main_state(DOCS_ONLY), "none")
        self.assertEqual(w.main_state(CANCELLED), "none")

    def test_every_job_counts_but_checks(self) -> None:
        for name in ("changes", "linux", "web", "windows (UCRT64)", "windows (CLANG64)", "lab"):
            with self.subTest(name=name):
                self.assertEqual(w.main_state(main_run(**{name: [("Run it", "failure")]})), "red")
        self.assertEqual(w.main_state(GREEN[:-1] + [job("checks", "failure")]), "green")
        self.assertEqual(w.main_state(GREEN + [job("web", "timed_out")]), "red")

    def test_infrastructure_steps(self) -> None:
        for step in ("Install Ubuntu's packages", SETUP, "Set up job", w.NO_STEP,
                     "Restore the compiler cache", "Install the Emscripten SDK"):
            self.assertTrue(w.is_infra(step), step)
        for step in (BUILD, "Format check (clang-format)", "Build Lab and its tests (dev preset)"):
            self.assertFalse(w.is_infra(step), step)
        self.assertFalse(w.is_infra(w.TIMED_OUT))
        self.assertTrue(w.is_infra(f"{SETUP} {w.TIMED_OUT}"))

    def test_decide_never_opens_a_second_issue(self) -> None:
        self.assertEqual(w.decide("red", None), "open")
        self.assertIsNone(w.decide("red", 7))
        self.assertEqual(w.decide("green", 7), "close")
        self.assertIsNone(w.decide("green", None))
        self.assertIsNone(w.decide("none", 7))


class WatchTests(unittest.TestCase):
    def test_a_red_run_opens_one_issue_naming_the_range(self) -> None:
        stub = Stub({50: RED, 49: CANCELLED, 48: GREEN},
                    earlier=[(50, RED_SHA), (49, "c" * 40), (48, GREEN_SHA)])
        self.assertEqual(run(stub, 50), "open")
        self.assertEqual(len(stub.writes), 1)
        method, path, fields = stub.writes[0]
        self.assertEqual((method, path), ("POST", f"repos/{REPO}/issues"))
        self.assertEqual(fields["title"], w.TITLE)
        self.assertEqual(fields["labels"], ["now"])
        body = fields["body"]
        self.assertIn(f"- `linux`: step \"{BUILD}\"\n", body)
        self.assertNotIn("`checks`", body)
        self.assertIn(f"compare/{GREEN_SHA}...{RED_SHA}", body)
        self.assertIn("#12, #13", body)
        self.assertIn("/actions/runs/50", body)
        self.assertNotIn("Every failure is infrastructure", body)

    def test_an_open_issue_is_looked_up_among_the_bots_issues(self) -> None:
        stub = Stub({51: RED}, issues=[{"number": 7, "title": w.TITLE}])
        self.assertIsNone(run(stub, 51))
        self.assertEqual(stub.writes, [])
        self.assertIn(f"creator={w.BOT}", next(p for p in stub.reads if "/issues?" in p))

    def test_a_pull_request_with_the_title_is_not_the_issue(self) -> None:
        stub = Stub({52: GREEN}, issues=[{"number": 8, "title": w.TITLE, "pull_request": {}}])
        self.assertIsNone(run(stub, 52))
        self.assertEqual(stub.writes, [])

    def test_a_green_run_closes_the_open_issue(self) -> None:
        stub = Stub({53: GREEN}, earlier=[(53, GREEN_SHA)],
                    issues=[{"number": 7, "title": "other"}, {"number": 9, "title": w.TITLE}])
        self.assertEqual(run(stub, 53, GREEN_SHA), "close")
        self.assertEqual([(m, p) for m, p, _ in stub.writes],
                         [("POST", f"repos/{REPO}/issues/9/comments"),
                          ("PATCH", f"repos/{REPO}/issues/9")])
        self.assertEqual(stub.writes[1][2]["state"], "closed")

    def test_a_cancelled_or_docs_only_run_writes_nothing(self) -> None:
        for jobs in (CANCELLED, DOCS_ONLY):
            stub = Stub({54: jobs}, issues=[{"number": 9, "title": w.TITLE}])
            self.assertIsNone(run(stub, 54))
            self.assertEqual(stub.writes, [])

    def test_a_failed_msys2_setup_is_infrastructure(self) -> None:
        stalled = main_run(**{"windows (UCRT64)": [(SETUP, "failure")]})
        stub = Stub({55: stalled, 54: GREEN}, earlier=[(55, RED_SHA), (54, GREEN_SHA)])
        self.assertEqual(run(stub, 55), "open")
        body = stub.writes[0][2]["body"]
        self.assertIn(f"`windows (UCRT64)`: step \"{SETUP}\" (infrastructure)", body)
        self.assertIn("Every failure is infrastructure", body)

    def test_a_timed_out_job_names_the_running_step(self) -> None:
        hung = main_run()
        hung[1] = job("linux", "timed_out", [("Install Ubuntu's packages", "success"), (BUILD, "cancelled")])
        stub = Stub({59: hung, 54: GREEN}, earlier=[(59, RED_SHA), (54, GREEN_SHA)])
        self.assertEqual(run(stub, 59), "open")
        body = stub.writes[0][2]["body"]
        self.assertIn(f"`linux`: step \"{BUILD} {w.TIMED_OUT}\"\n", body)
        self.assertEqual(w.failures([job("web", "timed_out")]), [("web", w.TIMED_OUT)])

    def test_a_rerun_of_an_older_run_decides_nothing(self) -> None:
        stub = Stub({60: GREEN, 61: RED}, issues=[{"number": 9, "title": w.TITLE}],
                    earlier=[(61, RED_SHA), (60, GREEN_SHA)])
        self.assertIsNone(run(stub, 60, GREEN_SHA))
        self.assertEqual(stub.writes, [])

    def test_a_newer_docs_only_run_does_not_stop_the_decision(self) -> None:
        stub = Stub({64: GREEN, 65: DOCS_ONLY}, issues=[{"number": 9, "title": w.TITLE}],
                    earlier=[(65, "f" * 40), (64, GREEN_SHA)])
        self.assertEqual(run(stub, 64, GREEN_SHA), "close")

    def test_no_green_run_in_reach(self) -> None:
        stub = Stub({56: RED, 55: RED}, earlier=[(56, RED_SHA), (55, "e" * 40)])
        self.assertEqual(run(stub, 56), "open")
        self.assertIn(f"last {w.LOOKBACK} runs", stub.writes[0][2]["body"])

    def test_a_red_lab_job_alone_names_the_repair_in_lab(self) -> None:
        body = w.issue_body(REPO, 1, RED_SHA, [(w.LAB_JOB, BUILD)], GREEN_SHA, [])
        self.assertIn("Only `lab` is red. When Lab's own `main` is the cause, no Kinetra pull "
                      "request repairs it: fix Lab, then rerun the failed jobs of this run; its "
                      "green rerun closes this issue.", body)

    def test_a_red_lab_job_beside_a_red_build_names_no_lab_repair(self) -> None:
        body = w.issue_body(REPO, 1, RED_SHA, [("linux", BUILD), (w.LAB_JOB, BUILD)], GREEN_SHA, [])
        self.assertNotIn("Only `lab` is red", body)

    def test_the_lab_job_is_a_job_of_ci(self) -> None:
        ci = (ROOT / ".github/workflows/ci.yml").read_text(encoding="utf-8")
        self.assertIn(f"\n  {w.LAB_JOB}:\n", ci)

    def test_merged_pulls_are_capped(self) -> None:
        pulls = [f"#{n}" for n in range(w.MAX_LISTED + 5)]
        body = w.issue_body(REPO, 1, RED_SHA, [("linux", "s")], GREEN_SHA, pulls)
        self.assertIn("and 5 more", body)


class ContractTests(unittest.TestCase):
    def test_the_title_and_author_are_the_ones_merge_pr_refuses_on(self) -> None:
        tree = ast.parse((ROOT / "tools/merge_pr.py").read_text(encoding="utf-8"))
        values = {t.id: ast.literal_eval(n.value) for n in tree.body if isinstance(n, ast.Assign)
                  for t in n.targets if isinstance(t, ast.Name) and t.id in ("WATCH_TITLES", "BOT")}
        self.assertIn(w.TITLE, values["WATCH_TITLES"])
        self.assertEqual(values["BOT"], w.BOT)

    def test_the_workflow_runs_the_watch_on_mains_ci(self) -> None:
        text = (ROOT / ".github/workflows/after-ci.yml").read_text(encoding="utf-8")
        self.assertIn("workflows: [CI]", text)
        self.assertIn("branches: [main]", text)
        self.assertIn("issues: write", text)
        self.assertIn("python3 -B tools/red_main_watch.py", text)
        ci = (ROOT / ".github/workflows/ci.yml").read_text(encoding="utf-8")
        self.assertIn("name: CI\n", ci)
        self.assertIn("  checks:\n", ci)

    def test_the_issue_links_a_heading_that_exists(self) -> None:
        git = ["git", "-C", str(ROOT)]
        page = subprocess.run([*git, "show", "origin/wiki:way-of-working/Work-gate.md"],
                              capture_output=True, text=True)
        if page.returncode != 0:
            self.skipTest("no origin/wiki ref (git fetch origin wiki:refs/remotes/origin/wiki)")
        self.assertTrue(w.GATE.endswith("/wiki/Work-gate#when-main-is-red"))
        self.assertIn("\n## When main is red\n", page.stdout)


def ci_steps() -> tuple[list[str], list[str]]:
    lines = (ROOT / ".github/workflows/ci.yml").read_text(encoding="utf-8").splitlines()
    named, unnamed = [], []
    for line in lines:
        stripped = line.strip()
        if line.startswith("      - name: "):
            named.append(stripped[len("- name: "):])
        elif line.startswith("      - uses: "):
            unnamed.append("Run " + stripped[len("- uses: "):].split(" #", 1)[0])
    return named, unnamed


class EdgeTests(unittest.TestCase):
    def test_no_build_or_test_step_of_ci_counts_as_infrastructure(self) -> None:
        named, _ = ci_steps()
        self.assertIn(EVIDENCE, named)
        work = [s for s in named if any(k in s.lower() for k in ("build", "test", "check")) and s != EVIDENCE]
        self.assertIn(BUILD, work)
        self.assertIn("Build Lab and its tests (dev preset)", work)
        for step in work:
            with self.subTest(step=step):
                self.assertFalse(w.is_infra(step))
                self.assertFalse(w.is_infra(f"{step} {w.TIMED_OUT}"))

    def test_every_unnamed_action_step_of_ci_is_infrastructure(self) -> None:
        _, unnamed = ci_steps()
        self.assertTrue(any(s.startswith("Run msys2/setup-msys2@") for s in unnamed))
        self.assertTrue(any(s.startswith("Run actions/checkout@") for s in unnamed))
        for step in unnamed:
            with self.subTest(step=step):
                self.assertTrue(w.is_infra(step))

    def test_every_infrastructure_prefix_names_a_step_of_ci(self) -> None:
        named, unnamed = ci_steps()
        for prefix in w.INFRA_STEPS:
            with self.subTest(prefix=prefix):
                self.assertTrue(prefix in RUNNER_STEPS or any(s.startswith(prefix) for s in named + unnamed))

    def test_a_failed_evidence_upload_does_not_hide_the_red_build(self) -> None:
        self.assertTrue(w.is_infra(EVIDENCE))
        red = main_run(linux=[(BUILD, "failure"), (EVIDENCE, "failure")])
        self.assertEqual(w.failures(red), [("linux", BUILD)])

    def test_a_rerun_of_an_older_red_run_opens_nothing(self) -> None:
        stub = Stub({70: RED, 71: GREEN}, earlier=[(71, GREEN_SHA), (70, RED_SHA)])
        self.assertIsNone(run(stub, 70))
        self.assertEqual(stub.writes, [])

    def test_a_newer_red_run_lets_an_older_red_run_open_nothing(self) -> None:
        stub = Stub({72: RED, 73: RED, 69: GREEN},
                    earlier=[(73, "d" * 40), (72, RED_SHA), (69, GREEN_SHA)])
        self.assertIsNone(run(stub, 72))
        self.assertEqual(stub.writes, [])

    def test_a_job_timed_out_while_setting_up_is_infrastructure(self) -> None:
        hung = main_run()
        hung[1] = job("linux", "timed_out", [("Set up job", "success"),
                                             ("Install Ubuntu's packages", "cancelled"),
                                             (BUILD, "skipped")])
        stub = Stub({74: hung, 68: GREEN}, earlier=[(74, RED_SHA), (68, GREEN_SHA)])
        self.assertEqual(run(stub, 74), "open")
        body = stub.writes[0][2]["body"]
        self.assertIn(f"`linux`: step \"Install Ubuntu's packages {w.TIMED_OUT}\" (infrastructure)", body)
        self.assertIn("Every failure is infrastructure", body)

    def test_a_red_build_beside_a_red_setup_is_not_only_infrastructure(self) -> None:
        mixed = main_run(**{"windows (UCRT64)": [(SETUP, "failure")], "linux": [(BUILD, "failure")]})
        stub = Stub({75: mixed, 67: GREEN}, earlier=[(75, RED_SHA), (67, GREEN_SHA)])
        self.assertEqual(run(stub, 75), "open")
        self.assertNotIn("Every failure is infrastructure", stub.writes[0][2]["body"])

    def test_the_watch_runs_only_for_pushes_to_this_repository(self) -> None:
        text = (ROOT / ".github/workflows/after-ci.yml").read_text(encoding="utf-8")
        self.assertIn("github.event.workflow_run.event == 'push'", text)
        self.assertIn("github.event.workflow_run.head_repository.full_name == github.repository", text)
        self.assertIn("actions: read", text)
        self.assertIn("ref: main", text)


if __name__ == "__main__":
    unittest.main()
