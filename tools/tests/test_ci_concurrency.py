from __future__ import annotations

import re
import unittest
from pathlib import Path

try:
    import yaml

    HAVE_YAML = True
except ImportError:
    HAVE_YAML = False

CI = Path(__file__).resolve().parents[2] / ".github" / "workflows" / "ci.yml"

TOKEN = re.compile(
    r"\s*(?:(?P<str>'(?:[^']|'')*')|(?P<num>\d+(?:\.\d+)?)|(?P<op>==|!=|&&|\|\||[!().,\[\]])"
    r"|(?P<name>[A-Za-z_][A-Za-z0-9_-]*))"
)


def tokens(text: str) -> list[tuple[str, str]]:
    out, pos = [], 0
    while pos < len(text.rstrip()):
        match = TOKEN.match(text, pos)
        if not match:
            raise ValueError(f"cannot read the expression at {text[pos:]!r}")
        kind = match.lastgroup
        out.append((kind, match.group(kind)))
        pos = match.end()
    return out


def truthy(value) -> bool:
    return value not in (None, False, 0, "")


def text_of(value) -> str:
    if value is None:
        return ""
    if value is True or value is False:
        return "true" if value else "false"
    return str(value)


def equal(left, right) -> bool:
    if isinstance(left, str) and isinstance(right, str):
        return left.lower() == right.lower()
    return left == right


class Expression:
    def __init__(self, text: str, context: dict) -> None:
        self.items = tokens(text)
        self.at = 0
        self.context = context

    def peek(self) -> str | None:
        return self.items[self.at][1] if self.at < len(self.items) else None

    def take(self) -> tuple[str, str]:
        item = self.items[self.at]
        self.at += 1
        return item

    def value(self):
        result = self.or_()
        if self.at != len(self.items):
            raise ValueError(f"unread tokens {self.items[self.at:]}")
        return result

    def or_(self):
        left = self.and_()
        while self.peek() == "||":
            self.take()
            right = self.and_()
            left = left if truthy(left) else right
        return left

    def and_(self):
        left = self.compare()
        while self.peek() == "&&":
            self.take()
            right = self.compare()
            left = right if truthy(left) else left
        return left

    def compare(self):
        left = self.unary()
        while self.peek() in ("==", "!="):
            op = self.take()[1]
            right = self.unary()
            left = equal(left, right) if op == "==" else not equal(left, right)
        return left

    def unary(self):
        if self.peek() == "!":
            self.take()
            return not truthy(self.unary())
        return self.primary()

    def primary(self):
        kind, text = self.take()
        if text == "(":
            result = self.or_()
            self.expect(")")
            return result
        if kind == "str":
            return text[1:-1].replace("''", "'")
        if kind == "num":
            return float(text) if "." in text else int(text)
        if kind != "name":
            raise ValueError(f"unexpected {text!r}")
        if text in ("true", "false", "null"):
            return {"true": True, "false": False, "null": None}[text]
        if self.peek() == "(":
            return self.call(text)
        current = self.context.get(text)
        while self.peek() == ".":
            self.take()
            key = self.take()[1]
            current = current.get(key) if isinstance(current, dict) else None
        return current

    def call(self, name: str):
        self.expect("(")
        args = []
        while self.peek() != ")":
            args.append(self.or_())
            if self.peek() == ",":
                self.take()
        self.expect(")")
        if name.lower() == "format":
            return re.sub(r"\{(\d+)\}", lambda m: text_of(args[int(m.group(1)) + 1]), args[0])
        if name.lower() == "startswith":
            return text_of(args[0]).lower().startswith(text_of(args[1]).lower())
        if name.lower() in self.context.get("functions", {}):
            return self.context["functions"][name.lower()]
        raise ValueError(f"function {name} is not supported by this test")

    def expect(self, text: str) -> None:
        if self.take()[1] != text:
            raise ValueError(f"expected {text!r}")


def render(template: str, context: dict) -> str:
    return re.sub(
        r"\$\{\{(.*?)\}\}", lambda m: text_of(Expression(m.group(1), context).value()), template
    )


def push_to_main(run_id: str) -> dict:
    return {
        "github": {
            "event_name": "push",
            "ref": "refs/heads/main",
            "ref_name": "main",
            "head_ref": "",
            "run_id": run_id,
            "sha": f"sha{run_id}",
            "event": {"before": "aaa", "pull_request": None},
        }
    }


def push_to_train(run_id: str) -> dict:
    context = push_to_main(run_id)
    context["github"].update(ref="refs/heads/integration/views", ref_name="integration/views")
    return context


def pull_request(number: int, run_id: str, branch: str = "feature/x") -> dict:
    return {
        "github": {
            "event_name": "pull_request",
            "ref": f"refs/pull/{number}/merge",
            "ref_name": f"{number}/merge",
            "head_ref": branch,
            "run_id": run_id,
            "sha": f"sha{run_id}",
            "event": {"pull_request": {"number": number, "base": {"sha": "b"}}},
        }
    }


@unittest.skipUnless(HAVE_YAML, "PyYAML is missing")
class CiConcurrencyTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.workflow = yaml.safe_load(CI.read_text(encoding="utf-8"))
        cls.concurrency = cls.workflow["concurrency"]

    def group(self, context: dict) -> str:
        return render(self.concurrency["group"], context)

    def test_two_runs_on_main_do_not_share_a_group(self) -> None:
        first = self.group(push_to_main("1001"))
        second = self.group(push_to_main("1002"))
        self.assertNotEqual(
            first, second, "a merge to main would cancel the run of the merge before it"
        )

    def test_a_merged_train_step_does_not_cancel_the_run_of_the_step_before_it(self) -> None:
        self.assertNotEqual(self.group(push_to_train("1003")), self.group(push_to_train("1004")))

    def test_runs_of_one_pull_request_share_a_group_and_cancel(self) -> None:
        first = self.group(pull_request(7, "2001"))
        second = self.group(pull_request(7, "2002"))
        self.assertEqual(
            first, second, "a newer push to a pull request must cancel the run before it"
        )
        self.assertIs(self.concurrency.get("cancel-in-progress"), True)

    def test_two_pull_requests_do_not_cancel_each_other(self) -> None:
        first = self.group(pull_request(7, "3001"))
        self.assertNotEqual(first, self.group(pull_request(8, "3002")))

    def test_a_pull_request_never_cancels_a_run_on_main(self) -> None:
        main = self.group(push_to_main("4001"))
        for run_id in ("4001", "4002"):
            for branch in ("feature/x", "main"):
                with self.subTest(run_id=run_id, branch=branch):
                    self.assertNotEqual(self.group(pull_request(9, run_id, branch)), main)

    def test_the_group_names_the_workflow(self) -> None:
        for context in (push_to_main("5001"), pull_request(7, "5002")):
            with self.subTest(event=context["github"]["event_name"]):
                group = self.group(context)
                self.assertTrue(group.startswith("ci-"), group)
                self.assertNotIn("${{", group)

    def test_the_triggers_are_those_the_group_was_designed_for(self) -> None:
        triggers = self.workflow.get("on", self.workflow.get(True))
        self.assertEqual(set(triggers), {"pull_request", "push"})
        self.assertEqual(triggers["push"]["branches"], ["main", "integration/**"])


if __name__ == "__main__":
    unittest.main()
