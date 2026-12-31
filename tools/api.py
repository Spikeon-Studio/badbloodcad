"""Find the functions and the parameters of badcad for Python that badbloodcad does not have.

Use: BADCAD=<folder of badcad> python3 tools/api.py    The exit code is 0 if each name is in badbloodcad or in `tools/api.txt`.

`tools/api.txt` has one line for each Python name that is different in Blood, or that Blood does not have:
    Solid.move = Solid.translate                 the name in Blood
    Solid.sweep: up = align                      the name of a parameter in Blood
    Solid.png: max_edge -  the reason            Blood does not have the parameter
    display.display -  the reason                Blood does not have the function
    *: fn = segments                             a parameter of all the functions
"""
import ast
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).parent.parent
SKIP = {'self', 'cls', 'args', 'kwargs'}


def python_names(folder):
    """{name: parameters} of the public functions and methods. A method has the name of its class before it."""
    out = {}
    for path in sorted(Path(folder).glob('badcad/**/*.py')):
        for node in ast.parse(path.read_text()).body:
            group = [('', node)] if isinstance(node, ast.FunctionDef) else []
            if isinstance(node, ast.ClassDef) and not node.name.startswith('_'):
                group = [(node.name + '.', m) for m in node.body if isinstance(m, ast.FunctionDef)]
            for owner, f in group:
                if f.name.startswith('_'):
                    continue
                a = f.args
                names = [p.arg for p in [*a.posonlyargs, *a.args, *a.kwonlyargs] if p.arg not in SKIP]
                prefix = owner if owner or path.stem == 'badcad' else path.stem + '.'
                out[prefix + f.name] = names
    return out


def blood_names(folder):
    """{name: parameters} of the public functions. A parameter that is a struct adds the fields of the struct."""
    text = '\n'.join(p.read_text() for p in sorted(Path(folder).glob('**/*.blood')))
    fields = {m[1]: re.findall(r'^\s*pub (\w+):', m[2], re.M) for m in re.finditer(r'^pub struct (\w+) \{\n(.*?)^\}', text, re.M | re.S)}
    out = {}
    for m in re.finditer(r'^pub fn ([\w.]+)(?:<[^>]*>)?\(', text, re.M):
        depth, part, parts = 0, '', []
        for i in range(m.end(), len(text)):
            c = text[i]
            arrow = c == '>' and text[i - 1] == '-'
            if c == ')' and not depth:
                break
            depth += c in '(<[{'
            depth -= c in ')>]}' and not arrow
            if c == ',' and not depth:
                parts.append(part)
                part = ''
            else:
                part += c
        parts = [p.split('=')[0].split(':', 1) for p in [*parts, part] if ':' in p]
        names = set()
        for name, kind in parts:
            names.add(name.replace('mut ', '').replace('move ', '').strip())
            names.update(fields.get(kind.strip(), []))
        out[m[1]] = names
    return out


def table(path):
    """The names, the parameters, and the reasons from the file."""
    names, params, reasons = {}, {}, {}
    for line in Path(path).read_text().splitlines():
        line = line.strip()
        if not line or line.startswith('#'):
            continue
        name, colon, rest = line.partition(': ')
        if ' - ' in name or ' = ' in name or not colon:
            name, rest = '', line
        key, sign, value = re.match(r'(\S+) (=|-) *(.*)', rest).groups()
        if name:
            params[name, key] = value if sign == '=' else None
        else:
            names[key] = value if sign == '=' else None
        if sign == '-':
            assert value, f'no reason: {line}'
            reasons[name, key] = value
    return names, params, reasons


def main():
    python, blood = python_names(os.environ['BADCAD']), blood_names(ROOT / 'lib')
    names, params, reasons = table(ROOT / 'tools/api.txt')
    bad, used = [], set()
    for name, args in python.items():
        there = names.get(name, name)
        used.add(name)
        if there is None:
            continue
        if there not in blood:
            bad.append(f'{name}({", ".join(args)}): no function {there}')
            continue
        for a in args:
            key = (name, a) if (name, a) in params else ('*', a)
            used.add(key)
            want = params.get(key, a)
            if want is not None and want not in blood[there]:
                bad.append(f'{name}: {a} is not in {there}({", ".join(sorted(blood[there]))})')
    bad += [f'tools/api.txt: {name} is not a function of badcad' for name in names if name not in used]
    bad += [f'tools/api.txt: "{": ".join(key)}" has no use' for key in params if key not in used]
    print('\n'.join(bad))
    print(f'{len(python)} functions of badcad: {len(bad)} differences without a line in tools/api.txt, {len(reasons)} with a reason')
    sys.exit(bool(bad))


if __name__ == '__main__':
    main()
