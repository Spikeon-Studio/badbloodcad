"""Read the sections of the text of a pull request."""
import re

HEADING = re.compile(r'^#{1,6}\s+(?P<name>.*?)\s*$')
BULLET = re.compile(r'^[-*]\s+')


def section_lines(body, name):
    lines, inside = [], False
    for raw in (body or '').splitlines():
        line = raw.strip()
        heading = HEADING.match(line)
        if heading:
            inside = heading.group('name').lower() == name.lower()
        elif inside:
            lines.append(line)
    return lines


def bullets(lines):
    out, goes_on = [], False
    for line in lines:
        if BULLET.match(line):
            out.append(BULLET.sub('', line))
            goes_on = True
        elif line and goes_on:
            out[-1] += f' {line}'
        else:
            goes_on = False
    return out
