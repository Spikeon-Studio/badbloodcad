#!/usr/bin/env bash
# Run a command in the development container. The command gets this folder at /w and has no network.
# The script makes the image if there is no image for this Dockerfile. IMAGE selects a different image.
# NET=1 gives the command the network, for `blood pkg lock`.
# STORE=NAME keeps the compiled code for the next checkout folder. Without it, a new folder compiles all the code again.
set -euo pipefail
cd "$(dirname "$0")/.."
image="${IMAGE:-badbloodcad:$(sha256sum container/Dockerfile | cut -c1-16)}"
docker image inspect "$image" >/dev/null 2>&1 || docker build -q -t "$image" container >&2
options=(--network none); [ -n "${NET:-}" ] && options=()
command="$*"
if [ -n "${STORE:-}" ]; then
    options+=(-e "BLOOD_DB=/cache/store-$STORE-${image##*:}")
    command="$(cat container/limit-stores.sh)"$'\n'"$command"
fi
cpus="$(nproc)"; if [ "$cpus" -gt 12 ]; then cpus=12; fi
exec docker run --rm ${options[@]+"${options[@]}"} --cpus "$cpus" --memory 12g --user "$(id -u):$(id -g)" -e HOME=/cache -e BLOOD_CC=/usr/bin/clang \
    -v badbloodcad-cache:/cache -v "$PWD:/w" -w /w "$image" bash -c "$command"
