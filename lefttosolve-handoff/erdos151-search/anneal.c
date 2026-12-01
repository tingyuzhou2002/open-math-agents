// Simulated annealing for K4-free graphs with small free number beta.
// A set S is free if it contains no triangle of G and no lone edge
// (an edge of G lying in no triangle). Counterexample to Erdos 151 (K4-free)
// at order n: beta(G) < H(n). For 42 <= n <= 46, H(n) = 10.
// Objective: (beta, number of maximum free sets up to a cap), lexicographic.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>

typedef uint64_t u64;
static int n, DMAX;
static u64 adj[64], lone[64];
static int best_found, cnt, CAP = 400;

static inline int pc(u64 x) { return __builtin_popcountll(x); }
static inline int ctz(u64 x) { return __builtin_ctzll(x); }

static void compute_lone(void) {
  for (int v = 0; v < n; v++) {
    lone[v] = 0;
    for (u64 m = adj[v]; m; m &= m - 1) {
      int u = ctz(m);
      if (!(adj[u] & adj[v])) lone[v] |= 1ULL << u;
    }
  }
}

// upper bound on free subset size of cand
static int bound(u64 cand) {
  int b = 0;
  while (cand) {
    int v = ctz(cand);
    cand &= cand - 1;
    u64 nb = adj[v] & cand;
    int done = 0;
    for (u64 m = nb; m && !done; m &= m - 1) {
      int u = ctz(m);
      u64 w = adj[u] & nb;
      if (w) { cand &= ~((1ULL << u) | (w & -w)); b += 2; done = 1; }
    }
    if (done) continue;
    u64 l = lone[v] & cand;
    if (l) { cand &= ~(l & -l); b += 1; continue; }
    b += 1;
  }
  return b;
}

// target mode: count free sets of size exactly best_found (cap), or improve.
static void dfs(u64 S, int sz, u64 cand) {
  if (cnt >= CAP && sz + pc(cand) <= best_found) return;
  if (sz > best_found) { best_found = sz; cnt = 0; }
  if (sz == best_found) { cnt++; }
  if (!cand) return;
  if (sz + bound(cand) < best_found) return;
  if (cnt >= CAP && sz + bound(cand) <= best_found) return;
  while (cand) {
    if (sz + bound(cand) < best_found) return;
    if (cnt >= CAP && sz + bound(cand) <= best_found) return;
    int v = ctz(cand);
    cand &= cand - 1;
    // new candidates: those in cand compatible with S+v
    u64 nc = cand & ~lone[v];
    // remove w forming triangle with v and some u in S: w in adj[v] & adj[u]
    for (u64 m = adj[v] & S; m; m &= m - 1) nc &= ~(adj[ctz(m)] & adj[v]);
    // remove w adjacent to v such that some u in S adjacent to both
    // (handled above symmetric) and w such that v,u in S... w with u in S, u adj w, u adj v -> covered
    // also w adj v and w adj u with u in S and u adj v: covered. w adj v, w adj u, u not adj v: not a triangle.
    dfs(S | (1ULL << v), sz + 1, nc);
  }
}

static int beta_count(int *count, int lower) {
  compute_lone();
  best_found = lower - 1; cnt = 0;
  u64 all = (n == 64) ? ~0ULL : ((1ULL << n) - 1);
  dfs(0, 0, all);
  *count = cnt;
  return best_found;
}

static int deg(int v) { return pc(adj[v]); }
static int makes_k4(int u, int v) {
  u64 c = adj[u] & adj[v];
  for (u64 m = c; m; m &= m - 1) if (adj[ctz(m)] & c) return 1;
  return 0;
}
static int alpha_dfs(u64 cand, int sz, int best) {
  if (!cand) return sz > best ? sz : best;
  if (sz + pc(cand) <= best) return best;
  int v = ctz(cand);
  best = alpha_dfs(cand & ~adj[v] & ~(1ULL << v), sz + 1, best);
  best = alpha_dfs(cand & ~(1ULL << v), sz, best);
  return best;
}

static double rnd(void) { return rand() / (RAND_MAX + 1.0); }

