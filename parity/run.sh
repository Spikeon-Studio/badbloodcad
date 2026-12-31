#!/usr/bin/env bash
# Compare badbloodcad with badcad for Python. PYTHON is a Python with the packages of badcad. BADCAD and GRIMOIRE are the
# folders of the two repositories.
# 1. Python writes its numbers to parity/python.json, and the Blood tests compare the shapes with them.
# 2. Blood writes STL, STEP, and 3MF files, and Python reads them and compares the surfaces.
set -euo pipefail
cd "$(dirname "$0")/.."
python=${PYTHON:-python3}
export PYTHONPATH="${BADCAD:?set BADCAD to the badcad repository}:${GRIMOIRE:?set GRIMOIRE to the part-grimoire repository}/src"
rm -rf out/exact out/mesh; mkdir -p out/exact out/mesh
files() {
    container/run.sh "./out/parity out/$1 $1" >"out/$1.log" 2>&1 && "$python" parity/compare.py "$1" "out/$1" >"out/$1.txt" 2>&1
}
"$python" parity/reference.py & numbers=$!
container/run.sh 'blood build parity.main -o out/parity --release'
files exact & exact=$!
files mesh & mesh=$!
rc=0
wait $numbers || rc=1
container/run.sh 'blood test parity' || rc=1
wait $exact || rc=1
wait $mesh || rc=1
cat out/exact.log out/mesh.log out/exact.txt out/mesh.txt
exit $rc
