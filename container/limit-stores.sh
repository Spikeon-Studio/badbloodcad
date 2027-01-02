# shellcheck shell=bash
# `run.sh` runs this in the container before a command with a store. A store that nobody used for 14 days goes,
# and a store of more than 4 GB starts again.
mkdir -p "$BLOOD_DB" && touch "$BLOOD_DB"
find "${BLOOD_DB%/*}" -maxdepth 1 -name 'store-*' -mtime +14 -exec rm -rf {} +
[ "$(du -sm "$BLOOD_DB" | cut -f1)" -le "${STORE_LIMIT_MB:-4000}" ] || rm -rf "$BLOOD_DB"
