#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include "../utils.h"

using Num = int64_t;
using Board = Grid<>;
using Boards = std::unordered_map<Num, Board>;
using Edges = std::vector<Num>;
using Graph = std::unordered_map<Num, Edges>;
using Ids = std::unordered_map<Num, std::unordered_set<int>>;

static Num
bval(const Board& b, Pos p, Dir d) {
  Num res{};
  for (Pos pp = p; 0 <= pp.x && pp.x < b.w() && 0 <= pp.y && pp.y < b.h(); pp += d) {
    res = 2 * res + (b[pp] == '#');
  }
  return res;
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

  return 0;
}
