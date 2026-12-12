#include <algorithm>
#include <deque>
#include <unordered_map>
#include <unordered_set>
#include "../utils.h"

using Num = int32_t;

using Routes = std::unordered_map<int, std::unordered_map<int, Num>>;

struct Tile {
  Routes routes;
};

using Board = Grid<>;
using TileBoard = Grid<Tile>;

struct RecMun {
  Board rec;
  Board mun;
};

using Boards = std::unordered_map<char, RecMun>;

struct Node {
  Pos pos;
  Num len;
};
using Q = std::deque<Node>;
using Visited = std::unordered_set<Pos>;

static int
numRoutesFrom(const Tile& t, int from) {
  auto it = t.routes.find(from);
  return it != t.routes.end() ? it->second.size() : 0;
}

static Tile
solveMun(const Board& b) {
  Tile res;
  int H = b.w() / 2;
  std::vector<Pos> sides;
  for (Dir d : DIRS) {
    sides.emplace_back(H * (d.dx + 1), H * (d.dy + 1));
  }
  for (int i = 0; i < 3; ++i) {
    Q q{{sides[i], 0}};
    Visited visited{q.front().pos};
    while (!q.empty() && numRoutesFrom(res, i) < 4) {
      Node n = q.front();
      q.pop_front();
      for (Dir d : DIRS) {
        Pos pp = n.pos + d;
        if (b[pp] == '.' && visited.insert(pp).second) {
          q.emplace_back(pp, n.len + 1);
          for (int j = i + 1; j < 4; ++j) {
            if (pp == sides[j]) {
              res.routes[i][j] = n.len + 1;
              res.routes[j][i] = n.len + 1;
            }
          }
        }
      }
    }
  }
  return res;
}


/* ------------------------------------------------------------------------ */

int
main() {
  Boards bs;
  string line, str;
  std::vector<string> lines;
  while (std::cin >> line >> str) {
    std::getline(std::cin, line);
    std::getline(std::cin, line);

    while (std::getline(std::cin, line) && !line.empty()) {
      lines.push_back(line);
    }
    auto rec = Board(lines);
    lines.clear();

    while (std::getline(std::cin, line) && !line.empty()) {
      lines.push_back(line);
    }
    auto mun = Board(lines);
    lines.clear();
    bs.emplace(str[1], RecMun{std::move(rec), std::move(mun)});
  }

  for (auto [k, v] : bs) {
    println("Room \"{}\":", k);
    println();
    println("{}", v.rec);
    println("{}", v.mun);
    println();
    Tile t = solveMun(v.mun);
    for (int i = 0; i < 3; ++i) {
      for (int j = i + 1; j < 4; ++j) {
        print("{}{} = {} ", i, j, t.routes[i][j]);
      }
    }
    println();
  }

  return 0;
}
