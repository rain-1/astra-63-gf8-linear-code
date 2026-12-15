"""Exact Delsarte certificate. No floating point or dependencies."""
from math import comb,prod
from fractions import Fraction
n=104
roots=(82,87,88,92,93,97,98)
def K(j,x):
    return sum((-1)**i * 7**(j-i)*comb(x,i)*comb(n-x,j-i) for i in range(j+1))
def f(x):
    return prod(r-x for r in roots)
# Orthogonality with respect to the binomial measure
coef=[Fraction(sum(7**x*comb(n,x)*f(x)*K(j,x) for x in range(n+1)),
               8**n*7**j*comb(n,j)) for j in range(len(roots)+1)]
assert all(c>0 for c in coef)
for x in range(n+1):
    assert sum(c*K(j,x) for j,c in enumerate(coef))==f(x)
    if x>=82: assert f(x)<=0
print('coefficients', *coef)
print('bound', f(0),coef[0],f(0)/coef[0],f(0)//coef[0],8**11)
assert f(0)<8**11*coef[0]
