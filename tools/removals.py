"""Find what a diff deletes: functions, tests, and assertions. Also find each new skip of a test."""
import collections
import os
import re

# a definition in C++ is at the start of a line, and a line that ends in `;` is only a declaration
CPP_FUNCTIONS = (re.compile(r'^(?!(?:struct|class|enum|namespace|using|typedef|return|#)\b)[A-Za-z_][\w:<>,*& ]*?[ *&]'
                            r'(?P<name>~?\w[\w:]*)\((?!.*;\s*$)'),)
FUNCTIONS = {
    '.blood': (re.compile(r'^(?: {4})?(?:(?:pub|priv|shareable|extern) )*fn (?P<name>[\w.]+)'),),
    '.cpp': CPP_FUNCTIONS,
    '.hpp': CPP_FUNCTIONS,
    '.py': (re.compile(r'^(?: {4})?(?:async )?def (?P<name>\w+)'), re.compile(r'^class (?P<name>\w+)')),
    '.sh': (re.compile(r'^(?:function )?(?P<name>[\w-]+) ?\(\) ?\{'),),
}
TITLED_TEST = re.compile(r'^\s*test "(?P<name>(?:[^"\\]|\\.)+)"')
TEST_FILE = re.compile(r'\.blood$|(^|/)test_[^/]*\.py$')
TEST_NAME = re.compile(r'^(Test|test)')
ASSERTION = re.compile(r'\bself\.(?:assert\w+|fail)\(|\bassert\b')
SKIP = re.compile(r'@skip\(|\bskip(If|Unless|Test)\(|@unittest\.skip')
STRING = re.compile(r'(["\'`])(?:\\.|(?!\1).)*\1')
COMMENT = {'.blood': re.compile(r'//.*'), '.py': re.compile(r'#.*')}
QUOTED = re.compile(r'`([^`]+)`')
WORD = re.compile(r'[A-Za-z]{2,}')
WORDS_OF_A_REASON = 3

Loss = collections.namedtuple('Loss', 'kind name path')


def changed_lines(diff):
    old = new = None
    in_hunk = False
    for line in diff.split('\n'):
        if line.startswith('diff --git '):
            old, new, in_hunk = None, None, False
        elif line.startswith('@@'):
            in_hunk = True
        elif not in_hunk:
            if line.startswith('--- a/'):
                old = line[6:].rstrip('\t')
            elif line.startswith('+++ b/'):
                new = line[6:].rstrip('\t')
        elif line[:1] in ('+', '-'):
            yield line[0], new or old, line[1:]


def function_of(path, text):
    titled = TITLED_TEST.match(text) if is_test_file(path) else None
    if titled:
        return 'test', titled.group('name')
    for pattern in FUNCTIONS.get(os.path.splitext(path)[1], ()):
        m = pattern.match(text)
        if m:
            name = m.group('name')
            if not path.endswith('.py') or not is_test_file(path):
                return 'function', name
            return ('test', name) if TEST_NAME.match(name) else None
    return None


def only_code(path, text):
    comment = COMMENT.get(os.path.splitext(path)[1])
    code = STRING.sub(r'\1\1', text)
    return comment.sub('', code) if comment else code


def is_test_file(path):
    return TEST_FILE.search(path) is not None


def lost_functions(lines):
    net = collections.Counter()
    for sign, path, text in lines:
        found = function_of(path, text)
        if found:
            net[(*found, path)] += 1 if sign == '-' else -1
    left_the_file = collections.defaultdict(list)
    came_to_a_file = collections.Counter()
    for (kind, name, path), count in net.items():
        if count > 0:
            left_the_file[(kind, name)] += [path] * count
        came_to_a_file[(kind, name)] += max(-count, 0)
    lost = [Loss(kind, name, path)
            for (kind, name), paths in left_the_file.items()
            for path in paths[came_to_a_file[(kind, name)]:]]
    files_that_a_test_left = {path for (kind, _), paths in left_the_file.items() if kind == 'test' for path in paths}
    return lost, files_that_a_test_left


def lost_assertions(lines, files_that_a_test_left):
    net = collections.Counter()
    for sign, path, text in lines:
        if is_test_file(path):
            count = len(ASSERTION.findall(only_code(path, text)))
            net[path] += count if sign == '-' else -count
    return [Loss('assertion', f'{count} fewer', path)
            for path, count in net.items() if count > 0 and path not in files_that_a_test_left]


def new_skips(lines):
    net = collections.Counter()
    first_path = {}
    for sign, path, text in lines:
        if is_test_file(path) and SKIP.search(only_code(path, text)):
            net[text.strip()] += 1 if sign == '+' else -1
            if sign == '+':
                first_path.setdefault(text.strip(), path)
    return [Loss('skip', text, first_path[text]) for text, count in net.items() if count > 0]


def losses(diff):
    lines = list(changed_lines(diff))
    functions, files_that_a_test_left = lost_functions(lines)
    found = functions + lost_assertions(lines, files_that_a_test_left) + new_skips(lines)
    return sorted(found, key=lambda loss: (loss.path, loss.kind, loss.name))


def names_the_loss(quoted, loss, folder_is_gone):
    text = quoted.strip().removesuffix('()')
    if text == loss.path or (loss.kind in ('function', 'test') and text == loss.name):
        return True
    folder = text.rstrip('/')
    return loss.path.startswith(f'{folder}/') and folder_is_gone(folder)


def reason_for(loss, reasons, folder_is_gone):
    for reason in reasons:
        if len(WORD.findall(QUOTED.sub(' ', reason))) < WORDS_OF_A_REASON:
            continue
        if any(names_the_loss(quoted, loss, folder_is_gone) for quoted in QUOTED.findall(reason)):
            return reason
    return None
