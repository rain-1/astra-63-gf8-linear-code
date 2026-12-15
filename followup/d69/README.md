# A linear [100,11,69] code over GF(8) and an upper bound of 78

Run `bash reproduce.sh` with Python 3 and GNU C++17. The script checks
the upper certificate, regenerates the matrix, enumerates the weights,
computes the dual distribution and repeats the seeded search. The direct
verification alone needs only verify.cpp and matrix.txt.

    g++ -std=c++17 -O3 -march=native verify.cpp -o verify
    ./verify < matrix.txt

## Attainment

Each of 11 rows contains 100 field symbols. Digit b0+2b1+4b2 stands for
b0+b1 w+b2 w² where w³=w+1. The matrix acts on messages from the
right in the convention c=mG. As in the
[distance-68 construction](https://github.com/rain-1/astra-63-gf8-linear-code/tree/v1.0),
we use the field L with primitive element a satisfying
a^30+a^6+a^4+a+1=0. Put N=2^30−1, w=a^(3N/7), R=N/11 and z=a^R.
The generator checks the order of a using all prime factors of N.
For x in L and y in GF(8), concatenate the nine blocks

    (Tr(x a^s z^j)+y for j=0,...,10)

and append y. The trace sums the ten conjugates over GF(8).
The ordered exponents s are

    34474465 63597787 16334257
    48850069 44669440 58672636
    40837209 38983812 93363144

Each row here is an orbit under multiplication by 1024 modulo R.
This operation has order three because 1024³=2^30. Raising all symbols
to the 1024th power permutes these blocks up to rotations when the message
is transformed as well. This extra symmetry makes low weights occur in
groups. We sample three orbits together. For x=a^i and normalized y equal
to 0 or 1, a length-99 prefix can contain at most 30 or 31 zeros respectively.
The search first tests selected high-zero cases for early rejection, then
tests all exponents modulo R for y=1 and R/7 for y=0. The latter reduction
uses scaling by nonzero GF(8) symbols. The successful triple was trial 53,239
counted from one, with mt19937 seed 813147.

The direct verifier uses no block symmetry. It enumerates all 1,227,133,513
messages with first nonzero entry one. Every nonzero message has exactly
one such scalar representative. No representative maps to zero, proving
dimension 11. Exactly 1,056 give minimum weight 69, hence 7,392 nonzero
words attain it. In weights.txt the three numeric columns give weight,
representatives and words. Add a single word of weight zero. The
MacWilliams transform gives a dual [100,89,5] code with 231 words of
weight five.

Deleting the first j columns for j=1,2,3 reduces each weight by at most j.
Repeating the first column cannot decrease any weight. In all four cases
verify.cpp finds equality among original minimum words. Positive distance
on the enumerated messages preserves dimension.

## An exact Delsarte certificate

For length n=100 write K_j(t) for the coefficient of u^j in
(1+7u)^(100−t)(1−u)^t. Let

    f(t) = (79−t)(84−t)(85−t)(89−t)(90−t)(94−t)(95−t).

For integral t from 79 to 100, f(t) ≤ 0 by the three consecutive pairs
of roots. The script upper.py verifies by rational arithmetic at every
integer from 0 to 100 that f is a positive linear combination of K_0
through K_7 with coefficient c0=86604525/4096 at K_0.

For a linear code C of size M with weight counts A_t, the MacWilliams
identity gives sum_t A_t K_j(t) = M A_j(dual) ≥ 0. Thus if its distance
were at least 79, we would have

    M c0 ≤ sum_t A_t f(t) ≤ f(0) = 40346816958000.

This implies M ≤ 1,908,220,872, contradicting M=8^11=8,589,934,592.
Hence 69 ≤ d_8(100,11) ≤ 78. Distances 70 through 78 are unresolved here.

## Comparison

The [Grassl tables](https://www.codetables.de/BKLC/) read on 15 December
2026 listed lower bounds 65, 66, 67, 67, 68 for lengths 97 through 101
with dimension 11 over GF(8). This length-100 construction alone gives 66, 67, 68,
69, 69 respectively. The earlier public construction already gave 68
at length 100. These comparisons do not establish priority.
