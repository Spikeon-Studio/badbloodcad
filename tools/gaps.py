"""Find code that the Blood tests do not examine.

python3 tools/gaps.py reach           List the functions that no test in the same file reaches. The search uses only names.
python3 tools/gaps.py errors [N] [FILE...]
                                      Put N small errors (default: all, about 7 minutes) in copies of lib, one in each
                                      copy, and list the errors that the tests do not find. Examine each line of the
                                      list: some errors can not change a result. FILE selects the files by a part of
                                      their path, for example `errors 99 solid/cube.blood` or `errors 99 lib/table/`.
python3 tools/gaps.py parameters [N] [FILE...]
                                      Give each parameter of each function a constant value, one in each copy, and list
                                      the parameters for which no test fails: their value is not tested. A parameter
                                      with a default value gets that value and a different value, so the tests must use
                                      both. A list of numbers gets one change for each number, and a structure gets one
                                      change for each field that the function reads. A truth value and an enum get each
                                      value.
python3 tools/gaps.py unmeasured [FILE...]
                                      List the parameters that `parameters` can not change, with their types.

The tool examines the package `lib` of this repository. For a different workspace that uses badbloodcad, set ROOT to its
folder and PACKAGES to its packages, for example PACKAGES=grimoire,cli. The folder of a package must be in the workspace.
WORKERS is the number of copies at the same time. Tests that start the compiler need a small number, for example 4.
TEST_SECONDS is the time limit of one test (default 30). The limit for all the tests of a copy is eight times this value.
NEAR=1 runs only the tests of the changed file and of its direct callers. This is faster, but the list can be longer.
SHARE=4 examines about a quarter of the changes. It selects them by their text, so the selection stays the same if a
function moves to a different line or file.
"""
import os
import queue
import random
import re
import shutil
import subprocess
import sys
import zlib
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent.parent
ROOT = Path(os.environ.get('ROOT', HERE)).resolve()
PACKAGES = os.environ.get('PACKAGES', 'lib').split(',')
COPIES = ROOT / 'out/gaps'
WORKERS = int(os.environ.get('WORKERS', 12))
TEST_SECONDS = int(os.environ.get('TEST_SECONDS', 30))
NEAR = os.environ.get('NEAR') == '1'
SHARE = int(os.environ.get('SHARE', 1))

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
    """The functions of all the files in the folders, and the functions that each one calls."""

    def __init__(self, folders):
        self.file, self.body, self.tests = {}, {}, {}
        for path in [f for folder in folders for f in sources(folder)]:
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
    calls = Calls((*PACKAGES, 'parity'))
    all_reached = calls.reached([t for texts in calls.tests.values() for t in texts])
    for path in sorted(set(calls.file.values())):
        here = calls.reached(calls.tests.get(path, []))
        for name in (n for n, p in calls.file.items() if p == path and n not in here):
            print(f'{path.relative_to(ROOT)}: {name}: {"only tests of other files" if name in all_reached else "NO TEST"}')
    print(f'{len(calls.file)} functions, {sum(map(len, calls.tests.values()))} tests')


def product_files():
    """Each file of the packages, and the private functions of its package that only tests call. Two packages can have
    different functions with the same name, so this examines each package separately."""
    for folder in PACKAGES:
        calls = Calls([folder])
        in_tests = calls.reached([t for texts in calls.tests.values() for t in texts])
        product = calls.reached([b for n, b in calls.body.items() if n.startswith('Kernel.') or re.search(rf'(?m)^pub fn {re.escape(n)}\b', calls.file[n].read_text())])
        for path in sources(folder):
            yield path, in_tests - product


def places():
    """(file, start, end, new text, line number, line) for each possible error."""
    for path, only_tests in product_files():
        if path.name in ('ffi.blood', 'testing.blood', 'package.blood', 'kernels.blood'):
            continue
        text = path.read_text()
        skip = [m.span() for m in SKIP.finditer(text)]
        at = 0
        for item in ITEM.split(text):  # a private function that only tests call is a part of the tests
            m = re.match(r'priv fn ([\w.]+)', item)
            if m and m[1] in only_tests:
                skip.append((at, at + len(item)))
            at += len(item)
        for pattern, new in ERRORS:
            for m in re.finditer(pattern, text):
                start = text.rfind('\n', 0, m.start()) + 1
                line = text[start:text.find('\n', m.start())].strip()
                if not any(a <= m.start() < b for a, b in skip) and not NO_EFFECT.search(line):
                    yield path, m.start(), m.end(), new, text.count('\n', 0, start) + 1, line


def parts_of(text):
    """The parts of a list of parameters or of types."""
    out, depth, part = [], 0, ''
    for i, c in enumerate(text):
        depth += (c in '([{<') - (c in ')]}' or c == '>' and text[i - 1] != '-')
        if c == ',' and depth == 0:
            out.append(part.strip())
            part = ''
        else:
            part += c
    return [*out, part.strip()] if part.strip() else out


