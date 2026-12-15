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
int punctured[4] = {98, 98, 98, 98};
int repeated = 101;
int msg[11], minimal[2597][11], num;
unsigned char dots[2597][2][32768];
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
    if (d == 68) {
      if (num >= 2597)
        exit(2);
      for (int k = 0; k < 11; k++)
        minimal[num][k] = msg[k];
      num++;
    }
  } else {
    for (int a = 0; a < 8; a++) {
      Word t;
      for (int j = 0; j < 6; j++)
        t.b[j] = w.b[j] ^ row[i][a].b[j];
      msg[i] = a;
      walk<i + 1>(t);
    }
  }
}
template <int i> void start() {
  if constexpr (i < 11) {
    msg[i] = 1;
    walk<i + 1>(row[i][1]);
    msg[i] = 0;
    start<i + 1>();
  }
}
int main() {
  string s;
  for (int i = 0; i < 11; i++) {
    if (!(cin >> s) || s.size() != 98)
      return 2;
    for (int j = 0; j < 98; j++) {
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
  if (num != 2597)
    return 2;
  for (int i = 0; i < num; i++) {
    int factor = 1;
    if (minimal[i][10])
      while (mul(minimal[i][10], factor) != 1)
        factor++;
    for (int h = 0; h < 2; h++)
      for (int j = 0; j < 5; j++) {
        int a = mul(factor, minimal[i][5 * h + j]);
        for (int v = 1; v < 8; v++)
          for (int u = 0; u < (1 << (3 * j)); u++)
            dots[i][h][(v << (3 * j)) | u] = dots[i][h][u] ^ mul(v, a);
      }
  }
  // The first ten entries of the functional are either all zero,
  // or scaled so the last nonzero digit is one.
  U excluded = 0;
  for (int j = -1; j < 10; j++) {
    int base = j < 0 ? 0 : 1 << (3 * j);
    for (int t = base; t < (j < 0 ? 1 : 2 * base); t++) {
      int rejected = t ? 0 : 1;
      for (int i = 0; i < num && rejected != 255; i++) {
        int z = dots[i][0][t & 32767] ^ dots[i][1][t >> 15];
        if (minimal[i][10])
          rejected |= 1 << z;
        else if (!z)
          rejected = 255;
      }
      if (rejected != 255) {
        cout << "survivor " << t << " " << rejected << endl;
        return 1;
      }
      excluded += t ? 8 : 1;
    }
  }
  cout << "excluded " << excluded << " projective linear functionals" << endl;
  return excluded != 1227133513;
}
