"""Read the files that Blood wrote (STEP, STL, 3MF) with Python, and compare them with the shapes of badcad.

Use: python compare.py <exact|mesh> <folder that the program `parity` wrote>

The Blood tests compare the numbers of the shapes. This script makes sure that other software can read the files, and
that the surfaces agree. The last check compares wrong shapes, and stops if the comparison accepts one of them.
"""
import sys
import tempfile
import zipfile
from pathlib import Path
from xml.etree import ElementTree

import manifold3d
import numpy as np
from badcad import cube, occt, set_engine
from OCP.Message import Message

import reference
from compare_pictures import check_picture, check_svg

VOLUME = 1e-4        # the largest relative difference of a volume
SIDE = 0.01          # mm: the largest difference of a side of the box
SURFACE = 0.01       # mm: the largest mean distance between the two surfaces (the tolerance of the meshes)


def relative(a, b):
    return abs(a - b) / max(abs(a), abs(b), 1e-9)


class Report:
    """The differences of one shape. `bad` has a text for each check that failed."""

    def __init__(self, name):
        self.name, self.bad, self.worst = name, [], {}

    def same(self, what, blood, python):
        if blood != python:
            self.bad.append(f'{what}: Blood {blood}, Python {python}')

    def near(self, what, difference, limit, detail=''):
        group = what.split(':')[0]
        self.worst[group] = max(self.worst.get(group, 0.0), difference)
        if not difference <= limit:
            self.bad.append(f'{what}: the difference {difference:.3g} is more than {limit:g} {detail}')

    def size(self, what, blood, python, limit=VOLUME):
        self.near(what, relative(blood, python), limit, f'(Blood {blood:.6g}, Python {python:.6g})')

    def box(self, what, blood, python):
        self.near(what, max(abs(a - b) for a, b in zip(blood, python, strict=True)), SIDE)


def read_stl(path):
    data = Path(path).read_bytes()
    count = int.from_bytes(data[80:84], 'little')
    rows = np.frombuffer(data, np.dtype([('n', '<f4', 3), ('p', '<f4', (3, 3)), ('a', '<u2')]), offset=84)
    assert len(rows) == count, f'{path}: the header has {count} triangles, and the file has {len(rows)}'
    points, index = np.unique(rows['p'].reshape(-1, 3), axis=0, return_inverse=True)
    return points.astype(float), index.reshape(-1, 3)


def mesh_volume(points, triangles):
    a, b, c = (points[triangles[:, k]] for k in range(3))
    return float(np.einsum('ij,ij->i', a, np.cross(b, c)).sum() / 6)


def mesh_area(points, triangles):
    a, b, c = (points[triangles[:, k]] for k in range(3))
    return float(np.linalg.norm(np.cross(b - a, c - a), axis=1).sum() / 2)


def is_closed(triangles):
    """Each edge goes the same number of times in each direction."""
    e = np.concatenate([triangles[:, [0, 1]], triangles[:, [1, 2]], triangles[:, [2, 0]]])
    n = int(triangles.max()) + 1
    there, back = np.sort(e[:, 0] * n + e[:, 1]), np.sort(e[:, 1] * n + e[:, 0])
    return bool((there == back).all())


def python_mesh(solid):
    m = solid.manifold.to_mesh64()
    return np.asarray(m.vert_properties, float)[:, :3], np.asarray(m.tri_verts, int)


def difference(a, b):
    """The volume that is in only one of two meshes."""
    def body(m):
        out = manifold3d.Manifold(manifold3d.Mesh64(np.array(m[0], np.float64, order='C'), np.array(m[1], np.uint64, order='C')))
        assert out.status() == manifold3d.Error.NoError, f'Manifold does not accept the mesh: {out.status()}'
        return out
    a, b = body(a), body(b)
    return (a - b).volume() + (b - a).volume()


def read_step(path):
    from OCP.IFSelect import IFSelect_RetDone
    from OCP.STEPControl import STEPControl_Reader
    reader = STEPControl_Reader()
    assert reader.ReadFile(str(path)) == IFSelect_RetDone, f'{path}: OCCT can not read the file'
    reader.TransferRoots()
    return reader.OneShape()


def round_trip(solid):
    """The solid after Python writes it to a STEP file and reads the file. The round trip can change the volume a little."""
    with tempfile.TemporaryDirectory() as folder:
        occt.write_step(solid.occ, f'{folder}/a.step')
        return read_step(f'{folder}/a.step')


