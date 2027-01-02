---
name: rule-review
description: Use before each git push of a badbloodcad branch, and when the push hook says that the diff has no rule review. You review the diff of the branch against the rules yourself, with the same prompt and rules as the GitHub check, fix each finding, and record the pass so that the push can go.
---

# Local rule review

The GitHub check `Rule review` stays. This skill does the same review in your session before the push, so the check finds less. It does not start a second `claude` process: you are the reviewer.

The hook `.claude/hooks/rule-review-push.py` stops a `git push` of a diff with no recorded pass. A pass is for one diff (base, head, and rule files), so a second push of the same diff goes.

## Steps

1. Commit all the work. The review is of `origin/main...HEAD`.
2. Write the text of the pull request to `.rule-review/body-<branch>.md` (the script prints the path). It has these sections:
   - `## Request`: the words of the person who asked, as a quote, and the number of the issue (`#123`). Do not make the request smaller or softer, because the reviewer compares it with the diff. This repository is public: leave out a secret or a private fact, and say that you left it out.
   - `## Removed`, only if the diff deletes a function or a test, takes away an assertion, or adds a skip. Write one line for each item: the name, the file, or the deleted folder in backticks, and why.
3. Run `python3 tools/rule_review.py --prompt HEAD`. It checks the documentation, writes `.rule-review/`, prints the prompt of the review, and lists each deleted item that has no reason.
4. Do the steps of the prompt. Read `.rule-review/request.md` first and ask: does this diff fix the real problem, or does it take an easy way out? Report a finding only if you are sure, and only one that cites a rule.
5. Fix each finding and commit. A fix changes the diff, so go back to step 3 until you find no break of a rule.
6. Run `python3 tools/rule_review.py --record-pass HEAD`. It stops if the request or a reason is missing, or if the documentation does not agree with the source.
7. Push. Give the same file to `gh pr create --body-file`. If you change only the text on GitHub, no review starts: run the job again with `gh run rerun <id> --failed`.

Do not record a pass for a diff that you did not review. If a rule looks wrong, ask the owner of the repository. Do not skip it.
