#include <deque>
#include <unordered_map>
#include <unordered_set>
#include "../utils.h"

using Num = int32_t;
using Nodes = std::unordered_set<Num>;
using Graph = std::unordered_map<Num, Nodes>;
using Map = std::unordered_map<Num, Pos>;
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

static Pos
trans(Pos p) {
  return {p.y, p.x};
}

static Pos
flip(Pos p, int h) {
  return {p.x, h - p.y - 1};
}

static Pos
flop(Pos p, int w) {
  return {w - p.x - 1, p.y};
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

  for (auto op : std::vector<std::function<Pos(Pos)>>{
      [&](Pos p) { return p; },
      [&](Pos p) { return trans(p); },
      [&](Pos p) { return flip(p, w); },
      [&](Pos p) { return flip(trans(p), w); },
      [&](Pos p) { return flop(p, w); },
      [&](Pos p) { return flop(trans(p), w); },
      [&](Pos p) { return flop(flip(p, w), w); },
      [&](Pos p) { return flop(flip(trans(p), w), w); },
      }) {
    Dir offset = op(m[1]) - Pos{47, 30};
    if (op(m[2]) - offset == Pos{29, 59} && op(m[3]) - offset ==  Pos{56, 35}) {
      Pos res2 = op(m[2026]) - offset;
      println("2: {},{}", res2.x, res2.y);
      return 0;
    }
  }
  return 0;
}