def closed(text, at):
    """The end of the group that starts at `at`."""
    depth = 0
    for i in range(at, len(text)):
        depth += (text[i] in '([{') - (text[i] in ')]}')
        if depth == 0:
            return i + 1


SIMPLE = {'f64': '7.25', 'u64': '3', 'u32': '3', 'i64': '3', 'i32': '3', 'u8': '3', 'str': '"zq"'}


class Types:
    """The enums and the structures of all the packages."""

    def __init__(self):
        self.enums, self.structs = {}, {}
        folders = dict.fromkeys(['lib' if ROOT == HERE else str(HERE / 'lib'), *PACKAGES])
        for path in [f for folder in folders for f in sources(folder)]:
            text = re.sub(r'(?m)^\s*//.*\n', '', path.read_text())
            prefix = 'badbloodcad.' if ROOT != HERE and HERE / 'lib' in path.parents else ''
            for m in re.finditer(r'(?m)^(?:pub |priv )?enum ([\w.]+) \{', text):
                body = text[m.end():closed(text, m.end() - 1) - 1]
                names = [v for v in re.split(r'[\s,]+', body) if v]
                if all(re.fullmatch(r'\w+', v) for v in names):
                    self.enums[prefix + m[1]] = names
            for m in re.finditer(r'(?m)^(?:pub |priv )?struct ([\w.]+) \{', text):
                body = text[m.end():closed(text, m.end() - 1) - 1]
                fields = re.findall(r'(?m)^\s*(?:pub |priv )?(\w+): (.+?)(?: = (.+?))?,?$', body)
                self.structs[prefix + m[1]] = fields

    def values(self, name, kind, usual):
        """The constant values for a parameter."""
        if kind == 'bool':
            return ['true', 'false']
        if kind in self.enums:
            return [f'.{v}' for v in self.enums[kind]]
        out = [usual] if usual else []
        if kind in SIMPLE:
            out += [SIMPLE[kind]]
        elif re.fullmatch(r'\[[^;]+\]', kind):
            out += [f'{name}[0..0]']
        elif kind.startswith('Vec<'):
            out += ['[]']
        elif kind.startswith('Option<'):
            out += ['.None']
        elif kind.startswith('(') and set(parts_of(kind[1:-1])) <= set(SIMPLE):
            kinds = parts_of(kind[1:-1])
            out += [f'({", ".join(SIMPLE[k] if i == n else f"{name}.{i}" + ".clone()" * (k == "str") for i, k in enumerate(kinds))})' for n in range(len(kinds))]
        elif m := re.fullmatch(r'\[f64; (\d+)\]', kind):
            out += [f'[{", ".join("7.25" if i == n else f"{name}[{i}]" for i in range(int(m[1])))}]' for n in range(int(m[1]))]
        return list(dict.fromkeys(out))


def parameter_places(unmeasured=None):
    """The same as `places`, for the parameters: the change is a new line at the start of the function."""
    types = Types()
    for path, only_tests in product_files():
        if path.name in ('ffi.blood', 'testing.blood', 'package.blood', 'kernels.blood'):
            continue
        text = path.read_text()
        for m in re.finditer(r'(?m)^(?:pub |priv |    )?fn ([\w.]+)(?:<[^>(]*>)?(?=\()', text):
            if m[0].startswith(' ') and not re.findall(r'(?m)^\w.*', text[:m.start()])[-1].startswith('pub layer '):
                continue  # a function of a service has no body, and a private layer is a part of the tests
            if m[0].startswith('priv') and m[1] in only_tests:
                continue
            end = closed(text, m.end())
            start = end
            while True:  # the body is the first group that is not a list of effects or errors
                start = text.index('{', start)
                word = text[end:start].split()[-1:]
                stop = closed(text, start)
                if word not in (['needs'], ['fails'], ['requires'], ['ensures']):
                    break
                start = stop
            body = text[start:stop]
            for parameter in parts_of(re.sub(r'(?m)//.*$', '', text[m.end() + 1:end - 1])):
                k = re.fullmatch(r'(?s)(?:move )?(\w+): (.+?)(?: = (.+))?', parameter)
                if not k:  # the function changes a `mut` parameter, so a test always reads it
                    if unmeasured is not None:
                        unmeasured.append(f'{path.relative_to(ROOT)}: {m[1]}: {parameter}')
                    continue
                name, kind, usual = k.groups()
                changes = [(name, f'{name} = {v}', v) for v in types.values(name, kind, usual)]
                for field, field_kind, field_usual in types.structs.get(kind, []):
                    if re.search(rf'\b{name}\.{field}\b', body):
                        changes += [(name, f'{name}.{field} = {v}', f'{kind} {{ {field}: {v}, ..{name}.clone() }}') for v in types.values(f'{name}.{field}', field_kind, field_usual)]
                if unmeasured is not None and not changes:
                    unmeasured.append(f'{path.relative_to(ROOT)}: {m[1]}: {parameter}')
                for _, label, value in changes:
                    yield path, start + 1, start + 1, f'\n    let {name}: {kind} = {value}\n', text.count('\n', 0, m.start()) + 1, f'{m[1]}: {label}'


