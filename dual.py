"""Exact MacWilliams transform of the verified weight distribution."""
from math import comb
from pathlib import Path

A = {0: 1}
for line in Path("weights.txt").read_text().splitlines():
    if line[0].isdigit():
        w, representatives, count = map(int, line.split())
        assert w not in A and count == 7 * representatives > 0
        A[w] = count
assert sum(A.values()) == 8**11
B = []
for j in range(101):
    numerator = sum(count * sum(
        (-1)**i * 7**(j-i) * comb(w, i) * comb(100-w, j-i)
        for i in range(j+1)) for w, count in A.items())
    value, remainder = divmod(numerator, 8**11)
    assert not remainder and value >= 0
    B.append(value)
assert sum(B) == 8**89 and B[:6] == [1, 0, 0, 0, 0, 77]
print("Dual weight counts through weight 6", B[:7])
