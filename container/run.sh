#!/usr/bin/env bash
# Run a command in the development container. The command gets this folder at /w and has no network.
# NET=1 gives it the network, for `blood pkg lock`. IMAGE selects a different image.
set -euo pipefail
cd "$(dirname "$0")/.."
net=(--network none); [ -n "${NET:-}" ] && net=()
cpus="$(nproc)"; if [ "$cpus" -gt 12 ]; then cpus=12; fi
exec docker run --rm "${net[@]}" --cpus "$cpus" --memory 12g --user "$(id -u):$(id -g)" -e HOME=/cache -e BLOOD_CC=/usr/bin/clang \
    -v badbloodcad-cache:/cache -v "$PWD:/w" -w /w "${IMAGE:-badbloodcad:dev}" bash -c "$*"
