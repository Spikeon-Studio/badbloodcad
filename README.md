# badbloodcad

badbloodcad is a computer-aided design (CAD) library for the [Blood](https://github.com/anomalyco/blood) language. You write a part as a function, and the library makes the solid and its files. It makes exact solids with OpenCascade (OCCT) and mesh solids with Manifold.

Status: work in progress. There is no release, and the functions can change.

The library has these functions:

- **Solids:** `cube`, `cylinder`, `conic`, `sphere`, `threads`, `hull`, `loft`, `sweep`, and solids from flat shapes
- **Flat shapes:** `square`, `circle`, `polygons`, `offset`, and `text`
- **Edges and faces:** `fillet`, `chamfer`, `round_top`, `draft`, and `edges` and `faces` to select them
- **Changes:** the booleans, moves, `warp`, `smooth`, `level_set`, and the Minkowski functions
- **Files:** STL, STEP, 3MF, DXF, SVG, PNG pictures, and G-code

The [documentation](docs/README.md) has one page for each function, with its parameters, its errors, and an example.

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
- `Kernel.Mesh` makes the first shapes with Manifold. It can not write a STEP file. It is faster than `Kernel.Exact`.

A function that uses a file takes its bytes and not its path, so a part can not read the disk. Examples are `read_step`, `load_stl`, `dxf`, `svg_polygons`, and `text`, which takes the bytes of a font.

## Set up

You need Docker. The scripts install nothing on your computer. `container/run.sh` runs a command in the development image. It makes the image at the first command, and again when `container/Dockerfile` changes.

Make the native libraries. The script downloads OCCT, Manifold, and FreeType as one compiled file of 30 MB, and compiles the shim. This takes about 2 minutes:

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

If you change how `container/native.Dockerfile` compiles OCCT, Manifold, or FreeType, the script compiles them on your computer. This takes about 6 minutes on a computer with 32 processors, and about 30 minutes on a computer with 4. Then publish the new file, and commit `container/native.sha256`:

```bash
container/publish.sh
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

GitHub runs these checks, the memory checker, and the check of the documentation on each pull request and on `main`. See `.github/workflows/checks.yml`.

The checks run on self-hosted runners. `STORE=<name>` keeps the compiled code in the Docker volume `badbloodcad-cache`. Thus a new checkout folder compiles only the code that changed. The log line `store:` shows if the store already had compiled code. All the tests run each time, for two reasons:

- Blood does not keep the result of a test that calls native code.
- Blood keeps no results for a package that links a system library, such as `stdc++`.

Run the tests with the memory checker:

```bash
container/run.sh 'blood test badbloodcad --all-reaching --asan'
```

Claude also compares each pull request with the rules in `.github/review/rules.md` and comments on each break of a rule. See `.github/workflows/rule-review.yml`. The text of the pull request must have these sections:

- `## Request`: the words of the person who asked for the change, and the number of the issue.
- `## Removed`: one line for each function, test, or assertion that you delete, and for each test that you skip. Put the name in backticks and tell why.

If you use Claude Code, the skill `rule-review` does the same review before a push, and a hook stops a push without it.

If you change a public function, also change its page in `docs`. This command finds a page that does not agree with the source, and a link that goes to nothing:

```bash
python3 tools/docs.py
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
| `docs` | One page for each function |
| `tools` | The check of the documentation, the rule review, and the search for code that the tests do not examine |
| `container` | The development image and the native libraries |

## License

badbloodcad has the MIT license. OCCT has the LGPL 2.1 license with an exception. Manifold has the Apache 2.0 license, and FreeType has the FreeType license. `container/native.sh` puts the license files in `lib/vendor/lib`.