int main(int argc, char **argv) {
  n = argc > 1 ? atoi(argv[1]) : 42;
  DMAX = argc > 2 ? atoi(argv[2]) : 9;
  long iters = argc > 3 ? atol(argv[3]) : 200000;
  unsigned seed = argc > 4 ? atoi(argv[4]) : time(0);
  srand(seed);
  if (iters < 0) { // exhaustive circulants C_n(S), degree <= DMAX
    int half = n / 2, best = 99, total = 0, k4free = 0;
    for (u64 S = 1; S < (1ULL << half); S++) {
      int d = 0; for (int j = 1; j <= half; j++) if (S >> (j-1) & 1) d += (2*j == n) ? 1 : 2;
      if (d > DMAX) continue;
      total++;
      memset(adj, 0, sizeof adj);
      for (int x = 0; x < n; x++) for (int j = 1; j <= half; j++) if (S >> (j-1) & 1) {
        int y = (x + j) % n; adj[x] |= 1ULL << y; adj[y] |= 1ULL << x; }
      int bad = 0; for (int x = 0; x < n && !bad; x++) for (u64 m = adj[x]; m && !bad; m &= m-1) { int y = ctz(m); if (y > x && makes_k4(x, y)) { adj[x] &= ~(1ULL<<y); adj[y] &= ~(1ULL<<x); bad = makes_k4(x,y) || 1; } }
      if (bad) continue;
      k4free++;
      int c, b = beta_count(&c, 1);
      if (b < best) { best = b; printf("n %d S=%llx deg %d beta %d\n", n, (unsigned long long)S, d, b); }
    }
    printf("n %d circulants(deg<=%d) %d K4free %d min beta %d\n", n, DMAX, total, k4free, best);
    return 0;
  }
  if (iters == 0) { // self-test against brute force
    for (int trial = 0; trial < 3000; trial++) {
      n = 6 + rand() % 9; memset(adj, 0, sizeof adj);
      int E = rand() % (n * 3);
      for (int t = 0; t < E; t++) { int u = rand() % n, v = rand() % n;
        if (u == v || makes_k4(u, v)) continue; adj[u] |= 1ULL << v; adj[v] |= 1ULL << u; }
      int c, b = beta_count(&c, 1);
      int bb = 0;
      for (u64 S = 0; S < (1ULL << n); S++) { int ok = 1;
        for (int x = 0; x < n && ok; x++) if (S >> x & 1) { if (lone[x] & S) ok = 0;
          for (u64 m = adj[x] & S; m && ok; m &= m - 1) if (adj[ctz(m)] & adj[x] & S) ok = 0; }
        if (ok && pc(S) > bb) bb = pc(S); }
      if (bb != b) { printf("MISMATCH n=%d brute %d dfs %d\n", n, bb, b); return 1; }
    }
    printf("selftest ok\n"); return 0;
  }
  memset(adj, 0, sizeof adj);
  // random greedy K4-free start with degree cap
  for (int t = 0; t < n * DMAX * 4; t++) {
    int u = rand() % n, v = rand() % n;
    if (u == v || (adj[u] >> v & 1) || deg(u) >= DMAX || deg(v) >= DMAX || makes_k4(u, v)) continue;
    adj[u] |= 1ULL << v; adj[v] |= 1ULL << u;
  }
  int c, b = beta_count(&c, 1);
  double cur = b * 1000.0 + c;
  int bestb = b; double bestscore = cur;
  double T = 2.0;
  for (long it = 0; it < iters; it++) {
    int u = rand() % n, v = rand() % n;
    if (u == v) continue;
    int had = adj[u] >> v & 1;
    // move: toggle edge; if adding and degree full, drop a random edge at the full endpoint(s)
    u64 save[64]; memcpy(save, adj, sizeof adj);
    if (had) { adj[u] &= ~(1ULL << v); adj[v] &= ~(1ULL << u); }
    else {
      if (makes_k4(u, v)) continue;
      for (int k = 0; k < 2; k++) {
        int x = k ? v : u;
        if (deg(x) >= DMAX) {
          u64 m = adj[x]; int r = rand() % pc(m);
          while (r--) m &= m - 1;
          int y = ctz(m);
          adj[x] &= ~(1ULL << y); adj[y] &= ~(1ULL << x);
        }
      }
      adj[u] |= 1ULL << v; adj[v] |= 1ULL << u;
    }
    int c2, b2 = beta_count(&c2, 1);
    double s2 = b2 * 1000.0 + c2;
    if (s2 <= cur || rnd() < exp((cur - s2) / (T * 100))) {
      cur = s2;
      if (s2 < bestscore) {
        bestscore = s2; bestb = b2;
        int a = alpha_dfs((1ULL << n) - 1, 0, 0);
        int md = 0; for (int x = 0; x < n; x++) if (deg(x) > md) md = deg(x);
        printf("it %ld n %d beta %d count %d alpha %d maxdeg %d\n", it, n, b2, c2, a, md);
        fflush(stdout);
        if (b2 <= 9) {
          printf("CANDIDATE graph6-ish adjacency:\n");
          for (int x = 0; x < n; x++) printf("%llx\n", (unsigned long long)adj[x]);
          fflush(stdout);
        }
      }
    } else memcpy(adj, save, sizeof adj);
    T *= 0.99997;
    if (T < 0.05) T = 1.0;
  }
  printf("done best beta %d\n", bestb);
  return 0;
}
