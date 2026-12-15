#!/bin/bash
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
python3 generator.py > "$tmp/matrix"
cmp "$tmp/matrix" matrix.txt
for src in verify hyper; do
  g++ -std=c++17 -O3 -march=native "$src.cpp" -o "$tmp/$src"
  "$tmp/$src" < matrix.txt > "$tmp/$src.out"
done
cmp "$tmp/verify.out" enumeration.txt
cmp "$tmp/hyper.out" hyper.log
python3 dual.py
python3 upper.py
python3 upper101.py
python3 upper10.py
if [[ ${1:-} == --search ]]; then
  g++ -std=c++17 -O3 -march=native search.cpp -o "$tmp/search"
  "$tmp/search" > "$tmp/search.log"
  cmp "$tmp/search.log" search.log
fi
echo "Checks passed"
