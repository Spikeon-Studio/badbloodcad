"""Prepare the review of a diff against the rules of the project, before the push and in the GitHub check.

python3 tools/rule_review.py --prompt HEAD        Write the rules, the request, and the list of deleted items to
                                                  .rule-review/, and print the prompt of the review.
python3 tools/rule_review.py --record-pass HEAD   Record that the diff of HEAD passed the review.
python3 tools/rule_review.py --check HEAD         The exit code is 0 only if the diff of HEAD has a recorded pass.

The GitHub check `.github/workflows/rule-review.yml` uses --ci. The skill `.claude/skills/rule-review` uses the others.
"""
import argparse
import hashlib
import json
import os
import re
import shlex
import subprocess
import sys

import pr_body
import removals

MODEL = 'claude-opus-5-5'
MAX_TURNS = '80'
WORK = '.rule-review'
RULE_FILES = {
    'rules.md': '.github/review/rules.md',
    'README.md': 'README.md',
    'prompt.txt': '.github/review/prompt.txt',
    'findings.schema.json': '.github/review/findings.schema.json',
}
READ_TOOLS = 'Read,Grep,Glob,Bash(git diff:*),Bash(git show:*),Bash(git log:*),Bash(git grep:*)'
INLINE_TOOL = 'mcp__github_inline_comment__create_inline_comment'
LINKED_ISSUE = re.compile(r'\b(?:fix(?:es|ed)?|close[sd]?|resolve[sd]?|issue):?\s+#(\d+)', re.I)
ANY_ISSUE = re.compile(r'#(\d+)\b')
MOST_ISSUES = 5
MOST_GAPS_IN_A_COMMENT = 50
PLACE_OF_THE_REQUEST = 'the text of the pull request'
HOW_TO_CLOSE_A_GAP = ('Change the code or the text of the pull request. A change of only the text starts no review: '
                      'then run this job again, and it reads the new text.')
NO_REQUEST = ('the text of the pull request has no section `## Request`. Write the words of the person who asked for '
              'the change there, with no change, and the number of the issue.')
LOSS_TEXT = {
    'function': 'the function `{name}` ({path}) is gone',
    'test': 'the test `{name}` ({path}) is gone',
    'assertion': 'the file `{path}` has {name} assertions',
    'skip': 'the file `{path}` has a new skip (`{name}`)',
}
LOCAL_REPOSITORY = '{owner}/{repo}'
LOCAL_STEP = """5. Do not post a comment. Give each finding in your answer: rule ID, path:line, what
   breaks the rule, and the fix."""
PR_STEP = """5. For each finding on a line of the new code, post one inline comment with
   mcp__github_inline_comment__create_inline_comment. Use `confirmed: true`,
   `side: "RIGHT"`, the path from the repository root, and the line number in the
   head commit. Write the body in ASD-STE100 Simplified Technical English:
   "**Rule `<rule ID>`**: <what breaks the rule>. <what to do in its place>.\""""


def git(*args, check=True):
    r = subprocess.run(['git', *args], capture_output=True, text=True)
    if check and r.returncode:
        sys.exit(f'rule review: git {" ".join(args)} failed: {r.stderr.strip()}')
    return r.stdout


def root():
    return git('rev-parse', '--show-toplevel').strip()


def base_file(base, rel):
    r = subprocess.run(['git', 'show', f'{base}:{rel}'], capture_output=True, text=True)
    if r.returncode == 0:
        return r.stdout, True
    with open(os.path.join(root(), rel)) as f:
        return f.read(), False


def folder_is_gone(head):
    def is_gone(folder):
        r = subprocess.run(['git', 'cat-file', '-e', f'{head}:{folder}'], capture_output=True)
        return r.returncode != 0
    return is_gone


def body_path():
    branch = git('rev-parse', '--abbrev-ref', 'HEAD').strip()
    return os.path.join(WORK, f"body-{re.sub(r'[^A-Za-z0-9]+', '-', branch)}.md")


def local_body():
    rel = body_path()
    try:
        with open(os.path.join(root(), rel)) as f:
            return f.read()
    except FileNotFoundError:
        print(f'rule review: write the text of the pull request to {rel} first, with the sections `## Request` and')
        print('  `## Changelog`. If the pull request is open, get its text with:')
        print(f'  gh pr view --json body --jq .body > {rel}')
        return None


