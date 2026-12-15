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
  // Each group is a Frobenius orbit under the 1024th-power map
  mt19937 rng(813147);
  auto orbit = [](U a) {
    return array<U, 3>{a, U(uint64_t(a) * 1024 % R),
                       U(uint64_t(a) * 1048576 % R)};
  };
  struct Test {
    U i;
    int cap;
  };
  long long tested = 0;
  for (int t = 0; t < 120; t++) {
    auto u = orbit(rng() % R);
    vector<Test> tests[2][32];
    for (int mode = 0; mode < 2; mode++) {
      auto ar = mode ? A : B;
      U n = mode ? R : S;
      U a = u[0] % n, b = u[1] % n, c = u[2] % n;
      for (U i = 0; i < n; i++) {
        U j = uint64_t(i) * 1024 % n;
        if (i > j || i > uint64_t(j) * 1024 % n)
          continue;
        int z = ar[a + i] + ar[b + i] + ar[c + i];
        if (z >= 7 || i == j)
          tests[mode][i == j ? 31 : z].push_back({i, 30 + mode - z});
      }
    }
    for (int k = 0; k < 50000; k++) {
      auto v = orbit(rng() % R), w = orbit(rng() % R);
      tested++;
      for (int lev = 31; lev >= 7; --lev)
        for (int mode = 0; mode < 2; mode++) {
          auto ar = mode ? A : B;
          U n = mode ? R : S;
          U a = v[0] % n, b = v[1] % n, c = v[2] % n, d = w[0] % n,
            e = w[1] % n, f = w[2] % n;
          for (auto [i, cap] : tests[mode][lev]) {
            if (ar[a + i] + ar[b + i] + ar[c + i] + ar[d + i] + ar[e + i] +
                    ar[f + i] >
                cap)
              goto fail;
          }
        }
      for (int mode = 0; mode < 2; mode++) {
        auto ar = mode ? A : B;
        U n = mode ? R : S;
        U a = v[0] % n, b = v[1] % n, c = v[2] % n, d = w[0] % n, e = w[1] % n,
          f = w[2] % n, g = u[0] % n, h = u[1] % n, j = u[2] % n;
        for (U i = 0; i < n; i++)
          if (ar[a + i] + ar[b + i] + ar[c + i] + ar[d + i] + ar[e + i] +
                  ar[f + i] + ar[g + i] + ar[h + i] + ar[j + i] >
              30 + mode)
            goto fail;
      }
      cout << "FOUND " << tested << endl;
      {
        int j = 0;
        for (auto row : {u, v, w})
          for (auto z : row)
            cout << (j++ ? " " : "") << z;
        cout << endl;
        return 0;
      }
    fail:;
      if (tested % 1000 == 0)
        cerr << tested << endl;
    }
  }
}
