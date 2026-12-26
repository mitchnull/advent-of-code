#include <algorithm>
#include <deque>
#include <functional>
#include <unordered_map>
#include <unordered_set>
#include "../utils.h"

using Num = int64_t;
using Board = Grid<>;
using Boards = std::unordered_map<Num, Board>;
using Edges = std::vector<Num>;
using Graph = std::unordered_map<Num, Edges>;
using Ids = std::unordered_map<Num, std::unordered_set<int>>;
using Map = std::unordered_map<Num, Pos>;
using Q = std::deque<Num>;

static const Board Monster = Board(std::vector<string>{
    "                  # ",
    "#    ##    ##    ###",
    " #  #  #  #  #  #   ",
    });

static Num
bval(const Board& b, Pos p, Dir d) {
  Num res{};
  for (Pos pp = p; 0 <= pp.x && pp.x < b.w() && 0 <= pp.y && pp.y < b.h(); pp += d) {
    res = 2 * res + (b[pp] == '#');
  }
  return res;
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

static bool
matches(const Board &b0, Pos p0, Board& b, Pos p, Dir d, auto op) {
  while (0 <= p.x && p.x < b.w() && 0 <= p.y && p.y < b.h()) {
    if (b0[p0] != b[op(p)]) {
      return false;
    }
    p0 += d;
    p += d;
  }
  return true;
}

static void
orient(const Board &b0, Pos p0, Board& b, Pos p, Dir d) {
  println("@@@ orient:\n{}{}\n{}{}\n{}", b0, p0, b, p, d);
  for (auto op : std::vector<std::function<Pos(Pos)>>{
      [&](Pos p) { return p; },
      [&](Pos p) { return trans(p); },
      [&](Pos p) { return flip(p, b.w()); },
      [&](Pos p) { return flip(trans(p), b.w()); },
      [&](Pos p) { return flop(p, b.w()); },
      [&](Pos p) { return flop(trans(p), b.w()); },
      [&](Pos p) { return flop(flip(p, b.w()), b.w()); },
      [&](Pos p) { return flop(flip(trans(p), b.w()), b.w()); },
      }) {
    if (matches(b0, p0, b, p, d, op)) {
      Board bb(b.w(), b.h());
      for (int y = 0; y < b.h(); ++y) {
        for (int x = 0; x < b.w(); ++x) {
          bb[x, y] = b[op(Pos(x, y))];
        }
      }
      std::swap(b, bb);
      return;
    }
  }
  println("orient failure");
  abort();
}

static Pos
findPos(const Map& m, const Grid<int>& tiles, const Graph& g, Boards& boards, Num t) {
  int N = boards.at(t).w();
  Edges nbs = g.at(t);
  for (auto it = nbs.begin(); it != nbs.end(); ++it) {
    if (auto ip = m.find(*it); ip != m.end()) {
      for (auto jt = std::next(it); jt != nbs.end(); ++jt) {
        if (auto jp = m.find(*jt); jp != m.end()) {
          Pos p{std::max(ip->second.x, jp->second.x), std::max(ip->second.y, jp->second.y)};
          orient(boards.at(tiles[p + Dir{0, -1}]), Pos{0, N - 1}, boards.at(t), Pos{0, 0}, Dir{1, 0});
          return p;
        }
      }
      if (tiles[ip->second + Dir{1, 0}] == 0) {
        orient(boards.at(ip->first), Pos{0, N - 1}, boards.at(t), Pos{0, 0}, Dir{1, 0});
        return ip->second + Dir{1, 0};
      } else {
        orient(boards.at(ip->first), Pos{N - 1, 0}, boards.at(t), Pos{0, 0}, Dir{0, 1});
        return ip->second + Dir{0, 1};
      }
    }
  }
  println("failure");
  abort();
}

static Num
solve2(const Graph& g, Boards& bs) {
  int N = std::sqrt(g.size());
  Grid<int> tiles(N, N);
  Map m;
  Q q;
  auto corner = std::find_if(g.begin(), g.end(), [](const auto &n) { return n.second.size() == 2; });
  m[corner->first] = Pos{0, 0};
  tiles[0, 0] = corner->first;
  q.push_back(corner->first);
  while (!q.empty()) {
    Num t = q.front();
    q.pop_front();
    for (Num tt : g.at(t)) {
      if (m.contains(tt)) {
        continue;
      }
      Pos pos = findPos(m, tiles, g, bs, tt);
      m[tt] = pos;
      tiles[pos] = tt;
      q.push_back(tt);
    }
  }
  for (int y = 0; y < N; ++y) {
    for (int x = 0; x < N; ++x) {
      print("{:5}", tiles[x, y]);
    }
    println();
  }
  return 0;
}

/* ------------------------------------------------------------------------ */

int
main() {
  string str;
  Num id;
  Boards boards;
  Ids ids;
  Graph g;

  while (std::cin >> str >> id >> str) {
    std::getline(std::cin, str);
    std::vector<string> lines;
    while (std::getline(std::cin, str) && !str.empty()) {
      lines.push_back(str);
    }
    Board b(lines);
    ids[id].insert(std::min(bval(b, {0, 0}, {1, 0}), bval(b, {b.w() - 1, 0}, {-1, 0})));
    ids[id].insert(std::min(bval(b, {0, b.h() - 1}, {1, 0}), bval(b, {b.w() - 1, b.h() - 1}, {-1, 0})));
    ids[id].insert(std::min(bval(b, {0, 0}, {0, 1}), bval(b, {0, b.h() - 1}, {0, -1})));
    ids[id].insert(std::min(bval(b, {b.w() - 1, 0}, {0, 1}), bval(b, {b.w() - 1, b.h() - 1}, {0, -1})));
    boards.emplace(id, b);
  }

  for (auto& [i, iis] : ids) {
    for (auto& [j, jis] : ids) {
      if (i != j && std::any_of(iis.begin(), iis.end(), [&](auto& iii) { return jis.contains(iii); })) {
        g[i].push_back(j);
      }
    }
  }

  println("!: {}", ranges::fold_left(g | views::filter([](auto& e) { return e.second.size() == 2; }) | views::transform(get<0>{}), Num{1}, std::multiplies<>{}));
  println("2: {}", solve2(g, boards));

  return 0;
}
