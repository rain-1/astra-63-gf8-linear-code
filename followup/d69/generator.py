"""Generate a GF(8) matrix using a relative trace from GF(2^30)."""
N=2**30-1
def mul(x,y):
    a=0
    while y:
        if y&1:a^=x
        x<<=1
        if x>>30:x^=0x40000053
        y>>=1
    return a
def power(n):
    if n==0:return 1
    t=power(n//2)
    return mul(mul(t,t),2 if n%2 else 1)
assert power(N)==1 and all(power(N//p)!=1 for p in [3,7,11,31,151,331])
w=power(N//7)
if mul(w,mul(w,w))!=w^1:w=mul(w,mul(w,w))
assert mul(w,mul(w,w))==w^1
digits={1*(i&1)^mul(w,(i>>1)&1)^mul(mul(w,w),i>>2):i for i in range(8)}
def trace(n):
    z=0
    for j in range(10):z^=power(n*8**j%N)
    return digits[z]
shifts=[34474465,63597787,16334257,48850069,44669440,58672636,40837209,38983812,93363144]
for i in range(10):
    print(''.join(str(trace(i+s+j*(N//11))) for s in shifts for j in range(11))+'0')
print('1'*100)
