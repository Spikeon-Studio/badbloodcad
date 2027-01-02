# shellcheck shell=bash
# `run.sh` runs this in the container before a command with a store. A store that nobody used for 14 days goes,
# and a store of more than 4 GB starts again.
mkdir -p "$BLOOD_DB" && touch "$BLOOD_DB"
find "${BLOOD_DB%/*}" -maxdepth 1 -name 'store-*' -mtime +14 -exec rm -rf {} +
store_mb="$(du -sm "$BLOOD_DB" | cut -f1)"
[ "$store_mb" -le "${STORE_LIMIT_MB:-4000}" ] || rm -rf "$BLOOD_DB"
if [ -n "$(ls -A "$BLOOD_DB" 2>/dev/null)" ]; then
    echo "store: found $store_mb MB of compiled code from an earlier run" >&2
else
    echo "store: empty, so this run compiles all the code" >&2
fi
