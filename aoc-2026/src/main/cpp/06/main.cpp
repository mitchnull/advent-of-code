#include <map>
#include <set>
#include "../utils.h"

using Num = int32_t;
using Graph = std::map<Num, std::set<Num>>;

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
#if 1
  println("graph grid {{");
  for (auto [from, tos] : g) {
    for (auto to : tos) {
      if (from < to) {
        println("{} -- {}", from, to);
      }
    }
  }
  println("}}");
  println("nodes: {}, max: {}", g.size(), (std::prev(g.end()))->first);
#else
  Num res1{}, res2{};

  println("1: {}", res1);
  println("2: {}", res2);
#endif

  return 0;
}
