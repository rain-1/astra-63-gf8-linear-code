// Direct GF(8) enumeration up to nonzero scalar. No orbit assumptions.
#include <cstdint>
#include <iostream>
#include <string>
using namespace std;
using U = uint64_t;
struct Word {
  U b[6];
};
Word row[11][8];
uint64_t hist[101];
int punctured[4] = {100, 100, 100, 100};
int repeated = 101;
int mul(int a, int b) {
  int z = 0;
  for (; b; b >>= 1) {
    if (b & 1)
      z ^= a;
    a <<= 1;
    if (a & 8)
      a ^= 11;
  }
  return z;
}
template <int i> void walk(Word w) {
  if constexpr (i == 11) {
    int d = __builtin_popcountll(w.b[0] | w.b[1] | w.b[2]) +
            __builtin_popcountll(w.b[3] | w.b[4] | w.b[5]);
    hist[d]++;
    if (d == 69) {
      U support = w.b[0] | w.b[1] | w.b[2];
      for (int j = 1; j <= 3; j++)
        punctured[j] =
            min(punctured[j],
                d - __builtin_popcountll(support & ((1ULL << j) - 1)));
      repeated = min(repeated, d + int(support & 1));
    }
  } else {
    for (int a = 0; a < 8; a++) {
      Word t;
      for (int j = 0; j < 6; j++)
        t.b[j] = w.b[j] ^ row[i][a].b[j];
      walk<i + 1>(t);
    }
  }
}
template <int i> void start() {
  if constexpr (i < 11) {
    walk<i + 1>(row[i][1]);
    start<i + 1>();
  }
}
int main() {
  string s;
  for (int i = 0; i < 11; i++) {
    if (!(cin >> s) || s.size() != 100)
      return 2;
    for (int j = 0; j < 100; j++) {
      if (s[j] < '0' || s[j] > '7')
        return 2;
      for (int a = 1; a < 8; a++) {
        int z = mul(a, s[j] - '0');
        for (int k = 0; k < 3; k++)
          if (z >> k & 1)
            row[i][a].b[3 * (j / 64) + k] |= U(1) << (j % 64);
      }
    }
  }
  if (cin >> s)
    return 2;
  start<0>();
  U n = 0, sum = 0;
  int d = 101;
  for (int i = 0; i <= 100; i++)
    if (hist[i]) {
      n += hist[i];
      sum += i * hist[i];
      d = min(d, i);
      cout << i << " " << hist[i] << " " << 7 * hist[i] << "\n";
    }
  cout << "projective messages " << n << " minimum " << d << "\n";
  for (int i = 1; i <= 3; i++) {
    if (punctured[i] != 69 - i)
      return 3;
    cout << "Delete first " << i << " columns: minimum " << punctured[i]
         << "\n";
  }
  if (repeated != 69)
    return 4;
  cout << "Repeat first column: minimum " << repeated << "\n";
  return !(n == ((U(1) << 33) - 1) / 7 && sum == 100 * (U(1) << 30) && d == 69);
}
