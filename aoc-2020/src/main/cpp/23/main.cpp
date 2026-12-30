#include "../utils.h"

using Num = int;
using Ring = std::vector<Num>;

static Num
p(Num i) {
  return i + 1;
}

static auto
p(const Ring& r) {
  return r | views::transform([](Num i) { return p(i); });
}

static void
debug(const Ring& r, Num cc) {
  print("@@@ cc: {}, ", p(cc));
  for (Num i = r[0]; i != 0; i = r[i]) {
    print("{}, ", p(i));
  }
  println("{}", p(0));
}

static int
rot(Ring& r, int cc) {
  Ring pick;
  int nc = cc;
  for (int i = 0; i < 3; ++i) {
    pick.push_back((nc = r[nc]));
  }
  nc = r[nc];
  // debug(r, cc);
  // println("@@@ cc: {}, pick: {}, nc: {}", p(cc), p(pick), p(nc));
  r[cc] = nc;
  // println("@@@ looking for dc from cc: {} ({}), N: {}", p(cc), cc, r.size());
  do {
    cc = (cc - 1 + r.size()) % r.size();
    // println("@@@ cc: {} ({})", p(cc), cc);
  } while (ranges::find(pick, cc) != pick.end());
  // println("@@@ dc: {}", p(cc));
  r[pick.back()] = r[cc];
  r[cc] = pick.front();
  // debug(r, cc); println();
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
  int last = input.size();
  Ring r(input.size());
  Ring rr(std::from_range, views::iota(1, 1000000));
  for (Num i : input) {
    r[last] = i;
    rr[last] = i;
    last = i;
  }
  r[last] = input.front();
  rr.back() = input.front();
  rr[last] = r.size();
  println("@@@ input: {}\nr: {}", p(input), p(r));
  for (int i = 0, cc = input.front(); i < 100; ++i) {
    // println("@@@ round {}", i + 1);
    cc = rot(r, cc);
  }
  // println("@@@ r': {}", p(r));
  print("1: ");
  for (int i = 0; r[i] != 0; i = r[i]) {
    print("{}", r[i] + 1);
  }
  println();

  println("@@@ r : {} ({})", p(Ring(std::from_range, r | views::take(12))), r.size());
  println("@@@ rr: {} .. {}", p(Ring(std::from_range, rr | views::take(12))), p(Ring(std::from_range, rr | views::drop(1000000 - 5))));
  for (int i = 0, cc = input.front(); i < 10000000; ++i) {
    cc = rot(rr, cc);
  }
  println("2: {}", static_cast<long>(rr[1]) * rr[rr[1]]);
  return 0;
}
