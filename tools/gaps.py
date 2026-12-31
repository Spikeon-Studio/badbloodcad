"""Find code that the Blood tests do not examine.

python3 tools/gaps.py reach           List the functions that no test in the same file reaches. The search uses only names.
python3 tools/gaps.py errors [N] [FILE...]
                                      Put N small errors (default: all, about 7 minutes) in copies of lib, one in each
                                      copy, and list the errors that the tests do not find. Examine each line of the
                                      list: some errors can not change a result. FILE selects the files by the end of
                                      their path, for example `errors 99 solid/cube.blood`.

The tool examines the package `lib` of this repository. For a different workspace that uses badbloodcad, set ROOT to its
folder and PACKAGES to its packages, for example PACKAGES=grimoire,cli. The folder of a package must be in the workspace.
WORKERS is the number of copies at the same time. Tests that start the compiler need a small number, for example 4.
TEST_SECONDS is the time limit of one test (default 30). The limit for all the tests of a copy is four times this value.
NEAR=1 runs only the tests of the changed file and of its direct callers. This is faster, but the list can be longer.
"""
import os
import random
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent.parent
ROOT = Path(os.environ.get('ROOT', HERE)).resolve()
PACKAGES = os.environ.get('PACKAGES', 'lib').split(',')
COPIES = ROOT / 'out/gaps'
WORKERS = int(os.environ.get('WORKERS', 12))
TEST_SECONDS = int(os.environ.get('TEST_SECONDS', 30))
NEAR = os.environ.get('NEAR') == '1'

ITEM = re.compile(r'(?m)^(?=(?:priv |pub )?(?:shareable |extern )*(?:fn|test|layer|service|struct|bundle|enum|const|@derive)\b)')
CALL = re.compile(r'(\w+\.)?(\w+)\s*(?:<\w+>)?\(')

# an error is a pattern and the text that replaces it
ERRORS = [
    (r' < ', ' <= '), (r' > ', ' >= '), (r' <= ', ' < '), (r' >= ', ' > '), (r' == ', ' != '), (r' != ', ' == '),
    (r' \+ ', ' - '), (r' - ', ' + '), (r' \* ', ' / '), (r' && ', ' || '), (r' \|\| ', ' && '), (r'\+= ', '-= '),
    (r'\btrue\b', 'false'), (r'\bfalse\b', 'true'), (r'(?<![\w.])-(?=[a-z])', ''), (r'\bcontinue\b', '{}'),
    (r'\b2\.0\b', '3.0'), (r'\b1\.0\b', '1.5'), (r'\b0\b(?!\.)', '1'), (r'\b1\b(?!\.)', '2'),
    (r'\.is_empty\(\)', '.is_empty() == false'), (r'\.x0', '.y0'), (r'\.y1', '.x1'), (r'\.Add\b', '.Cut'),
]
# comments, texts, and tests
SKIP = re.compile(r'(?ms)^test .*?^\}|^test [^\n]*\}$|//[^\n]*|r#".*?"#|"(?:[^"\\]|\\.)*"')
# the first value of an output of C, a size for the memory, and the key of a hash can not change a result
NO_EFFECT = re.compile(r'^let \w+(: ?[^=]+)? = (0|0\.0|\[0\.0.*)$|with_capacity|Vec\.filled|0x9E37')


def sources(folder):
    return sorted((ROOT / folder).glob('**/*.blood'))


class Calls:
    """The functions of all the files, and the functions that each one calls."""

    def __init__(self):
        self.file, self.body, self.tests = {}, {}, {}
        for path in [f for folder in (*PACKAGES, 'parity') for f in sources(folder)]:
            for item in ITEM.split(path.read_text()):
                if m := re.match(r'(?:priv |pub )?fn ([\w.]+)', item):
                    self.file[m[1]], self.body[m[1]] = path, item[m.end():]
                elif item.startswith('test '):
                    self.tests.setdefault(path, []).append(item)
                elif 'layer Live' in item[:40]:
                    for m in re.finditer(r'(?ms)^    fn (\w+)\(.*?(?=^    fn |\Z)', item):
                        self.body[f'Kernel.{m[1]}'] = m[0]
        self.names = {}
        for name in self.body:
            self.names.setdefault(name.split('.')[-1], []).append(name)

    def of(self, text):
        out = set()
        for m in CALL.finditer(text):
            if m[1] not in ('Occt.', 'Manifold.'):
                out |= {n for n in self.names.get(m[2], []) if n.startswith('Kernel.') == (m[1] == 'Kernel.')}
        return out

    def reached(self, texts):
        seen, todo = set(), set().union(*map(self.of, texts))
        while todo:
            name = todo.pop()
            seen.add(name)
            todo |= self.of(self.body[name]) - seen
        return seen


def reach():
    calls = Calls()
    all_reached = calls.reached([t for texts in calls.tests.values() for t in texts])
    for path in sorted(set(calls.file.values())):
        here = calls.reached(calls.tests.get(path, []))
        for name in (n for n, p in calls.file.items() if p == path and n not in here):
            print(f'{path.relative_to(ROOT)}: {name}: {"only tests of other files" if name in all_reached else "NO TEST"}')
    print(f'{len(calls.file)} functions, {sum(map(len, calls.tests.values()))} tests')


