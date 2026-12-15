"""Exact rational certificates for linear GF(8) codes of dimension 11."""
from math import comb,prod,ceil
from fractions import Fraction
def certificate(n,roots):
    def f(t):return prod(r-t for r in roots)
    def K(j,t):
        return sum((-1)**i*7**(j-i)*comb(t,i)*comb(n-t,j-i) for i in range(j+1))
    c=[Fraction(sum(comb(n,t)*7**t*f(t)*K(j,t) for t in range(n+1)),
                8**n*7**j*comb(n,j)) for j in range(len(roots)+1)]
    assert min(c)>=0
    for t in range(n+1):
        assert f(t)==sum(v*K(j,t) for j,v in enumerate(c))
        if t>=roots[0]:assert f(t)<=0
    return f,c[0]
for n in range(97,101):
    d=n-21
    f,c=certificate(n,[d,d+5,d+6,d+10,d+11,d+15,d+16])
    assert f(0)<c*8**11
    print('length',n,'distance at most',d-1,'size cap at distance',d, f(0)//c)
for t,roots in enumerate([[79,84,85,89,90,93,94],[79,84,85,89,90,94,95],
                          [79,84,85,90,91,98],[79,84,85,90,91]]):
    f,c=certificate(100-t,roots)
    lower=(8**(11-t)*c-f(0))/(7*f(78))
    assert lower>0
    print('prescribed zeros',t,'projective weight-78 words at least',ceil(lower))
f,c=certificate(96,[78,83,84,89,90])
assert f(0)<8**8*c
# Hamming bound applied to the dual, including a collision count.
V=sum(7**i*comb(100,i) for i in range(5))
assert V>8**11
print('Dual distance between 5 and 8. If 8, at least',
      ceil(Fraction(V-8**11,35*7)),'projective words of weight 8')
