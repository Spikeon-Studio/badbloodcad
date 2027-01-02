This is not a release of badbloodcad. It holds the compiled libraries that `container/native.sh` downloads, so that nobody must compile them.

Each file has OCCT, Manifold, and FreeType as static libraries for Linux x86-64, with their headers and their licenses. `container/native.Dockerfile` compiles them on Ubuntu 24.04 from the source code of these projects, with no change:

- [OCCT](https://github.com/Open-Cascade-SAS/OCCT) `V8_0_1`: LGPL 2.1 with an exception
- [Manifold](https://github.com/elalish/manifold) `v3.5.5`: Apache 2.0
- [FreeType](https://github.com/freetype/freetype) `VER-2-14-3`: the FreeType license

The name of a file has the key of the steps that compile the libraries, and the start of its SHA-256 sum. Do not change or delete a file: each commit of badbloodcad refers to its file by the full sum in `container/native.sha256`. To compile the libraries on your computer, use `COMPILE=1 container/native.sh`.