def check_solid(report, solid, folder):
    """`solid` is the shape from Python."""
    points, triangles = read_stl(folder / f'{report.name}.stl')
    want = python_mesh(solid)
    report.size('volume: STL', mesh_volume(points, triangles), mesh_volume(*want))
    report.box('box: STL', [*points.min(0), *points.max(0)], [*want[0].min(0), *want[0].max(0)])
    if is_closed(triangles):
        report.near('surface', difference((points, triangles), want) / mesh_area(*want), SURFACE)
    else:
        report.bad.append('the STL file has an open edge')
    step = folder / f'{report.name}.step'
    report.same('there is a STEP file', step.exists(), solid.is_exact())
    if step.exists() and solid.is_exact():
        shape, python = read_step(step), round_trip(solid)
        report.same('solids in the STEP file', len(occt.solids(shape)), len(occt.solids(python)))
        report.size('volume: STEP', occt.volume(shape), occt.volume(python))
        report.box('box: STEP', occt.bounding_box(shape), occt.bounding_box(python))


def read_assembly(path):
    """[(name, colour, volume)] of the parts, and the name of the assembly."""
    from OCP.IFSelect import IFSelect_RetDone
    from OCP.Quantity import Quantity_Color, Quantity_TypeOfColor
    from OCP.STEPCAFControl import STEPCAFControl_Reader
    from OCP.TCollection import TCollection_ExtendedString
    from OCP.TDataStd import TDataStd_Name
    from OCP.TDF import TDF_Label
    from OCP.TDocStd import TDocStd_Document
    from OCP.XCAFApp import XCAFApp_Application
    from OCP.XCAFDoc import XCAFDoc_ColorType, XCAFDoc_DocumentTool
    from OCP.collections import Sequence_TDF_Label as Labels

    doc = TDocStd_Document(TCollection_ExtendedString('MDTV-XCAF'))
    XCAFApp_Application.GetApplication_s().InitDocument(doc)
    reader = STEPCAFControl_Reader()
    reader.SetColorMode(True)
    reader.SetNameMode(True)
    assert reader.ReadFile(str(path)) == IFSelect_RetDone
    assert reader.Transfer(doc)
    shapes, colours = (f(doc.Main()) for f in (XCAFDoc_DocumentTool.ShapeTool_s, XCAFDoc_DocumentTool.ColorTool_s))

    def name(label):
        found = TDataStd_Name()
        return found.Get().ToExtString() if label.FindAttribute(TDataStd_Name.GetID_s(), found) else None

    free = Labels()
    shapes.GetFreeShapes(free)
    out = []
    parts = Labels()
    shapes.GetComponents_s(free.Value(1), parts)
    for i in range(1, parts.Length() + 1):
        label = TDF_Label()
        shapes.GetReferredShape_s(parts.Value(i), label)
        shape, colour, text = shapes.GetShape_s(label), Quantity_Color(), None
        for kind in (XCAFDoc_ColorType.XCAFDoc_ColorSurf, XCAFDoc_ColorType.XCAFDoc_ColorGen):
            if text is None and colours.GetColor(shape, kind, colour):
                rgb = colour.Values(Quantity_TypeOfColor.Quantity_TOC_sRGB)
                text = '#' + ''.join(f'{round(255 * v):02X}' for v in rgb)
        out.append((name(label), text, occt.volume(shape)))
    return name(free.Value(1)), out


def check_assembly(report, path, parts):
    title, found = read_assembly(path)
    report.same('name of the assembly', title, 'demo')
    report.same('names', [n for n, _, _ in found], [n for n, _, _ in parts])
    report.same('colours', [c for _, c, _ in found], [c and c.upper() for _, _, c in parts])
    for (name, _, volume), (_, solid, _) in zip(found, parts):
        report.size(f'volume: {name}', volume, solid.volume())


CORE = '{http://schemas.microsoft.com/3dmanufacturing/core/2015/02}'


def read_3mf(path):
    """[(name, colour, points, triangles)] of the objects that the build uses."""
    with zipfile.ZipFile(path) as z:
        assert z.testzip() is None
        assert set(z.namelist()) == {'[Content_Types].xml', '_rels/.rels', '3D/3dmodel.model'}, z.namelist()
        root = ElementTree.fromstring(z.read('3D/3dmodel.model'))
    colours = [b.get('displaycolor') for b in root.iter(f'{CORE}base')]
    objects = {o.get('id'): o for o in root.iter(f'{CORE}object')}
    out = []
    for item in root.iter(f'{CORE}item'):
        o = objects[item.get('objectid')]
        points = np.array([[float(v.get(k)) for k in 'xyz'] for v in o.iter(f'{CORE}vertex')])
        triangles = np.array([[int(t.get(k)) for k in ('v1', 'v2', 'v3')] for t in o.iter(f'{CORE}triangle')])
        out.append((o.get('name'), colours[int(o.get('pindex'))] if o.get('pid') else None, points, triangles))
    return out


def check_3mf(report, path, parts):
    found = read_3mf(path)
    report.same('names', [f[0] for f in found], [n for n, _, _ in parts])
    report.same('colours', [f[1] for f in found], [c and c.upper() for _, _, c in parts])
    for (name, _, points, triangles), (_, solid, _) in zip(found, parts):
        report.size(f'volume: {name}', mesh_volume(points, triangles), mesh_volume(*python_mesh(solid)))
        report.same(f'closed mesh of {name}', is_closed(triangles), True)


