# Linear codes over GF(8) of dimension 11

**[Read the latest paper](followup/paper.pdf)** · [Matrices, proofs and checks](followup/)

Version 2 gives [98,11,68], [100,11,69] and [101,11,70] codes and
upper bounds at nearby lengths. The length-100 distance improves by one
over the original release below. Run `bash followup/check.sh` to verify v2.

---

## Original release · A linear [100,11,68] code over GF(8)

[Read the preprint (PDF)](paper.pdf) · [LaTeX source](paper.tex) · [Generator matrix](matrix.txt) · [Reproduce the computations](reproduce.sh)

15 December 2026

The generator in matrix.txt gives minimum distance 68, improving the
[Grassl table entry](https://www.codetables.de/BKLC/BKLC.php?q=8&n=100&k=11)
retrieved on this date (67 to 79). This construction raises the lower
bound to 68. Optimality and priority remain unconfirmed.

## Independent verification

Read each digit as a polynomial in w using its three binary digits, constant
term first, with w³ = w+1. Thus 2 represents w, 3 represents 1+w and
4 represents w². Addition is XOR. The 11 lines are the rows of G.
Encode a row vector m by mG.

    g++ -std=c++17 -O3 -march=native verify.cpp -o check
    ./check < matrix.txt

The verifier normalizes the first nonzero message symbol to 1. Each
representative accounts for seven messages of equal output weight. The
program precomputes scalar multiples of rows, storing the three bit planes
of each word in pairs of 64-bit integers. OR across planes followed by
population counts gives the Hamming weight. It uses no cyclic symmetry or
extension-field arithmetic.

All (8^11−1)/7 = 1,227,133,513 representatives give positive weight,
proving injectivity and dimension 11. The minimum is 68, attained by
242 representatives and hence 1,694 words. The file weights.txt lists
weight, representatives and nonzero codewords. Add one zero word for the
full distribution. The verifier also checks the first moment, since each
nonzero column contributes 8^10 to the sum of representative weights.

## Construction

Let a denote X modulo X^30+X^6+X^4+X+1 over GF(2). The generator script
checks order N=2^30−1 by testing all prime divisors. Consequently the
quotient is a field and a is primitive. Set z=a^(N/11). Write Tr for the
relative trace to GF(8), the sum of the ten successive eighth powers
starting with the argument itself. For x in GF(8^10) and y in GF(8),
take the nine length-11 blocks

    (Tr(x a^s z^j) + y) for j = 0,...,10

in the following order of s, then append y.

    0 52789217 69803384 13349520 90373341 38623480 71946532 73615417 26242152

The first ten rows use x = 1,a,...,a^9 and y = 0. The last uses x=0,
y=1. Multiplying x by z rotates each block simultaneously. The extra
coordinate carries the common additive constant.

## Search and reproduction

Run **bash reproduce.sh** using GNU C++17, Bash and Python 3 to check the
matrix, rebuild it from the trace formula and repeat the seeded search.
The search needs about 225 MB for its two duplicated lookup tables.

For x nonzero, write x=a^i. With y normalized to 1, the block zero
count is a lookup at i+s modulo N/11. With y=0 the zero count is also
invariant under multiplication by nonzero GF(8) scalars, so the period
divides N/77. These cases allow at most 32 and 31 block zeros respectively
because of the appended coordinate. The only remaining nonzero messages
have x=0 and give full weight.

The search fixes eight shifts and records the remaining zero allowance for
each exponent. Allowances of at least 11 are automatic. Testing the
tightest constraints first makes it cheap to reject a proposed ninth
shift. The fixed seed gave the reported code at zero-based trial 133635
of the first prefix. The direct verifier independently checks the result.

## Context

A related approach using blockwise constants and Construction X is described
by [Cochinescu](https://arxiv.org/abs/2611.14433). The parameters here differ
from the codes listed in that paper. A literature search and checks of
[the accompanying repository](https://github.com/cochinescu/linear-code-records)
and [another generator collection](https://github.com/Yucong1234/Generator_matrix_of_new_linear_codes)
did not identify an earlier match. These checks are incomplete. In particular,
Chen's quasi-twisted database was unreachable during this search.

## Paper and dual code

The [preprint](paper.pdf) gives the trace construction, dimension proof,
search method, full weight distribution and dual parameters. Run
`python3 dual.py` for the exact MacWilliams transform. The dual is a
[100,89,5] code with 77 words of weight five. Build the paper by running
`pdflatex paper.tex` twice with TeX Live including newtx and inconsolata.

This is a public research preprint. It has not undergone peer review.
OpenAI Codex assisted with the construction, verification software and writing.
