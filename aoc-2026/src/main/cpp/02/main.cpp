#include "../utils.h"
#include <algorithm>

using Num = int64_t;

/* ------------------------------------------------------------------------ */

static constexpr const char WP[] = "roygbv";
static constexpr const int N = sizeof(WP) - 1;

static constexpr int
idx(char c) {
  return std::find(std::begin(WP), std::end(WP), c) - std::begin(WP);
}

static constexpr int
dist(std::pair<char, char> p) {
  return (idx(p.second) - idx(p.first) - 1 + N) % N + 1;
}

static Num
solve1(std::string_view path) {
  return ranges::fold_left(path | views::pairwise | views::transform(::dist), dist({'r', path.front()}) , std::plus<>{});
}

int
main() {
  println("{}", N);
  std::string path;
  std::cin >> path;

  Num res1 = solve1(path);

  ranges::sort(path, [](auto a, auto b) { return (N - idx(a)) % N < (N - idx(b)) % N; });
  Num res2 = solve1(path);

  println("1: {}", res1);
  println("2: {}", res2);

  return 0;
}
