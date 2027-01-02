# badbloodcad

badbloodcad is the version of [badcad](https://github.com/spikeon/badcad) for the [Blood](https://github.com/anomalyco/blood) language. It makes exact solids with OpenCascade (OCCT) and mesh solids with Manifold.

Status: work in progress. There is no release, and the functions can change.

badbloodcad has the functions of badcad:

- **Solids:** `cube`, `cylinder`, `conic`, `sphere`, `threads`, `hull`, `loft`, `sweep`, and solids from flat shapes
- **Flat shapes:** `square`, `circle`, `polygons`, `offset`, and `text`
- **Edges:** `fillet`, `chamfer`, `round_top`, and `edges` to select the edges
- **Changes:** the booleans, moves, `warp`, `smooth`, `level_set`, and the Minkowski functions
- **Files:** STL, STEP, 3MF, DXF, SVG, PNG pictures, and G-code

The file [`tools/api.txt`](tools/api.txt) lists each name that is different from badcad. It also gives the reason for each function that badbloodcad does not have, for example the functions for Jupyter.

## Example

A function that makes a part needs only the service `Kernel`. It can not read files, and it can not call native code.

```rust
pub fn plate() -> badbloodcad.Solid needs { badbloodcad.Kernel } fails { badbloodcad.Error } {
    let body = badbloodcad.cube(40.0, 40.0, 5.0, center: true)?
    for x in [-15.0f64, 15.0] {
        body = body.cut(badbloodcad.cylinder(h: 20.0, d: 3.2, center: true)?.translate(x: x)?)?
    }
    body
}
```

The program selects the kernel and writes the files:

```rust
provide { badbloodcad.Kernel.Exact } {
    let s = plate()?
    std.sys.Fs.write("plate.step", s.step()?)?
    std.sys.Fs.write("plate.stl", s.stl()?)?
}
```

- `Kernel.Exact` makes the first shapes with OCCT. The result stays exact while OCCT gives a correct result. If OCCT gives no correct result, the solid becomes a mesh, and `is_exact` gives false.
- `Kernel.Mesh` makes the first shapes with Manifold. It can not write a STEP file. It is faster: the comparison program needs 6 seconds for its 109 shapes, and `Kernel.Exact` needs 13 seconds for 120 shapes.

A function that uses a file takes its bytes and not its path, so a part can not read the disk. Examples are `read_step`, `load_stl`, `dxf`, `svg_polygons`, and `text`, which takes the bytes of a font.

## Set up

You need Docker. The scripts install nothing on your computer.

Make the development image:

```bash
docker build -t badbloodcad:dev container
```

Make the native libraries. The first run compiles OCCT. It takes about 6 minutes on a computer with 32 processors, and about 30 minutes on a computer with 4:

```bash
container/native.sh
```

Get the packages that the library uses. Only this step needs the network in the container:

```bash
NET=1 container/run.sh 'blood pkg fetch'
```

If you change a file in `lib/shim`, make only the shim again:

```bash
container/native.sh shim
```

## Test

Each test is in the same file as its code. It examines one behavior, and its name tells the behavior. While you change a file, run only the tests of that file and of its direct callers:

```bash
container/run.sh 'blood test lib/solid/ops.blood'
```

When the work is complete, run all the checks one time:

```bash
container/run.sh 'blood check && blood lint && blood test badbloodcad --all-reaching'
```

Run the tests with the memory checker:

```bash
container/run.sh 'blood test badbloodcad --all-reaching --asan'
```

Find code that the tests do not examine:

```bash
python3 tools/gaps.py reach
```

This command puts 60 small errors in copies of the code, and lists the errors that the tests do not find:

```bash
python3 tools/gaps.py errors 60
```

With `NEAR=1`, the command runs only the tests of the changed file and of its direct callers. This is faster:

```bash
NEAR=1 python3 tools/gaps.py errors 60 solid/sweep.blood
```

This command gives each parameter a constant value, and lists the parameters that no test examines. The last argument selects a file or a folder:

```bash
NEAR=1 python3 tools/gaps.py parameters 9999 lib/solid/
```

Find the functions and the parameters of badcad that badbloodcad does not have. An empty list is correct:

```bash
BADCAD=../badcad python3 tools/api.py
```

## Compare with Python

The folder `parity` has 120 shapes for the exact kernel and 109 for the mesh kernel. Python and Blood make the same shapes. The Blood tests compare the numbers. Then Python reads the files from Blood and compares the surfaces and the pictures.

`PYTHON` is a Python with the packages of badcad. `BADCAD` and `GRIMOIRE` are the folders of the two repositories.

```bash
PYTHON=python3 BADCAD=../badcad GRIMOIRE=../part-grimoire parity/run.sh
```

## Folders

| Folder | Contents |
| --- | --- |
| `lib/solid`, `lib/shape` | The functions for solids and flat shapes |
| `lib/mesh` | The checks and the repair of a mesh |
| `lib/file` | The files: STL, 3MF, DXF, SVG, and G-code |
| `lib/curve`, `lib/path` | Arcs and splines through points, and paths of lines |
| `lib/text`, `lib/picture` | The letters of a font, and the PNG pictures |
| `lib/table` | The kernel: the table of the solids and the shapes |
| `lib/occt`, `lib/manifold` | The calls to the native libraries |
| `lib/shim` | The C functions for OCCT and FreeType |
| `parity` | The comparison with Python |
| `tools` | The search for code that the tests do not examine, and for functions that are not there |
| `container` | The development image and the native libraries |

## License

badbloodcad has the MIT license. OCCT has the LGPL 2.1 license with an exception. Manifold has the Apache 2.0 license, and FreeType has the FreeType license. `container/native.sh` puts the license files in `lib/vendor/lib`.
