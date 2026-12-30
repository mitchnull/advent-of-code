#include "../utils.h"

using Num = int32_t;
using Ring = std::vector<Num>;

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
  for (Num i = 0, cc = input.front(); i < 100; ++i) {
    cc = rot(r, cc);
  }
  print("1: ");
  for (Num i = 0; r[i] != 0; i = r[i]) {
    print("{}", r[i] + 1);
  }
  println();

  for (Num i = 0, cc = input.front(); i < 10000000; ++i) {
    cc = rot(rr, cc);
  }
  println("2: {}", static_cast<std::int64_t>(rr[0] + 1) * (rr[rr[0]] + 1));
  return 0;
}
