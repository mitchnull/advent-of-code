#include <algorithm>
#include <deque>
#include <queue>
#include <unordered_set>
#include "../utils.h"

using Num = int64_t;
using Board = Grid<>;
using Boards = std::vector<Board>;
using Visited = std::unordered_set<Pos>;
using Places = std::vector<Pos>;

template <>
struct std::hash<Places> {
  std::size_t operator()(const Places &places) const {
    std::size_t h = places.size();
    for (const auto &p : places) {
      h = hashCombine(h, std::hash<Places::value_type>{}(p));
    }
    return h;
  }
};

struct Node {
  Pos pos;
  Num len;
};
using Q = std::deque<Node>;

struct Node2 {
  Places places;
  Num len, score;
};

using Q2 = std::priority_queue<Node2, std::vector<Node2>, decltype([](auto a, auto b) { return a.score > b.score; })>;

static Num
pathLen1(const Board& b, Pos p) {
  Visited visited{p};
  Q q{{p, 0}};
  while (!q.empty()) {
    Node n = q.front();
    q.pop_front();
    for (const Dir& d : DIRS) {
      Pos pp = n.pos + d;
      switch (b[pp]) {
        case 'S':
          return n.len + 1;
        case '.':
          if (visited.insert(pp).second) {
            q.emplace_back(pp, n.len + 1);
          }
      }
    }
  }
  return 0;
}

static Num
solve1(const Board& b) {
  Num res = 0;
  for (auto it : b.iter()) {
    if (it.v == '@') {
      res += pathLen1(b, {it.x, it.y});
    }
  }
  return res;
}

/* ------------------------------------------------------------------------ */

static Num
h(const Places& robots, const Places& shelters) {
  Num res = 0;
  for (auto ri = robots.begin(), si = shelters.begin(); ri != robots.end(); ++ri, ++si) {
    res += std::abs(si->x - ri->x) + std::abs(si->y - ri->y);
  }
  return res;
}

static Places
step(const Board& b, Places places, Dir d) {
  for (Pos& p : places) {
    Pos pp = p + d;
    if (b[pp] != '#') {
      p = pp;
    }
  }
  return places;
}

static Num
solve2(const Board& b) {
  std::vector<Pos> robots;
  std::vector<Pos> shelters;
  for (int x = 0; x < b.w(); ++x) {
    if (b[x, 1] == '@') {
      robots.emplace_back(x, 1);
    } else if (b[x, b.h() - 2] == 'S') {
      shelters.emplace_back(x, b.h() - 2);
    }
  }
  println("@@@ robots: {}, shelters: {}\n{}", robots, shelters, b);
  std::unordered_map<Places, Num> lens{{robots, 0}};
  Q2 q;
  q.emplace(robots, 0, h(robots, shelters));
  while (!q.empty()) {
    Node2 n = q.top();
    q.pop();
    if (lens[n.places] < n.len) {
      continue;
    }
    if (n.places == shelters) {
      return lens[shelters];
    }
    for (Dir d : DIRS) {
      Places np = step(b, n.places, d);
      if (auto it = lens.find(np); it == lens.end() || n.len + 1 < it->second) {
        lens[np] = n.len + 1;
        q.emplace(np, n.len + 1, robots.size() * (n.len + 1) + h(np, shelters));
        {
          Board bb = b;
          for (Pos p : np) {
            bb[p] = '*';
          }
          println("@@@ adding {}, len: {}, score: {}\n{}", np, n.len + 1, n.len + 1 + h(np, shelters), bb);
        }
      }
    }
  }
  return lens[shelters];
}


/* ------------------------------------------------------------------------ */

int
main() {
  std::vector<string> lines;
  std::string line;
  Boards boards;
  while (std::getline(std::cin, line)) {
    if (line.empty()) {
      boards.emplace_back(lines);
      lines.clear();
    } else {
      lines.push_back(line);
    }
  }
  if (!lines.empty()) {
    boards.emplace_back(lines);
  }

  println("1: {}", ranges::fold_left(boards | views::transform(::solve1), 1, std::multiplies<>()));
  println("2: {}", ranges::fold_left(boards | views::transform(::solve2), 1, std::multiplies<>()));

  return 0;
}