def losses(base, head, body):
    r = subprocess.run(['git', '-c', 'core.quotePath=false', 'diff', '-M', '-U0', '--no-color', '--no-ext-diff',
                        f'{base}...{head}'], capture_output=True)
    if r.returncode:
        sys.exit(f"rule review: git diff failed: {r.stderr.decode(errors='replace').strip()}")
    reasons = pr_body.bullets(pr_body.section_lines(body, 'Removed'))
    return [(loss, removals.reason_for(loss, reasons, folder_is_gone(head)))
            for loss in removals.losses(r.stdout.decode(errors='replace'))]


def gaps(body, found):
    out = [] if any(pr_body.section_lines(body, 'Request')) else [(PLACE_OF_THE_REQUEST, NO_REQUEST)]
    return out + [(loss.path, f'{LOSS_TEXT[loss.kind].format(**loss._asdict())}, and the section `## Removed` of the '
                              f'pull request gives no reason. Put it back, or add a line that names it and tells why.')
                  for loss, reason in found if not reason]


def findings_of(missing):
    shown = missing[:MOST_GAPS_IN_A_COMMENT]
    if len(missing) > len(shown):
        shown = shown + [('the log of the job', f'{len(missing) - len(shown)} more items have no reason. The log names '
                                                f'each one. One line that names the file covers all its items.')]
    return {'findings': [{'rule': 'fix-the-real-problem', 'path': place, 'summary': text, 'fix': HOW_TO_CLOSE_A_GAP}
                         for place, text in shown]}


def removed_text(found):
    if not found:
        return 'The diff deletes no function and no test, takes away no assertion, and adds no skip.\n'
    return ''.join(f'- {LOSS_TEXT[loss.kind].format(**loss._asdict())}. Reason: {reason or "NONE"}\n'
                   for loss, reason in found)


def gh_api(path, jq):
    try:
        r = subprocess.run(['gh', 'api', path, '--jq', jq], capture_output=True, text=True)
    except OSError as e:
        return None, str(e)
    return (r.stdout, '') if r.returncode == 0 else (None, r.stderr.strip())


def request_text(repository, body):
    request = '\n'.join(pr_body.section_lines(body, 'Request')).strip()
    numbers = list(dict.fromkeys(ANY_ISSUE.findall(request) + LINKED_ISSUE.findall(body)))
    out = [f'# The text of the pull request\n\n{body.strip()}\n']
    for number in numbers[:MOST_ISSUES]:
        text, error = gh_api(f'repos/{repository}/issues/{number}', '.title + "\\n\\n" + (.body // "")')
        out.append(f'# Issue {number}\n\n{text.strip() if text else f"GitHub did not give this issue: {error}"}\n')
    if len(numbers) > MOST_ISSUES:
        out.append(f'The pull request names more issues: {", ".join(numbers[MOST_ISSUES:])}.\n')
    return '\n'.join(out)


def prepare(base, head, guards_text, request, removed):
    work = os.path.join(root(), WORK)
    os.makedirs(work, exist_ok=True)
    for name, rel in RULE_FILES.items():
        text, from_base = base_file(base, rel)
        if not from_base:
            print(f'rule review: the base has no {rel}: the review uses the copy of the head.')
        with open(os.path.join(work, name), 'w') as f:
            f.write(text)
    with open(os.path.join(work, 'diffstat.txt'), 'w') as f:
        f.write(git('diff', '--stat', f'{base}...{head}'))
    for name, text in (('guards.txt', guards_text), ('request.md', request), ('removed.md', removed)):
        with open(os.path.join(work, name), 'w') as f:
            f.write(text)
    return work


def prompt(work, base, head, repository, pr):
    with open(os.path.join(work, 'prompt.txt')) as f:
        template = f.read()
    return template.format(
        repository=repository,
        change=f'pull request #{pr}' if pr else 'a branch before its push',
        base=base,
        head=head,
        comment_step=PR_STEP if pr else LOCAL_STEP,
    )


def schema(work):
    with open(os.path.join(work, 'findings.schema.json')) as f:
        return json.dumps(json.load(f), separators=(',', ':'))


def review_key(base, head):
    h = hashlib.sha256()
    for rel in RULE_FILES.values():
        h.update(base_file(base, rel)[0].encode())
    h.update(git('diff', '--binary', f'{base}...{head}').encode())
    return h.hexdigest()


def cache_path(key):
    common = git('rev-parse', '--path-format=absolute', '--git-common-dir').strip()
    return os.path.join(common, 'rule-review', f'{key}.json')


