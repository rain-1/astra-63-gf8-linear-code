# A GF(8) [101,11,70] code and upper certificates

Run `bash reproduce.sh` with Python 3 and GNU C++17. Add `--search` to
replay the randomized search too. The proofs of the bounds use only the
matrix, direct enumeration and exact polynomial certificates.

## Construction and lower bounds

In matrix.txt a digit b0+2b1+4b2 denotes b0+b1 w+b2 w² with w³=w+1.
Multiply a row message on the right by this matrix. The generator uses
a primitive element a with a^30+a^6+a^4+a+1=0 and z=a^((2^30-1)/11).
For x in GF(2^30) and y in GF(8), concatenate nine blocks

    (Tr(x a^s z^j) + y for 0 <= j < 11)

and append y twice. The trace is relative to GF(8). The shifts in
generator.py form orbits of lengths three and six under multiplication
by 32 modulo (2^30-1)/11. The search samples such pairs. The first
successful trial was 2,658,242. A preliminary test checks exponents fixed
by multiplication by 32³, where both halves of the sextuple contribute
equally. Survivors undergo a full test.

verify.cpp uses only the digit matrix. It fixes the first nonzero symbol
of each message to one and visits all suffixes. This covers every nonzero
message up to multiplication by the seven nonzero scalars. The minimum
weight is 70, proving injectivity and distance. enumeration.txt lists
weight, representative count and nonzero codeword count. dual.py checks
the exact MacWilliams transform, including the seven weight-two dual
words expected from the equal final columns.

Repeating any column gives [102,11,>=70]. Setting y=0 and deleting both
final columns gives [99,10,>=70]. Puncturing once gives [98,10,>=69].
All coordinates occur in minimum words, so a single puncture of the
original code always gives distance 69.

## One-coordinate extension obstruction

hyper.cpp stores the 1,815 representative messages of weight 70.
A linear extension must be nonzero on every one to increase the distance.
For a candidate column (v,b), normalize the last nonzero entry of v to
one when possible. For a minimum message (u,y) with y nonzero, exclude
b=(u/y)·v in characteristic two. For y=0 and u·v=0 exclude every b.
When v=0 test just the nonzero scalar class. The program excludes all
1,227,133,513 classes. The zero column also fails. This only rules out
extensions of this generator and its equivalents.

## Upper bounds

For length 104 take f(t) to be the product of (r-t) for
r in {82,87,88,92,93,97,98}. The paired consecutive roots make f
nonpositive at every integer from 82 to 104. upper.py checks the full
expansion in q=8 Krawtchouk polynomials by rational arithmetic.
All coefficients are positive. For a linear code C of distance at
least 82, the MacWilliams identity gives

    |C| c0 <= |C| sum_j c_j A_j(C dual) = sum_{x in C} f(wt(x)) <= f(0).

The floor of f(0)/c0 is 4,941,436,935, below 8^11. Thus d <= 81.
Puncturing n-104 positions in any hypothetical code beating n-23
preserves dimension and gives distance at least 82, a contradiction.
This gives upper bounds 81 through 85 at lengths 104 through 108.

upper10.py repeats the proof at length 96 with roots
{76,81,82,86,87,91,92}. The cap is 981,369,815, below 8^10.
Consequently d <= n-21 for dimension 10 at lengths 96 through 100.
No certificate establishes optimality of the constructed codes.

For completeness upper101.py checks the previous dimension-11 ceiling
at length 101 by the same method. A cap of 1,563,303,154 at distance
80 gives d <= 79, hence d <= 80 and 81 at lengths 102 and 103.
