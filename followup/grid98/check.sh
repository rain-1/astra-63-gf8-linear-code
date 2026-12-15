#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
python3 generate.py >"$tmp/matrix"
diff matrix98.txt "$tmp/matrix"
g++ -std=c++17 -O3 -march=native verify98.cpp -o "$tmp/check"
"$tmp/check" <matrix98.txt >"$tmp/weights"
diff weights98.txt "$tmp/weights"
tail -5 weights98.txt
python3 dual98.py
python3 exact.py
g++ -std=c++17 -O3 -march=native extension.cpp -o "$tmp/extend"
"$tmp/extend" <matrix98.txt >"$tmp/extension"
diff ext.log "$tmp/extension"
cat ext.log
