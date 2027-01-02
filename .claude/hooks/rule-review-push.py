#!/usr/bin/env python3
"""Claude Code runs this before each command. It stops a `git push` of a diff that has no recorded rule review."""
import json
import re
import subprocess
import sys
from pathlib import Path

SCRIPT = Path(__file__).resolve().parents[2] / "tools" / "rule_review.py"
PUSH = re.compile(r"(^|[;&|(\s])git(\s+-\S+(\s+\S+)?)*\s+push\b")
REASON = (
    "No local rule review of this diff. Run the skill rule-review "
    "(.claude/skills/rule-review/SKILL.md) first: review the diff against the rules, "
    "fix each finding, record the pass, then push again."
)


def main():
    data = json.load(sys.stdin)
    command = (data.get("tool_input") or {}).get("command", "")
    if not PUSH.search(command) or re.search(r"\s(--delete|-d)\b", command):
        return 0
    cwd = data.get("cwd") or None
    r = subprocess.run(["python3", str(SCRIPT), "--check", "HEAD"], cwd=cwd, capture_output=True, text=True)
    if r.returncode == 0:
        return 0
    print(json.dumps({
        "hookSpecificOutput": {
            "hookEventName": "PreToolUse",
            "permissionDecision": "deny",
            "permissionDecisionReason": REASON,
        }
    }))
    return 0


if __name__ == "__main__":
    sys.exit(main())
