#include "../utils.h"

using Num = int64_t;
using Ring = std::vector<Num>;

static Num
p(Num i) {
  return i + 1;
}

static auto
p(const Ring& r) {
  return r | views::transform([](Num i) { return i; });
}

static void
debug(const Ring& r, Num cc) {
  print("@@@ debug: {}, ", p(cc));
  for (Num i = r[cc], j = 0; (i != cc || true) && j < 14; i = r[i], ++j) {
    print("{}, ", p(i));
  }
  println();
}

static Num
rot(Ring& r, Num cc) {
  Ring pick;
  Num nc = cc;
  for (int i = 0; i < 3; ++i) {
    pick.push_back((nc = r[nc]));
  }
  nc = r[nc];
  r[cc] = nc;
  do {
    cc = (cc - 1 + r.size()) % r.size();
  } while (ranges::find(pick, cc) != pick.end());
  r[pick.back()] = r[cc];
  r[cc] = pick.front();
  return nc;
}

/* ------------------------------------------------------------------------ */

int
main() {
  Ring input;
  char ch;
  while (std::cin >> ch) {
    input.push_back(ch - '1');
  }
  Ring r(input.size());
  Ring rr(std::from_range, views::iota(1, 1000000 + 1));
  Num last = 0;
  for (Num i : input) {
    r[last] = i;
    rr[last] = i;
    last = i;
  }
  r[last] = input.front();
  rr[last] = r.size();
  rr.back() = input.front();
  debug(r, input.front());
  debug(rr, input.front());
  println("@@@ {}", Ring(std::from_range, rr | views::drop(1000000 - 10)));
  debug(rr, 999995);
  println("@@@ size: {}", rr.size());
  for (Num i = 0, cc = input.front(); i < 100; ++i) {
    cc = rot(r, cc);
  }
  print("1: ");
  for (Num i = 0; r[i] != 0; i = r[i]) {
    print("{}", r[i] + 1);
  }
  println();

  for (Num i = 0, cc = input.front(); i < 10000000L; ++i) {
    cc = rot(rr, cc);
  }
  println("@@@ {}, {}", p(rr[0]), p(rr[rr[0]]));
  println("2: {}", static_cast<long>(rr[0] + 1) * (rr[rr[0]] + 1));
  return 0;
}