def make_copy(folder):
    """A copy of the packages. The tests of a copy that Blood knows are much faster, so many errors use one copy."""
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


def errors(find_places, count, files):
    found = [p for p in find_places() if not files or any(f in str(p[0].relative_to(ROOT)) for f in files)]
    texts = {p[0]: p[0].read_text() for p in found}
    if SHARE > 1:
        found = [p for p in found if zlib.crc32(f'{texts[p[0]][p[1]:p[2]]}|{p[3]}|{p[5]}'.encode()) % SHARE == 0]
    random.Random(1).shuffle(found)
    found = found[:count]
    first = found[0]
    found = [(first[0], 0, 0, '', 0, 'no error'), *found]  # the copy 0 has no error, and its tests must pass
    shutil.rmtree(COPIES, ignore_errors=True)
    free = queue.SimpleQueue()
    for number in range(min(WORKERS, len(found))):
        make_copy(COPIES / f'{number:04}')
        free.put(COPIES / f'{number:04}')
    names = ' '.join(re.search(r'name: "(.+?)"', (ROOT / p / 'package.blood').read_text())[1] for p in PACKAGES)

    def test(number):
        """Run the tests of the changed file and of its direct callers. Only if they do not find the error, run all the
        tests. Each copy has its own container, because the tests of two copies can use the same files. The result is the
        exit code and the output."""
        path, first, last, new, _, _ = found[number]
        folder = free.get()
        text = texts[path]
        copy = folder / path.relative_to(ROOT)
        copy.write_text(text[:first] + new + text[last:])
        start = f'GRIMOIRE_HOME=$PWD timeout {8 * TEST_SECONDS} blood test'
        # with -x, Blood stops after the first failure, but it does the tests one after the other
        end = f'{"-x " if number else ""}--json --timeout={TEST_SECONDS} > result.txt 2>&1'
        # Blood selects more than 500 tests only with --all-reaching
        many = f'if grep -q "over 500 tests" result.txt; then {start} --all-reaching {path.relative_to(ROOT)} {end}; code=$?; fi; '
        near = f'{start} {path.relative_to(ROOT)} {end}; code=$?; {many}' if number else 'code=0; '
        # exit 2: the file and its callers have no test
        every = f'if [ $code = 0 ] || [ $code = 2 ]; then {start} --all-reaching {names} {end}; code=$?; fi; '
        if NEAR:
            every = 'if grep -q "unknown test target" result.txt; then code=0; fi; '
        if NEAR and not number:
            near, every = f'{start} --all-reaching {" ".join(str(f.relative_to(ROOT)) for f in texts)} {end}; code=$?; ', ''
        command = f'cd {folder.relative_to(ROOT)} && {{ {near} {every} echo "exit $code" >> result.txt; }}'
        subprocess.run([ROOT / 'container/run.sh', command], check=True)
        copy.write_text(text)
        result = (folder / 'result.txt').read_text()
        free.put(folder)
        return result.split()[-1], result

    code, result = test(0)
    if code != '0':
        sys.exit(f'{result}\nThe tests do not pass in a copy with no error.')
    with ThreadPoolExecutor(WORKERS) as pool:
        results = [(code, result), *pool.map(test, range(1, len(found)))]
    ends = [r[0] for r in results]
    missed, refused = [], []
    for number, (path, start, end, new, line, text) in list(enumerate(found))[1:]:
        place = f'{path.relative_to(ROOT)}:{line}: '
        if find_places == parameter_places:
            if ends[number] == '0':
                missed.append(place + text)
            elif re.search(r'"refused":\s*[1-9]', results[number][1]):
                refused.append(place + text)
        elif ends[number] == '0':
            old = texts[path][start:end]
            missed.append(f'{path.relative_to(ROOT)}:{line}: {old.strip()!r} -> {new.strip()!r}: {text}')
    print('\n'.join(sorted(missed)))
    if refused:
        print('Blood refuses these changes, so examine these parameters yourself:', *sorted(refused), sep='\n')
    print(f'The tests found {len(found) - 1 - len(missed) - len(refused)} of {len(found) - 1} errors ({ends.count("124")} with the time limit).')
    shutil.rmtree(COPIES)


if __name__ == '__main__':
    if sys.argv[1:2] == ['reach']:
        reach()
    elif sys.argv[1:2] == ['errors']:
        errors(places, int(sys.argv[2]) if len(sys.argv) > 2 else None, tuple(sys.argv[3:]))
    elif sys.argv[1:2] == ['parameters']:
        errors(parameter_places, int(sys.argv[2]) if len(sys.argv) > 2 else None, tuple(sys.argv[3:]))
    elif sys.argv[1:2] == ['unmeasured']:
        rest = []
        count = len(list(parameter_places(rest)))
        print(*[line for line in rest if not sys.argv[2:] or any(f in line for f in sys.argv[2:])], sep='\n')
        print(f'{count} changes, and {len(rest)} parameters with no change')
    else:
        sys.exit(__doc__)
