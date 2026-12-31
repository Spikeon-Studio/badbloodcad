#!/usr/bin/env bash
# Make the native libraries in lib/vendor/lib. The first run compiles OCCT, and takes about 6 minutes.
# `container/native.sh shim` makes only the shim again.
set -euo pipefail
cd "$(dirname "$0")/.."
for target in ${1:-kernels shim}; do
    docker build -q --target "$target" --output type=local,dest=lib/vendor -f container/native.Dockerfile lib
done
ls -l lib/vendor/lib