def places():
    """(file, start, end, new text, line number, line) for each possible error."""
    calls = Calls()
    in_tests = calls.reached([t for texts in calls.tests.values() for t in texts])
    product = calls.reached([b for n, b in calls.body.items() if re.search(rf'(?m)^pub fn {re.escape(n)}\b', calls.file.get(n, Path(__file__)).read_text())]
                            + [b for n, b in calls.body.items() if n.startswith('Kernel.')])
    for path in (f for folder in PACKAGES for f in sources(folder)):
        if path.name in ('ffi.blood', 'testing.blood', 'package.blood', 'kernels.blood'):
            continue
        text = path.read_text()
        skip = [m.span() for m in SKIP.finditer(text)]
        at = 0
        for item in ITEM.split(text):  # a private function that only tests call is a part of the tests
            m = re.match(r'priv fn ([\w.]+)', item)
            if m and m[1] in in_tests and m[1] not in product:
                skip.append((at, at + len(item)))
            at += len(item)
        for pattern, new in ERRORS:
            for m in re.finditer(pattern, text):
                start = text.rfind('\n', 0, m.start()) + 1
                line = text[start:text.find('\n', m.start())].strip()
                if not any(a <= m.start() < b for a, b in skip) and not NO_EFFECT.search(line):
                    yield path, m.start(), m.end(), new, text.count('\n', 0, start) + 1, line


def make_copy(number, place):
    path, start, end, new, _, _ = place
    folder = COPIES / f'{number:04}'
    badbloodcad = 'lib' if ROOT == HERE else 'badbloodcad'
    shutil.copytree(HERE / 'lib', folder / badbloodcad, ignore=shutil.ignore_patterns('vendor'))
    (folder / badbloodcad / 'vendor/lib').mkdir(parents=True)
    for library in (HERE / 'lib/vendor/lib').glob('*.a'):
        os.link(library, folder / badbloodcad / 'vendor/lib' / library.name)
    for package in PACKAGES:
        if package != badbloodcad:
            shutil.copytree(ROOT / package, folder / package)
    shutil.copy(ROOT / 'package.lock', folder)
    members = ', '.join(f'"{m}"' for m in dict.fromkeys([badbloodcad, *PACKAGES]))
    (folder / 'workspace.blood').write_text(re.sub(r'members: .*', f'members: [{members}]', (ROOT / 'workspace.blood').read_text()))
    text = path.read_text()
    (folder / path.relative_to(ROOT)).write_text(text[:start] + new + text[end:])


def errors(count, files):
    found = [p for p in places() if not files or str(p[0]).endswith(files)]
    random.Random(1).shuffle(found)
    found = found[:count]
    first = found[0]
    found = [(first[0], 0, 0, '', 0, 'no error'), *found]  # the copy 0 has no error, and its tests must pass
    shutil.rmtree(COPIES, ignore_errors=True)
    for number, place in enumerate(found):
        make_copy(number, place)
    names = ' '.join(re.search(r'name: "(.+?)"', (ROOT / p / 'package.blood').read_text())[1] for p in PACKAGES)

    def test(number):
        """Run the tests of the changed file and of its direct callers. Only if they do not find the error, run all the
        tests. Each copy has its own container, because the tests of two copies can use the same files."""
        start = f'GRIMOIRE_HOME=$PWD timeout {4 * TEST_SECONDS} blood test'
        end = f'-x --json --timeout={TEST_SECONDS} > result.txt 2>&1'
        near = f'{start} {found[number][0].relative_to(ROOT)} {end}; code=$?; ' if number else 'code=0; '
        # exit 2: the file and its callers have no test
        every = f'if [ $code = 0 ] || [ $code = 2 ]; then {start} {names} {end}; code=$?; fi; '
        if NEAR and number:
            every = 'if grep -q "unknown test target" result.txt; then code=0; fi; '
        command = f'cd out/gaps/{number:04} && {{ {near} {every} echo "exit $code" >> result.txt; }}'
        subprocess.run([ROOT / 'container/run.sh', command], check=True)

    def end(number):
        return (COPIES / f'{number:04}/result.txt').read_text().split()[-1]

    with ThreadPoolExecutor(WORKERS) as pool:
        list(pool.map(test, range(len(found))))
    if end(0) != '0':
        sys.exit(f'The tests do not pass in a copy with no error. See {COPIES}/0000/result.txt.')
    ends = [end(n) for n in range(len(found))]
    missed = []
    for number, (path, start, end, new, line, text) in list(enumerate(found))[1:]:
        if ends[number] == '0':
            old = path.read_text()[start:end]
            missed.append(f'{path.relative_to(ROOT)}:{line}: {old.strip()!r} -> {new.strip()!r}: {text}')
    print('\n'.join(sorted(missed)))
    print(f'The tests found {len(found) - 1 - len(missed)} of {len(found) - 1} errors ({ends.count("124")} with the time limit).')
    shutil.rmtree(COPIES)


if __name__ == '__main__':
    if sys.argv[1:2] == ['reach']:
        reach()
    elif sys.argv[1:2] == ['errors']:
        errors(int(sys.argv[2]) if len(sys.argv) > 2 else None, tuple(sys.argv[3:]))
    else:
        sys.exit(__doc__)
