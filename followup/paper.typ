#set document(title: "Three linear codes of dimension 11 over GF(8)")
#let teal = rgb("#006b67")
#set page(paper: "a4", margin: 24mm, header: text(fill: teal, size: 9pt)[RAIN-1   /   CODING THEORY #h(1fr) RESEARCH NOTE   •   15 DECEMBER 2026], footer: context [#text(size:9pt)[astra-63-gf8-linear-code   /   v2.0] #h(1fr) #counter(page).display()])
#set text(font: "Noto Serif", size: 10.5pt, fill: rgb("#182d43"))
#set par(leading: 0.63em)
#show heading: set text(font: "Noto Sans", fill: teal)
#show link: set text(fill: teal)
#let repo = "https://github.com/rain-1/astra-63-gf8-linear-code"
#text(size: 21pt, weight:"bold")[Three linear codes of dimension 11 over GF(8)]
#line(length:100%,stroke:1pt+teal)
We construct linear codes with parameters $[98,11,68]$, $[100,11,69]$ and $[101,11,70]$. The second improves the distance in our #link(repo + "/tree/v1.0")[earlier note] by one. We give explicit generators, exhaustive distance checks and rational upper certificates. We leave the optimal distances open.

= Bounds on the optimal distance
Let $d_8(n,11)$ be the largest minimum Hamming distance among linear codes of length $n$ and dimension 11 over GF(8). The middle column records #link("https://www.codetables.de/BKLC/")[M. Grassl’s tables] consulted on 15 December 2026. The last column incorporates our results, retaining the tabulated lower bounds from length 103 onwards. This comparison does not establish priority.
#align(center)[
#table(columns:(28mm,43mm,43mm),align:center,stroke:none,inset:4pt,fill:(_,y)=>if calc.even(y){rgb("#edf5f5")},
[*Length*],[*Table interval*],[*Combined interval*],
[97],[65–76],[67–75],
[98],[66–77],[68–76],
[99],[67–78],[68–77],
[100],[67–79],[69–78],
[101],[68–79],[70–79],
[102],[69–80],[70–80],
[103],[70–81],[70–81],
[104],[71–82],[71–81],
[105],[72–83],[72–82],
[106],[72–84],[72–83],
[107],[73–85],[73–84],
[108],[74–86],[74–85])]
Deleting a coordinate reduces distance by at most one and preserves dimension here. Apply this to lengths 98 and 100 to obtain lengths 97 and 99. Repeating a column of the length-101 matrix gives the lower bound at 102.

= Reading the generators
Use $F = "GF"(8)$ with $w^3=w+1$. A digit $b_0+2b_1+4b_2$ denotes $b_0+b_1 w+b_2 w^2$. Each of the eleven rows of a supplied matrix is a string of these digits. The code consists of the products $m G$ for row messages $m in F^11$.
#pagebreak()
= Two evaluation grids
For each of the following triples $(x,y,c)$ make one row of length 98.
#align(center)[`000 110 160 010 060 212 265 433 444 531 546`]
Its entries are $w^(x i+y j+c t)$, indexed lexicographically by $(t,i,j)$ with $t in {0,1}$ and $0 <= i,j <= 6$. The first grid already has independent rows. A polynomial of degree at most six in each variable vanishing on every pair of nonzero field elements vanishes identically by univariate interpolation twice.

= Two trace constructions
Let $L="GF"(2^30)$, with $a$ the residue of $X$ modulo $X^30+X^6+X^4+X+1$. The generators check $a^N=1$ and $a^(N/p) != 1$ for every prime divisor $p$ of $N=2^30-1$, proving that the quotient is a field and $a$ generates its multiplicative group. Set $z=a^(N/11)$ and identify $w$ with the root of $w^3=w+1$ selected by the generator from $a^(N/7)$ and $a^(3N/7)$.
For $x in L$, $y in F$, concatenate nine blocks, one per shift $s$,
$ ( "Tr"_(L/F)(x a^s z^j) + y )_(j=0)^10 . $
Append one copy of $y$ for length 100 and two for length 101. Here the trace sums ten successive conjugates under eighth powering. Taking $x=1,a,...,a^9$ with $y=0$, then $x=0,y=1$, gives the generator rows.
#block(fill:rgb("#edf5f5"),inset:10pt,width:100%)[
*Length 100* #h(1fr) Three triples
```
34474465 63597787 16334257
48850069 44669440 58672636
40837209 38983812 93363144
```
*Length 101* #h(1fr) One triple and one sextuple
```
71007444 27141669 87630264
31475562 31089054 18720798 13388178 37970124 43689252
```]
The shifts form orbits modulo $N/11$ under multiplication by 1024 and 32 respectively. Adding $N/11$ merely rotates a block. These symmetries guided the searches. The distance checks use the matrices alone.

#pagebreak()
= Exhaustive verification
Every nonzero message has a unique scalar multiple whose first nonzero entry is one. Each representative contributes seven equal weights. For each matrix we enumerate all $(8^11-1)/7 = 1,227,133,513$ representatives. The first positive weights and their multiplicities are
#align(center)[#table(columns:4,stroke:none,inset:6pt,fill:(_,y)=>if calc.even(y){rgb("#edf5f5")},
[*Length*],[*Minimum*],[*Representatives*],[*Words*],
[98],[68],[2,597],[18,179],
[100],[69],[1,056],[7,392],
[101],[70],[1,815],[12,705])]
No representative maps to zero, proving dimension 11 in each case. The verifiers form each word by adding precomputed multiples of generator rows. They count nonzero positions by combining the three binary planes of the result. The scripts also check the dual distributions by the MacWilliams identity.

= Upper certificates
Write $K_j(t)$ for the coefficient of $u^j$ in $(1+7u)^(n-t)(1-u)^t$. For each row below form $f(t)= product_(r in R)(r-t) = sum_(j=0)^7 c_j K_j(t)$. The scripts verify this equality at all integer weights and check $c_j>0$ by rational arithmetic.
#align(center)[#table(columns:3,stroke:none,inset:5pt,fill:(_,y)=>if calc.even(y){rgb("#edf5f5")},
[*Length*],[*Roots* $R$],[*Size cap* $floor(f(0)/c_0)$],
[97],[76, 81, 82, 86, 87, 91, 92],[5,436,778,888],
[101],[80, 85, 86, 90, 91, 95, 96],[1,563,303,154],
[104],[82, 87, 88, 92, 93, 97, 98],[4,941,436,935])]
Above the smallest root the three consecutive pairs give nonnegative factors in pairs, so $f(t)<=0$ at all integer weights at or above that root. For a linear code $C$ of such distance, with dual weight counts $B_j$, the MacWilliams identity gives
$ |C| c_0 <= |C| sum_j c_j B_j = sum_(x in C) f("wt"(x)) <= f(0). $
Each cap is below $8^11$. Thus the respective distances are at most 75, 79 and 81. Puncturing back to the nearest preceding certified length proves all intervening upper bounds and those through 108.

#link(repo + "/tree/v2.0/followup")[Replication files and full distributions] #h(1fr) #link("https://www.codetables.de/BKLC/BKLC.php?q=8&n=101&k=11")[Table example, length 101]
