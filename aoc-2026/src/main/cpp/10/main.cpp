#include <algorithm>
#include <deque>
#include <unordered_set>
#include "../utils.h"

using Num = int64_t;
using Board = Grid<>;
using Boards = std::vector<Board>;
using Visited = std::unordered_set<Pos>;
struct Node {
  Pos pos;
  Num len;
};
using Q = std::deque<Node>;

Num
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

Num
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

  return 0;
}
