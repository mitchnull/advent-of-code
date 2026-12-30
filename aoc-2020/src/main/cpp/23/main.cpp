#include "../utils.h"

using Num = int;
using Ring = std::vector<Num>;

static Num
m(Num i, Num mod) {
  return ((i % mod) + mod) % mod;
}

static int
dest(const Ring& r, int cc) {
  Num t = r[cc];
  while (true) {
    t = m(t - 2, r.size()) + 1;
    for (int i = m(cc + 4, r.size()); i != cc; i = m(i + 1, r.size())) {
      if (r[i] == t) {
        return i;
      }
    }
  }
}

static int
rot(Ring& r, int cc) {
  const auto N = r.size();
  int dc = dest(r, cc);
  Ring tmp;
  for (int i = 0; i < 3; ++i) {
    tmp.push_back(r[m(cc + 1 + i, N)]);
    r[m(cc + 1 + i, N)] = 0;
  }
  for (int i = m(cc + 4, N); i != m(dc + 1, N); i = m(i + 1, N)) {
    r[m(i - 3, N)] = r[i];
  }
  for (int i = 0; i < 3; ++i) {
    r[m(dc - 2 + i, N)] = tmp[i];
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
  int cc = 0;
  for (int i = 0; i < 100; ++i) {
    cc = rot(r, cc);
  }
  std::rotate(r.begin(), ranges::find(r, 1), r.end());
  println("1: {}", string(std::from_range, r | views::drop(1) | views::transform([](auto i) { return '0' + i; })));
  return 0;
}
