#include <deque>
#include <numeric>
#include <queue>
#include <unordered_set>
#include "../utils.h"

using Num = int64_t;
using Board = Grid<>;
using Boards = std::vector<Board>;
using Visited = std::unordered_set<Pos>;
using Places = std::vector<Pos>;
using PosCosts = std::unordered_map<Pos, Num>;
using Positions = std::vector<Pos>;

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

static void
bfs(const Board& b, Pos shelter, PosCosts& posCosts) {
  posCosts[shelter] = 0;
  Q q{{shelter, 0}};
  while (!q.empty()) {
    Node n = q.front();
    q.pop_front();
    for (const Dir& d : DIRS) {
      Pos pp = n.pos + d;
      if (b[pp] != '#' && !posCosts.contains(pp)) {
        posCosts.emplace(pp, n.len + 1);
        q.emplace_back(pp, n.len + 1);
      }
    }
  }
}

static Num
solve1(const Board& b, const Positions& robots, const Positions& shelters, PosCosts& posCosts) {
  for (auto  sp : shelters) {
    bfs(b, sp, posCosts);
  }
  return std::transform_reduce(robots.begin(), robots.end(), 0, std::plus<>{}, [&](Pos p) { return posCosts.at(p); });
}

/* ------------------------------------------------------------------------ */

static Num
h(const Places& robots, const PosCosts& posCosts) {
  return std::transform_reduce(robots.begin(), robots.end(), 0, [](Num a, Num b) { return std::max(a, b); }, [&](Pos p) { return posCosts.at(p); });
}

static Places
step(const Board& b, Places places, Dir d, const PosCosts& posCosts) {
  for (Pos& p : places) {
    Pos pp = p + d;
    if (b[pp] != '#') {
      p = pp;
    }
  }
  return places;
}

static Num
solve2(const Board& b, const Positions& robots, const Positions& shelters, const PosCosts& posCosts) {
  std::unordered_map<Places, Num> lens{{robots, 0}};
  Q2 q;
  q.emplace(robots, 0, h(robots, posCosts));
  while (!q.empty()) {
    Node2 n = q.top();
    q.pop();
    if (n.len > lens[n.places]) {
      continue;
    } else if (n.places == shelters) {
      return n.len;
    }
    for (Dir d : DIRS) {
      Places np = step(b, n.places, d, posCosts);
      if (auto it = lens.find(np); it == lens.end() || n.len + 1 < it->second) {
        lens[np] = n.len + 1;
        q.emplace(np, n.len + 1, n.len + 1 + h(np, posCosts));
      }
    }
  }
  return 0;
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

  Num res1{1}, res2{1};
  for (const Board& b : boards) {
    Positions robots;
    Positions shelters;
    for (int x = 0; x < b.w(); ++x) {
      if (b[x, 1] == '@') {
        robots.emplace_back(x, 1);
      } else if (b[x, b.h() - 2] == 'S') {
        shelters.emplace_back(x, b.h() - 2);
      }
    }
    PosCosts posCosts;
    res1 *= solve1(b, robots, shelters, posCosts);
    res2 *= solve2(b, robots, shelters, posCosts);
  }
  println("1: {}", res1);
  println("2: {}", res2);

  return 0;
}