def attempt(report, check, *args):
    try:
        check(report, *args)
    except Exception as e:
        report.bad.append(f'{type(e).__name__}: {str(e).splitlines()[0] if str(e) else e!r}')
    return report


def wrong_shapes(folder, engine, parts):
    """Compare good files of Blood with wrong shapes, names, and colours. Each comparison must fail in the check that
    must find it."""
    nut, knockout = reference.SOLIDS['nut'], reference.SOLIDS['knockout']
    renamed = [('bose', *parts[0][1:]), *parts[1:]]
    painted = [(*parts[0][:2], '#c9a54b'), *parts[1:]]
    larger = [(parts[0][0], parts[0][1] + cube(3, 3, 3).move(x=50), parts[0][2]), *parts[1:]]
    cases = [
        ('a nut that is 0.01 mm larger', 'volume: STL', check_solid, 'nut', reference.hardware.nut(3.01), folder),
        ('a nut that is 0.02 mm away', 'box: STL', check_solid, 'nut', nut().move(x=0.02), folder),
        ('a different shape', 'surface', check_solid, 'panel_hole', knockout(), folder),
        ('a different name in the 3MF file', 'names', check_3mf, '3mf', folder / 'parts.3mf', renamed),
        ('a different colour in the 3MF file', 'colours', check_3mf, '3mf', folder / 'parts.3mf', painted),
        ('a larger part in the 3MF file', 'volume: base', check_3mf, '3mf', folder / 'parts.3mf', larger),
        ('a picture of a different solid', 'outline', check_picture, 'png', folder / 'base.png', knockout(), {}),
        ('a picture with a different light', 'colour', check_picture, 'png', folder / 'base.png', parts[0][1], {'light': (-1, 1, 0)}),
        ('a different shape in the SVG file', 'volume: loop', check_svg, 'svg', folder / 'plate.svg', reference.files.plate().scale(1.01, 1.01)),
    ]
    if engine == 'exact':
        cases += [
            ('a larger nut in the STEP file', 'volume: STEP', check_solid, 'nut', reference.hardware.nut(3.01), folder),
            ('a nut in the STEP file at a different place', 'box: STEP', check_solid, 'nut', nut().move(x=0.02), folder),
            ('one more solid in the STEP file', 'solids in the STEP file', check_solid, 'nut', nut() + cube(1, 1, 1).move(x=50), folder),
            ('a different name in the assembly', 'names', check_assembly, 'assembly', folder / 'assembly.step', renamed),
            ('a different colour in the assembly', 'colours', check_assembly, 'assembly', folder / 'assembly.step', painted),
            ('a larger part in the assembly', 'volume: base', check_assembly, 'assembly', folder / 'assembly.step', larger),
        ]
    for text, check, function, name, *args in cases:
        report = attempt(Report(name), function, *args)
        if not any(b.startswith(check) for b in report.bad):
            raise SystemExit(f'the comparison is not correct: the check "{check}" accepted {text}')
    return len(cases)


def main():
    engine, folder = sys.argv[1], Path(sys.argv[2])
    Message.DefaultMessenger_s().ChangePrinters().Clear()  # no reports of OCCT about each STEP file
    set_engine('occt' if engine == 'exact' else 'manifold')
    solids = reference.SOLIDS | (reference.EXACT_SOLIDS if engine == 'exact' else reference.MESH_SOLIDS)
    reports = [attempt(Report(name), check_solid, make(), folder) for name, make in solids.items()]
    parts = [(name, make(), colour) for name, make, colour in reference.PARTS]
    reports.append(attempt(Report('parts.3mf'), check_3mf, folder / 'parts.3mf', parts))
    if engine == 'exact':
        reports.append(attempt(Report('assembly.step'), check_assembly, folder / 'assembly.step', parts))
    for name, make, options in reference.PICTURES:
        reports.append(attempt(Report(f'{name}.png'), check_picture, folder / f'{name}.png', make(), options))
    reports.append(attempt(Report('plate.svg'), check_svg, folder / 'plate.svg', reference.files.plate()))
    groups = ('volume', 'box', 'surface', 'outline', 'colour')
    print(f'{"":20}' + ''.join(f'{g:>10}' for g in groups))
    for r in reports:
        cells = ''.join(f'{r.worst[g]:10.1e}' if g in r.worst else f'{"":10}' for g in groups)
        print(f'{r.name:20}{cells}  {"ok" if not r.bad else "FAILED"}')
        for b in r.bad:
            print(f'    {b}')
    wrong = wrong_shapes(folder, engine, parts)
    failed = sum(bool(r.bad) for r in reports)
    print(f'{engine}: {len(reports) - failed} of {len(reports)} files agree. {wrong} of {wrong} wrong inputs were found.')
    sys.exit(bool(failed))


if __name__ == '__main__':
    main()
