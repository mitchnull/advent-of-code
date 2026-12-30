#include "../utils.h"

using Num = int;
using Ring = std::vector<Num>;

static Num
m(Num i, Num mod) {
  return ((i % mod) + mod) % mod;
}

static int
dest(const Ring& r, int cc, const Ring& pick) {
  Num t = r[cc];
  do {
    t = m(t - 2, r.size()) + 1;
  } while (ranges::find(pick, t) != pick.end());
  return ranges::find(r, t) - r.begin();
}

static int
rot(Ring& r, int cc) {
  const auto N = r.size();
  Ring pick;
  for (int i = 0; i < 3; ++i) {
    pick.push_back(r[m(cc + 1 + i, N)]);
    r[m(cc + 1 + i, N)] = 0;
  }
  int dc = dest(r, cc, pick);
  for (int i = m(cc + 4, N); i != m(dc + 1, N); i = m(i + 1, N)) {
    r[m(i - 3, N)] = r[i];
  }
  for (int i = 0; i < 3; ++i) {
    r[m(dc - 2 + i, N)] = pick[i];
  }
  return m(cc + 1, N);
}

/* ------------------------------------------------------------------------ */

int
main() {
  char ch;
  Ring r;
  while (std::cin >> ch) {
    r.push_back(ch - '0');
  }
  for (int i = 0, cc = 0; i < 100; ++i) {
    cc = rot(r, cc);
  }
  std::rotate(r.begin(), ranges::find(r, 1), r.end());
  println("1: {}", string(std::from_range, r | views::drop(1) | views::transform([](auto i) { return '0' + i; })));

  Ring rr(std::from_range, views::iota(1, 1000000));
  ranges::copy(r, rr.begin());
  for (int i = 0, cc = 0; i < 10000000; ++i) {
    if (i % 1000 == 0) { println("@@@ {}", (100L * i) / 10000000); }
    cc = rot(rr, cc);
  }
  int i = ranges::find(rr, 1) - rr.begin();
  println("2: {}{}", rr[m(i + 1, rr.size())], rr[m(i + 2, rr.size())]);
  return 0;
}
