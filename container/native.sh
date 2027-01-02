#!/usr/bin/env bash
# Make the native libraries in lib/vendor/lib. `container/native.sh shim` makes only the shim again.
# The script downloads OCCT, Manifold, and FreeType as one compiled file, and compiles the shim. This takes about 2 minutes.
# If there is no file for this native.Dockerfile, it compiles all of them, which takes 6 to 30 minutes. COMPILE=1 always compiles.
set -euo pipefail
cd "$(dirname "$0")/.."
build() { docker build -q --target "$1" --output "$2" "${@:3}" -f container/native.Dockerfile lib; }
read -r sum file < container/native.sha256
source=(--build-arg KERNELS=downloaded --build-arg "FILE=$file" --build-arg "SUM=$sum")
if [ -n "${COMPILE:-}" ] || [[ $file != "native-$(container/native-key.sh)-"* ]] || ! build unpack type=cacheonly "${source[@]}"; then
    echo "Compiling OCCT, Manifold, and FreeType. This can take 30 minutes." >&2
    source=()
fi
for target in ${1:-kernels shim}; do build "$target" type=local,dest=lib/vendor ${source[@]+"${source[@]}"}; done
ls -l lib/vendor/lib
