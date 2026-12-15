#include <bits/stdc++.h>
using namespace std;
using U = uint32_t;
constexpr U N = (1u << 30) - 1, R = N / 11, S = R / 7;
U poly;
inline U step(U x) { return (x << 1) ^ ((0 - (x >> 29)) & poly); }
U mul(U x, U y) {
  U z = 0;
  while (y) {
    if (y & 1)
      z ^= x;
    x = step(x);
    y >>= 1;
  }
  return z;
}
U power(U x, U n) {
  U z = 1;
  while (n) {
    if (n & 1)
      z = mul(z, x);
    x = mul(x, x);
    n >>= 1;
  }
  return z;
}
U trace(U x) {
  U z = 0;
  for (int i = 0; i < 10; i++) {
    z ^= x;
    x = power(x, 8);
  }
  return z;
}
unsigned char A[2 * R + 128], B[2 * S + 128];
int main() {
  for (poly = N + 2;; poly += 2) {
    if (power(2, N) != 1)
      continue;
    bool ok = true;
    for (U p : {3, 7, 11, 31, 151, 331})
      if (power(2, N / p) == 1)
        ok = false;
    if (ok)
      break;
  }
  cout << "poly " << poly << " R " << R << endl;
  U table[3][1024] = {};
  for (int j = 0; j < 3; j++)
    for (int i = 0; i < 1024; i++)
      table[j][i] = trace(i << (10 * j));
  U x = 1;
  for (int j = 0; j < 11; j++)
    for (U i = 0; i < R; i++) {
      U z = table[0][x & 1023] ^ table[1][x >> 10 & 1023] ^ table[2][x >> 20];
      A[i] += z == 1;
      if (i < S)
        B[i] += z == 0;
      x = step(x);
    }
  assert(x == 1);
  copy(A, A + R, A + R);
  copy(B, B + S, B + S);
  for (auto [ar, n] : {pair{A, R}, pair{B, S}}) {
    int hist[34] = {};
    for (U i = 0; i < n; i++)
      hist[ar[i]]++;
    for (int j = 0; j < 34; j++)
      if (hist[j])
        cout << j << "=" << hist[j] << " ";
    cout << endl;
  }
  mt19937 rng(70111);
  long long total=0,pass=0;
  for(int t=0;t<100;t++){
    U u[3];u[0]=(rng()%32767)*(R/32767);
    for(int i=1;i<3;i++)u[i]=uint64_t(u[i-1])*32%R;
    struct Check{U i;int cap;};
    vector<Check> test[2][32];
    for(int mode=0;mode<2;mode++){
      auto ar=mode?A:B;U n=mode?R:S;
      for(U i=0;i<n;i+=R/32767){
        U j=uint64_t(i)*32%n;
        if(j<i||uint64_t(j)*32%n<i)continue;
        int z=0;for(U x:u)z+=ar[i+x%n];
        test[mode][z].push_back({i,(29+2*mode-z)/2});
      }
    }
    for(int k=0;k<30000;k++){
      U v[6];v[0]=rng()%R;
      for(int i=1;i<6;i++)v[i]=uint64_t(v[i-1])*32%R;
      total++;
      for(int lev=30;lev>=1;--lev)for(int mode=0;mode<2;mode++){
        auto ar=mode?A:B;U n=mode?R:S;
        U a=v[0]%n,b=v[1]%n,c=v[2]%n;
        for(auto [i,cap]:test[mode][lev])if(ar[a+i]+ar[b+i]+ar[c+i]>cap)goto fail;
      }
      pass++;
      for(int mode=0;mode<2;mode++){
        auto ar=mode?A:B;U n=mode?R:S;
        U a=v[0]%n,b=v[1]%n,c=v[2]%n,d=v[3]%n,e=v[4]%n,f=v[5]%n,g=u[0]%n,h=u[1]%n,j=u[2]%n;
        for(U i=0;i<n;i++)if(ar[a+i]+ar[b+i]+ar[c+i]+ar[d+i]+ar[e+i]+ar[f+i]+ar[g+i]+ar[h+i]+ar[j+i]>29+2*mode)goto fail;
      }
      cout<<"FOUND "<<total<<endl;for(auto z:u)cout<<z<<" ";for(auto z:v)cout<<z<<" ";cout<<endl;return 0;
      fail:;
      if(total%10000==0)cerr<<total<<" "<<pass<<endl;
    }
  }
  cout<<total<<" "<<pass<<endl;
}
