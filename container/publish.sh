#!/usr/bin/env bash
# Publish the compiled OCCT, Manifold, and FreeType in the GitHub release `native`, and write container/native.sha256.
# Run this after a change to the first part of native.Dockerfile, then commit native.sha256. It needs `gh` and write access.
# PACK=DIR only makes the file in DIR.
set -euo pipefail
cd "$(dirname "$0")/.."
repo=Spikeon-Studio/badbloodcad
work="$(mktemp -d)"; trap 'command rm -rf "$work"' EXIT
docker build -q --target compiled --output "type=local,dest=$work/out" -f container/native.Dockerfile lib
# equal libraries always give an equal file
tar -C "$work/out" --sort=name --mtime=@0 --owner=0 --group=0 --numeric-owner -cf "$work/native.tar" .
xz -T0 -9 --block-size=24MiB "$work/native.tar"
sum="$(sha256sum "$work/native.tar.xz" | cut -d' ' -f1)"
file="native-$(container/native-key.sh)-${sum:0:8}.tar.xz"
mv -f "$work/native.tar.xz" "${PACK:-$work}/$file"
if [ -z "${PACK:-}" ]; then
    gh release view native --repo "$repo" >/dev/null 2>&1 ||
        gh release create native --repo "$repo" --latest=false --title "Native libraries" --notes-file container/native.md
    gh release upload native "$work/$file" --repo "$repo"
fi
printf '%s %s\n' "$sum" "$file" | tee container/native.sha256
