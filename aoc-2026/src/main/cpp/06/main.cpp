#include <deque>
#include <map>
#include <set>
#include "../utils.h"

using Num = int32_t;
using Nodes = std::set<Num>;
using Graph = std::map<Num, Nodes>;
using Map = std::map<Num, Pos>;
using Q = std::deque<Num>;
using Board = Grid<Num>;

static Pos
findPos(const Map& m, const Board& b, Nodes nbs) {
  for (auto it = nbs.begin(); it != nbs.end(); ++it) {
    if (auto ip = m.find(*it); ip != m.end()) {
      for (auto jt = std::next(it); jt != nbs.end(); ++jt) {
        if (auto jp = m.find(*jt); jp != m.end()) {
          return {std::max(ip->second.x, jp->second.x), std::max(ip->second.y, jp->second.y)};
        }
      }
      if (b[ip->second + Dir{1, 0}] == 0) {
        return ip->second + Dir{1, 0};
      } else {
        return ip->second + Dir{0, 1};
      }
    }
  }
  println("failure");
  abort();
}

/* ------------------------------------------------------------------------ */

int
main() {
  Graph g;
  string line;
  while (std::getline(std::cin, line)) {
    auto it = std::find(line.begin(), line.end(), '-');
    Num from = std::stoi(string{line.begin(), it});
    while (it != line.end()) {
      auto it2 = std::find(++it, line.end(), ',');
      Num to = std::stoi(string{it, it2});
      g[from].insert(to);
      g[to].insert(from);
      it = it2;
    }
  }
  int w = std::sqrt(g.size());
  Board b(w, w);
  Map m;
  Q q;
  auto corner = std::find_if(g.begin(), g.end(), [](const auto &n) { return n.second.size() == 2; });
  println("### size: {}, w: {},  corner: {} -> {}", g.size(), w, corner->first, corner->second);
  m[corner->first] = Pos{0, 0};
  b[0, 0] = corner->first;
  q.push_back(corner->first);
  while (!q.empty()) {
    Num p = q.front();
    q.pop_front();
    for (Num pp : g[p]) {
      if (m.contains(pp)) {
        continue;
      }
      Pos pos = findPos(m, b, g[pp]);
      m[pp] = pos;
      b[pos] = pp;
      q.push_back(pp);
    }
  }

  println("1: {}", b[w / 2, w / 2]);
  println("2: {},{}", 0, 0);

  return 0;
}