def cached_pass(key):
    try:
        with open(cache_path(key)) as f:
            return json.load(f).get('findings') == []
    except (OSError, ValueError):
        return False


def save(key, result):
    path = cache_path(key)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w') as f:
        json.dump(result, f)


def run_guards():
    cmd = shlex.split(os.environ.get('RULE_REVIEW_GUARDS_CMD', 'python3 tools/docs.py'))
    try:
        r = subprocess.run(cmd, capture_output=True, text=True, cwd=root())
    except OSError as e:
        return False, f'the check of the documentation did not start: {e}\n'
    return r.returncode == 0, r.stdout + r.stderr


def recorded(head):
    base = git('merge-base', head, 'origin/main', check=False).strip()
    return not base or cached_pass(review_key(base, head))


def print_local_prompt(head):
    base = git('merge-base', head, 'origin/main').strip()
    body = local_body()
    if body is None:
        return 1
    found = losses(base, head, body)
    work = prepare(base, head, run_guards()[1], request_text(LOCAL_REPOSITORY, body), removed_text(found))
    print(prompt(work, base, head, 'badbloodcad', None))
    for _, gap in gaps(body, found):
        print(f'rule review: {gap}')
    return 0


def record_pass(head):
    base = git('merge-base', head, 'origin/main').strip()
    body = local_body()
    if body is None:
        return 1
    missing = gaps(body, losses(base, head, body))
    if missing:
        for _, gap in missing:
            print(f'rule review: {gap}')
        return 1
    guards_ok, guards_text = run_guards()
    if not guards_ok:
        print(guards_text, end='')
        print('rule review: the check of the documentation failed (python3 tools/docs.py). Fix the pages first.')
        return 1
    save(review_key(base, head), {'base': base, 'head': head, 'findings': []})
    print('rule review: the pass is recorded for this diff.')
    return 0


def ci(args):
    guards_text = ''
    if args.guards:
        with open(args.guards) as f:
            guards_text = f.read()
    body, error = gh_api(f'repos/{args.repository}/pulls/{args.pr}', '.body // ""')
    if body is None:
        print(f'::error::The rule review did not get the text of the pull request: {error}')
        return 1
    found = losses(args.base, args.head, body)
    missing = gaps(body, found)
    if missing:
        for _, gap in missing:
            print(f'::error::Rule fix-the-real-problem: {gap}')
        print(HOW_TO_CLOSE_A_GAP)
        with open(os.environ['GITHUB_OUTPUT'], 'a') as f:
            f.write(f'gaps={json.dumps(findings_of(missing))}\n')
        return 1
    work = prepare(args.base, args.head, guards_text, request_text(args.repository, body), removed_text(found))
    out = os.environ['GITHUB_OUTPUT']
    text = prompt(work, args.base, args.head, args.repository, args.pr)
    with open(out, 'a') as f:
        f.write(f'prompt<<RULE_REVIEW_EOF\n{text}\nRULE_REVIEW_EOF\n')
        f.write(f'schema={schema(work)}\n')
        f.write(f'tools={READ_TOOLS},{INLINE_TOOL}\n')
        f.write(f'model={MODEL}\nmax_turns={MAX_TURNS}\n')
    return 0


def main():
    p = argparse.ArgumentParser(description='The rule review of a diff, before the push and in CI.')
    p.add_argument('--prompt', metavar='HEAD', help='prepare .rule-review/ and print the local prompt')
    p.add_argument('--record-pass', metavar='HEAD', help='record that the diff of HEAD passed a review')
    p.add_argument('--check', metavar='HEAD', help='exit 0 only if the diff of HEAD has a recorded pass')
    p.add_argument('--ci', action='store_true', help='write the prompt, schema and tools to $GITHUB_OUTPUT')
    p.add_argument('--base')
    p.add_argument('--head')
    p.add_argument('--pr')
    p.add_argument('--repository')
    p.add_argument('--guards')
    args = p.parse_args()
    if args.ci:
        return ci(args)
    if args.check:
        return 0 if recorded(git('rev-parse', args.check).strip()) else 1
    if args.record_pass:
        return record_pass(git('rev-parse', args.record_pass).strip())
    if args.prompt:
        return print_local_prompt(git('rev-parse', args.prompt).strip())
    p.print_usage()
    return 2


if __name__ == '__main__':
    sys.exit(main())
