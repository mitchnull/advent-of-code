#include <unordered_map>
#include <unordered_set>
#include "../utils.h"

using Num = int32_t;
using Map = std::unordered_set<Pos>;
using Counts = std::unordered_map<Pos, Num>;

static Map
gol(const Map& m) {
  Map res;
  Counts counts;
  for (auto& p : m) {
    for (Dir d : {
        Dir{1, 1},
        Dir{2, 0},
        Dir{1, -1},
        Dir{-1, -1},
        Dir{-2, 0},
        Dir{-1, 1}}) {
      ++counts[p + d];
    }
  }
  ranges::copy(m | views::filter([&](auto p) { return counts[p] == 1; }), std::inserter(res, res.end()));
  ranges::copy(counts | views::filter([](auto e) { return e.second == 2; }) | views::transform(get<0>{}), std::inserter(res, res.end()));
  return res;
}

/* ------------------------------------------------------------------------ */

int
main() {
  Map m;
  string line;
  while (std::cin >> line) {
    Pos p{};
    for (auto it = line.begin(); it != line.end(); ++it) {
      switch (*it) {
        case 'n':
          switch (*++it) {
            case 'e': ++p.x; break;
            case 'w': --p.x; break;
          }
          ++p.y;
          break;
        case 's':
          switch (*++it) {
            case 'e': ++p.x; break;
            case 'w': --p.x; break;
          }
          --p.y;
          break;
        case 'e':
          p.x += 2;
          break;
        case 'w':
          p.x -= 2;
          break;
      }
    }
    auto [it, inserted] = m.insert(p);
    if (!inserted) {
      m.erase(it);
    }
  }
  println("1: {}", m.size());

  for (int i = 0; i < 100; ++i) {
    m = gol(m);
  }
  println("2: {}", m.size());

  return 0;
}
