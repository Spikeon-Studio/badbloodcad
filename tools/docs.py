"""Make sure that the pages in docs/ agree with the library.

python3 tools/docs.py    List each problem. The exit code is 1 if there is a problem.

- Each public function has a page with its name, and each page has a function.
- The signature on the page is the signature in the source.
- The index lists the page.
- Each link in docs/ and in the README goes to a file and a heading that exist.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DOCS = ROOT / 'docs'
OTHER = {'README', 'types'}    # the pages that are not for one function


def plain(code):
    """The code with no space, so a signature on one line and on many lines are equal."""
    return re.sub(r'\s', '', code).replace(',)', ')')


def functions():
    """The source from each public function to the end of its file, by name."""
    found = {}
    for file in sorted((ROOT / 'lib').rglob('*.blood')):
        text = file.read_text()
        for m in re.finditer(r'(?m)^pub fn ([\w.]+)', text):
            found[m[1]] = text[m.start():m.start() + 2000]
    return found


def anchors(text):
    """The names that GitHub gives to the headings of a page."""
    return {re.sub(r'[^\w\- ]', '', h.lower()).replace(' ', '-') for h in re.findall(r'(?m)^#+ (.+)$', text)}


def problems():
    source, pages = functions(), {p.stem: p.read_text() for p in DOCS.glob('*.md')}
    for name in sorted(source.keys() - pages.keys()):
        yield f'docs/{name}.md: the page is not there'
    for name in sorted(pages.keys() - source.keys() - OTHER):
        yield f'docs/{name}.md: no public function has this name'
    for name in sorted(source.keys() & pages.keys()):
        m = re.search(r'```rust\n(pub fn .+?)\n```', pages[name], re.S)
        if not m or not plain(source[name]).startswith(plain(m[1]) + '{'):
            yield f'docs/{name}.md: the signature is not the signature in the source'
        if f']({name}.md)' not in pages['README']:
            yield f'docs/README.md: no link to {name}.md'
    for file in [ROOT / 'README.md', *sorted(DOCS.glob('*.md'))]:
        text = re.sub(r'(?s)```.*?```', '', file.read_text())
        for link in re.findall(r'\]\(([^)\s]+)\)', text):
            if re.match(r'\w+:', link):
                continue
            path, _, anchor = link.partition('#')
            target = file.parent / path if path else file
            if not target.exists() or anchor and anchor not in anchors(target.read_text()):
                yield f'{file.relative_to(ROOT)}: the link {link} goes to nothing'


if __name__ == '__main__':
    found = list(problems())
    print('\n'.join(found) or f'ok: {len(functions())} functions, and each has a correct page')
    sys.exit(bool(found))
