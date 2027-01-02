#!/usr/bin/env bash
# Print the key of the compiled libraries: it changes if the steps that compile them change.
set -euo pipefail
sed '/^# `native.sh` makes the name/,$d' "$(dirname "$0")/native.Dockerfile" | sha256sum | cut -c1-12
