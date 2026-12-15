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
  mt19937 rng(20261215);
  for (int t = 0; t < 200; t++) {
    U a[8] = {};
    for (int j = 1; j < 8; j++)
      a[j] = rng() % R;
    struct Check {
      unsigned char *ar;
      U i;
      int maxval;
    };
    vector<Check> tests[11];
    bool ok = true;
    for (auto [ar, n, limit] : {tuple{B, S, 31}, tuple{A, R, 32}}) {
      U b[8];
      for (int j = 0; j < 8; j++)
        b[j] = a[j] % n;
      for (U i = 0; i < n; i++) {
        int left = limit - ar[i] - ar[i + b[1]] - ar[i + b[2]] - ar[i + b[3]] -
                   ar[i + b[4]] - ar[i + b[5]] - ar[i + b[6]] - ar[i + b[7]];
        if (left < 0) {
          ok = false;
          break;
        }
        if (left < 11)
          tests[left].push_back({ar, i, left});
      }
      if (!ok)
        break;
    }
    if (!ok)
      continue;
    cerr << t << " " << tests[0].size() << " " << tests[1].size() << endl;
    for (int z = 0; z < 2000000; z++) {
      U r = rng() % R, h = r % S;
      bool valid = true;
      for (auto &v : tests) {
        for (auto e : v)
          if (e.ar[e.i + (e.ar == B ? h : r)] > e.maxval) {
            valid = false;
            break;
          }
        if (!valid)
          break;
      }
      if (valid) {
        cout << "FOUND " << t << " " << z << endl;
        for (auto x : a)
          cout << x << " ";
        cout << r << endl;
        return 0;
      }
    }
  }
}
