#include <algorithm>
#include <deque>
#include <unordered_map>
#include "../utils.h"

using Num = int64_t;

using Routes = std::unordered_map<int, std::unordered_map<int, Num>>;

struct Tile {
  Routes routes;
};

using Board = Grid<>;
using Tiles = std::unordered_map<char, Tile>;

struct RecMun {
  Board rec;
  Board mun;
};

using Boards = std::unordered_map<char, RecMun>;

struct NodeMun {
  Pos pos;
  Num len;
};

struct PosSide {
  Pos pos;
  int side;

  auto friend operator<=>(const PosSide &a, const PosSide &b) = default;
};

template <>
struct std::hash<PosSide> {
  std::size_t operator()(const PosSide &ps) const { return hashCombine(std::hash<Pos>{}(ps.pos), ps.side); }
};


struct NodeRec {
  PosSide ps;
  Num len;
};

using QueueMun = std::deque<NodeMun>;
using QueueRec = std::deque<NodeRec>;
using LensMun = std::unordered_map<Pos, Num>;
using LensRec = std::unordered_map<PosSide, Num>;

/* ------------------------------------------------------------------------ */

static Tile
solveMun(const Board& b) {
  Tile res;
  const int H = b.w() / 2;
  std::vector<Pos> sides;
  for (Dir d : DIRS) {
    sides.emplace_back(H * (d.dx + 1), H * (d.dy + 1));
  }
  for (int i = 0; i < 3; ++i) {
    QueueMun q{{sides[i], 0}};
    LensMun lens{{q.front().pos, 0}};
    while (!q.empty()) {
      NodeMun n = q.front();
      q.pop_front();
      for (Dir d : DIRS) {
        Pos pp = n.pos + d;
        if (b[pp] != '.') {
          continue;
        } else if (auto it = lens.find(pp); it != lens.end() && n.len + 1 >= it->second) {
          continue;
        }
        lens[pp] = n.len + 1;
        q.emplace_back(pp, n.len + 1);
      }
    }
    for (int j = i + 1; j < 4; ++j) {
      if (auto it = lens.find(sides[j]); it != lens.end()) {
        res.routes[i][j] = res.routes[j][i] = it->second;
      }
    }
  }
  return res;
}

static Tile
solveRec(const Board& b, const Tiles& tiles) {
  Tile res;
  const int H = b.w() / 2;
  std::vector<PosSide> sides;
  for (int i = 0; i < 4; ++i) {
    sides.emplace_back(Pos{H * (DIRS[i].dx + 1), H * (DIRS[i].dy + 1)}, i);
  }
  for (int i = 0; i < 3; ++i) {
    QueueRec q{{sides[i], 0}};
    LensRec lens{{q.front().ps, 0}};
    while (!q.empty()) {
      NodeRec n = q.front();
      q.pop_front();
      for (int k = 0; k < 4; ++k) {
        if (k == n.ps.side) {
          continue;
        }
        PosSide pp = {n.ps.pos, k};
        if (auto tt = tiles.find(b[n.ps.pos]); tt != tiles.end()) {
          if (auto st = tt->second.routes.find(n.ps.side); st != tt->second.routes.end()) {
            if (auto dt = st->second.find(pp.side); dt != st->second.end()) {
              Num nl = n.len + dt->second;
              if (auto it = lens.find(pp); it != lens.end() && nl >= it->second) {
                continue;
              }
              lens[pp] = nl;

              pp = {pp.pos + DIRS[k], (k + 2) % 4};
              if (!tiles.contains(b[pp.pos])) {
                continue;
              }
              if (auto it = lens.find(pp); it != lens.end() && nl + 1 >= it->second) {
                continue;
              }
              lens[pp] = nl + 1;
              q.emplace_back(pp, nl + 1);
            }
          }
        }
      }
    }
    for (int j = i + 1; j < 4; ++j) {
      if (auto it = lens.find(sides[j]); it != lens.end()) {
        res.routes[i][j] = res.routes[j][i] = it->second;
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

  Tiles tiles;
  for (auto [k, v] : bs) {
    println("Room \"{}\":", k);
    println();
    println("{}", v.rec);
    println("{}", v.mun);
    println();
    Tile t = solveMun(v.mun);
    tiles.emplace(k, t);
    for (const auto& [i, ftl] : t.routes) {
      for (const auto& [j, len] : ftl) {
        print("{}{} = {} ", i, j, len);
      }
    }
    println();
  }

  for (int i = 0 ; i < 9; ++i) {
    Tiles nt;
    for (auto [k, v] : tiles) {
      nt[k] = solveRec(bs.at(k).rec, tiles);
    }
    std::swap(tiles, nt);
    println("{}", tiles['T'].routes[3][1]);
  }
  println("2: {}", tiles['T'].routes[3][1]);

  return 0;
}
