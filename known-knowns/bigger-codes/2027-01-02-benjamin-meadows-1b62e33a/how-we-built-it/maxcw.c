/* Count weight-w words of length n (n <= 30) at distance >= d (d = 4 or 6) from every word of a code.
   usage: maxcw CODE n d w ; code file: 0/1 rows, '#' lines ignored, character i = bit (n-1-i). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
int main(int argc, char **argv) {
  if (argc != 5) { fprintf(stderr, "usage\n"); return 2; }
  int n = atoi(argv[2]), d = atoi(argv[3]), w = atoi(argv[4]);
  if (n > 30 || (d != 4 && d != 6)) { fprintf(stderr, "unsupported\n"); return 2; }
  uint64_t N = 1ULL << n;
  uint8_t *mark = calloc(N / 8, 1), *in = calloc(N / 8, 1);
  FILE *f = fopen(argv[1], "r"); char line[256]; long m = 0;
  while (fgets(line, sizeof line, f)) {
    if (line[0] == '#' || line[0] == '\n') continue;
    uint32_t x = 0; for (int i = 0; i < n; i++) x = (x << 1) | (line[i] == '1');
    if (__builtin_popcount(x) != w) { fprintf(stderr, "weight\n"); return 2; }
    in[x >> 3] |= 1 << (x & 7); m++;
    int ones[32], zeros[32], a = 0, b = 0;
    for (int i = 0; i < n; i++) { if (x >> i & 1) ones[a++] = i; else zeros[b++] = i; }
    for (int i = 0; i < a; i++) for (int j = 0; j < b; j++) {
      uint32_t y = x ^ (1u << ones[i]) ^ (1u << zeros[j]);
      mark[y >> 3] |= 1 << (y & 7);
      if (d == 6) for (int k = i + 1; k < a; k++) for (int l = j + 1; l < b; l++) {
        uint32_t z = y ^ (1u << ones[k]) ^ (1u << zeros[l]);
        mark[z >> 3] |= 1 << (z & 7);
      }
    }
  }
  /* i<k, j<l covers each unordered pair of swapped ones and zeros once, with j and l over all zeros:
     a 4-distance neighbour swaps ones {i,k} with zeros {j,l}; pairing i with the smaller zero is enough
     because the set {i,k} x {j,l} is the same. */
  long free_ = 0, cand = 0, clash = 0;
  for (uint64_t y = 0; y < N; y++) {
    if (__builtin_popcountll(y) != w) continue;
    cand++;
    int isin = in[y >> 3] >> (y & 7) & 1, mk = mark[y >> 3] >> (y & 7) & 1;
    if (isin && mk) clash++;
    if (!isin && !mk) free_++;
  }
  printf("words %ld candidates %ld codewords_within_distance_below_d %ld free %ld %s\n", m, cand, clash, free_,
         free_ == 0 ? "MAXIMAL" : "NOT_MAXIMAL");
  return 0;
}
