#include <numeric>
#include <unordered_map>
#include <unordered_set>
#include <valarray>
#include "../utils.h"

using Num = int64_t;
using Vec = std::valarray<int>;
using VecEq = decltype([](const Vec& a, const Vec& b) { return (a == b).min(); });
using VecHash = decltype([](const Vec& v) { return std::accumulate(std::begin(v), std::end(v), v.size(), [](auto a, auto b) { return hashCombine(a, b); }); });
using Set = std::unordered_set<Vec, VecHash, VecEq>;
using Map = std::unordered_map<Vec, Num, VecHash, VecEq>;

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
  Map counts;
  for (auto p : lit) {
    Vec d(-1, n);
    do {
      ++counts[p + d];
    } while (inc(d));
  }
  return counts
    | views::filter([&](const auto& e) { return lit.contains(e.first)
        ? 3 <= e.second && e.second <= 4
        : e.second == 3; })
    | views::transform(get<0>{}) | ranges::to<Set>();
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
