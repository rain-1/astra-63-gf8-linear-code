# Three linear codes of dimension 11 over GF(8)

[Research note (PDF)](paper.pdf) · [Typst source](paper.typ) · [Verification script](check.sh)

| Length | Distance | Minimum words | Generator | Full weight counts |
|---:|---:|---:|---|---|
|98|68|18,179|[grid](grid98/matrix98.txt)|[counts](grid98/weights98.txt)|
|100|69|7,392|[trace](d69/matrix.txt)|[counts](d69/weights.txt)|
|101|70|12,705|[trace](d70/matrix.txt)|[counts](d70/enumeration.txt)|

Run `bash check.sh` on Linux with Python 3.8+, GNU C++17 and sha256sum.
Include `--search` to replay the longer length-101 search too. The distance
checks use no search assumptions. Each distribution lists weight, projective
message count and codeword count. Add one zero word. The remaining output
lines describe checks. Build the note with `typst compile paper.typ`.

The upper certificates are in [exact.py](grid98/exact.py), [upper101.py](d70/upper101.py)
and [upper.py](d70/upper.py). The extension tests at lengths 98 and 101
apply only to the given codes. The table comparison uses
[Grassl's tables](https://www.codetables.de/BKLC/) consulted on 15 December 2026.
Priority and optimality remain open.
