import json
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCRIPT = ROOT / 'tools/rule_review.py'
PUSH_HOOK = ROOT / '.claude/hooks/rule-review-push.py'
REQUEST = '## Request\n\n> Make A larger.\n'
TWO_FUNCTIONS = 'fn a() -> u64 { 1 }\n\nfn b() -> u64 { 1 }\n'
PULL, ISSUE = 'repos/o/r/pulls/7', 'repos/o/r/issues/12'


class RuleReview(unittest.TestCase):
    """Each test has its own repository, with a `main` and with a branch `work` that changes one function."""

    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.dir = Path(folder.name)
        self.env = {k: v for k, v in os.environ.items() if not k.startswith('GIT_')}
        self.env['RULE_REVIEW_GUARDS_CMD'] = 'true'
        self.put('.gitignore', '.rule-review/\n')
        self.put('.github/review/rules.md', '# rules\n')
        self.put('.github/review/prompt.txt', 'Repo {repository}. Change {change}. {base}...{head}\n{comment_step}\n')
        self.put('.github/review/findings.schema.json', '{"type": "object"}')
        self.put('README.md', '# readme\n')
        self.put('lib/a.blood', TWO_FUNCTIONS)
        self.git('init', '-q', '-b', 'main')
        self.commit()
        self.git('update-ref', 'refs/remotes/origin/main', 'HEAD')
        self.git('switch', '-q', '-c', 'work')
        self.put('lib/a.blood', TWO_FUNCTIONS.replace('1', '2'))
        self.commit()
        self.put('.rule-review/body-work.md', REQUEST)

    def put(self, name, text):
        file = self.dir / name
        file.parent.mkdir(parents=True, exist_ok=True)
        file.write_text(text)

    def git(self, *args):
        return subprocess.run(['git', '-c', 'user.name=t', '-c', 'user.email=t@t', '-c', 'core.hooksPath=/dev/null', *args],
                              cwd=self.dir, env=self.env, check=True, capture_output=True, text=True).stdout.strip()

    def commit(self):
        self.git('add', '-A')
        self.git('commit', '-q', '-m', 'work')

    def delete_b(self):
        self.put('lib/a.blood', TWO_FUNCTIONS.split('\n')[0] + '\n')
        self.commit()

    def run_script(self, *args, **env):
        return subprocess.run([sys.executable, SCRIPT, *args], cwd=self.dir, env=self.env | env, capture_output=True,
                              text=True)

    def push(self, command):
        return subprocess.run([sys.executable, PUSH_HOOK], cwd=self.dir, env=self.env, capture_output=True, text=True,
                              input=json.dumps({'cwd': str(self.dir), 'tool_input': {'command': command}})).stdout

    def ci(self, answers):
        """Run the step of the GitHub check, with a `gh` that gives only `answers`."""
        gh = self.dir / '.git/bin/gh'
        gh.parent.mkdir()
        gh.write_text(f'#!{sys.executable}\nimport sys\nanswers = {answers!r}\n'
                      'sys.exit("no " + sys.argv[2]) if sys.argv[2] not in answers else print(answers[sys.argv[2]])\n')
        gh.chmod(0o755)
        out = self.dir / '.git/out.txt'
        r = self.run_script('--ci', '--base', self.git('rev-parse', 'origin/main'), '--head', self.git('rev-parse', 'HEAD'),
                            '--pr', '7', '--repository', 'o/r', GITHUB_OUTPUT=str(out),
                            PATH=f'{gh.parent}:{self.env["PATH"]}')
        return r, out.read_text() if out.exists() else ''

    def work_file(self, name):
        return (self.dir / '.rule-review' / name).read_text()

    def test_a_diff_has_no_pass_before_the_review(self):
        self.assertEqual(self.run_script('--check', 'HEAD').returncode, 1)

    def test_a_recorded_pass_is_for_the_diff(self):
        self.assertEqual(self.run_script('--record-pass', 'HEAD').returncode, 0)
        self.assertEqual(self.run_script('--check', 'HEAD').returncode, 0)

    def test_a_change_after_the_pass_needs_a_new_review(self):
        self.run_script('--record-pass', 'HEAD')
        self.put('lib/a.blood', TWO_FUNCTIONS.replace('1', '3'))
        self.commit()
        self.assertEqual(self.run_script('--check', 'HEAD').returncode, 1)

    def test_there_is_no_pass_if_the_documentation_check_fails(self):
        r = self.run_script('--record-pass', 'HEAD', RULE_REVIEW_GUARDS_CMD='false')
        self.assertEqual(r.returncode, 1)
        self.assertIn('the check of the documentation failed', r.stdout)
        self.assertEqual(self.run_script('--check', 'HEAD').returncode, 1)

    def test_there_is_no_pass_without_a_request(self):
        for body in ['## Changelog\n\n- A\n', '## Request\n\n## Removed\n']:
            self.put('.rule-review/body-work.md', body)
            r = self.run_script('--record-pass', 'HEAD')
            self.assertEqual(r.returncode, 1)
            self.assertIn('no section `## Request`', r.stdout)

    def test_the_script_names_the_missing_file_of_the_request(self):
        self.git('switch', '-q', '-c', 'claude/other')
        r = self.run_script('--prompt', 'HEAD')
        self.assertEqual(r.returncode, 1)
        self.assertIn('.rule-review/body-claude-other.md', r.stdout)

    def test_a_deleted_function_needs_a_reason(self):
        self.delete_b()
        r = self.run_script('--record-pass', 'HEAD')
        self.assertEqual(r.returncode, 1)
        self.assertIn('the function `b` (lib/a.blood) is gone', r.stdout)
        self.put('.rule-review/body-work.md', f'{REQUEST}\n## Removed\n\n- `b`: no caller is left\n')
        self.assertEqual(self.run_script('--record-pass', 'HEAD').returncode, 0)

    def test_the_local_prompt_asks_for_no_comment_on_github(self):
        r = self.run_script('--prompt', 'HEAD')
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)
        self.assertIn('Do not post a comment', r.stdout)
        self.assertNotIn('inline_comment', r.stdout)

    def test_the_hook_stops_a_push_without_a_pass(self):
        out = json.loads(self.push('cd x && git push -u origin HEAD'))['hookSpecificOutput']
        self.assertEqual(out['permissionDecision'], 'deny')
        self.assertIn('rule-review', out['permissionDecisionReason'])

    def test_the_hook_lets_a_reviewed_push_go(self):
        self.run_script('--record-pass', 'HEAD')
        self.assertEqual(self.push('git push'), '')

    def test_the_hook_lets_all_other_commands_go(self):
        for command in ['git status', 'git push origin --delete old', 'ls']:
            self.assertEqual(self.push(command), '', command)

    def test_the_check_uses_the_rules_of_the_base_branch(self):
        self.put('.github/review/rules.md', '# softer rules\n')
        self.commit()
        r, out = self.ci({PULL: REQUEST})
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)
        self.assertEqual(self.work_file('rules.md'), '# rules\n')
        self.assertIn('Repo o/r. Change pull request #7.', out)
        self.assertRegex(out, r'(?m)^tools=.*mcp__github_inline_comment__')

    def test_the_reviewer_gets_the_request_and_its_issues(self):
        r, out = self.ci({PULL: '## Request\n\n> Fix #12.\n\nFixes #34\n', ISSUE: 'The cube is small'})
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)
        self.assertIn('# Issue 12\n\nThe cube is small', self.work_file('request.md'))
        self.assertIn('GitHub did not give this issue: no repos/o/r/issues/34', self.work_file('request.md'))
        self.assertNotIn('The cube is small', out)

    def test_the_check_gives_a_finding_for_a_deleted_function_with_no_reason(self):
        self.delete_b()
        r, out = self.ci({PULL: REQUEST})
        self.assertEqual(r.returncode, 1)
        self.assertNotIn('prompt', out)
        finding, = json.loads(out.removeprefix('gaps='))['findings']
        self.assertEqual((finding['rule'], finding['path']), ('fix-the-real-problem', 'lib/a.blood'))

    def test_the_check_stops_if_github_gives_no_text(self):
        r, out = self.ci({})
        self.assertEqual((r.returncode, out), (1, ''))
        self.assertIn('did not get the text of the pull request', r.stdout)


if __name__ == '__main__':
    unittest.main()
