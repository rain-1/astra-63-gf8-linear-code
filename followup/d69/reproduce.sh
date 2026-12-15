#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
python3 upper.py
python3 generator.py >"$tmp/matrix"
diff -u matrix.txt "$tmp/matrix"
g++ -std=c++17 -O3 -march=native verify.cpp -o "$tmp/check"
"$tmp/check" <matrix.txt >"$tmp/weights"
diff -u weights.txt "$tmp/weights"
tail -5 weights.txt
python3 dual.py
g++ -O3 -march=native -std=c++17 triples.cpp -o "$tmp/search"
"$tmp/search" 2>"$tmp/progress" | sed 's/ *$//' >"$tmp/log"
diff -u search.log "$tmp/log"
tail -2 "$tmp/log"
