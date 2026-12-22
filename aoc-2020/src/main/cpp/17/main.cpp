#include <numeric>
#include <unordered_set>
#include <valarray>
#include "../utils.h"

using Num = int64_t;
using Vec = std::valarray<int>;
using Set = std::unordered_set<Vec,
      decltype([](const Vec& v) { return std::accumulate(std::begin(v), std::end(v), v.size(), [](auto a, auto b) { return hashCombine(a, b); }); }),
      decltype([](const Vec& a, const Vec& b) { return (a == b).min(); })>;

static bool
inc(Vec& v) {
  for (auto& vv : v) {
    if (++vv <= 1) {
      return true;
    }
    vv = -1;
  }
  return false;
}

static Set
step(Set lit, int n) {
  Set newLit;
  Set unlit;
  for (auto p : lit) {
    int count = 0;
    Vec d(-1, n);
    do {
      Vec pp = p + d;
      if (lit.contains(pp)) {
        ++count;
      } else {
        unlit.insert(pp);
      }
    } while (inc(d));
    if (3 <= count && count <= 4) {
      newLit.insert(p);
    }
  }
  for (auto p : unlit) {
    int count = 0;
    Vec d(-1, n);
    do {
      if (lit.contains(p + d)) {
        ++count;
      }
    } while (count <= 3 && inc(d));
    if (count == 3) {
      newLit.insert(p);
    }
  }
  return newLit;
}

/* ------------------------------------------------------------------------ */

int
main() {
  Set lit3;
  Set lit4;
  std::string line;
  int y = 0;
  while (std::getline(std::cin, line)) {
    for (int x = 0; x < line.size(); ++x) {
      if (line[x] == '#') {
        lit3.insert({x, y, 0});
        lit4.insert({x, y, 0, 0});
      }
    }
    ++y;
  }

  for (int i = 0; i < 6; ++i) {
    lit3 = step(lit3, 3);
    lit4 = step(lit4, 4);
  }

  println("1: {}", lit3.size());
  println("1: {}", lit4.size());

  return 0;
}
