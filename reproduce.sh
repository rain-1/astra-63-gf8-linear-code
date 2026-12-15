#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
g++ -O3 -march=native -std=c++17 verify.cpp -o "$tmp/check"
"$tmp/check" <matrix.txt >"$tmp/weights"
diff -u weights.txt "$tmp/weights"
python3 dual.py
tail -1 "$tmp/weights"
python3 generator.py >"$tmp/matrix"
diff -u matrix.txt "$tmp/matrix"
g++ -O3 -march=native -std=c++17 eleven.cpp -o "$tmp/search"
"$tmp/search" >"$tmp/search.log"
diff -u log11 "$tmp/search.log"
tail -2 "$tmp/search.log"
