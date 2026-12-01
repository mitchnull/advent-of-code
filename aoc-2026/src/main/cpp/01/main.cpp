#include <algorithm>
#include <numeric>
#include "../utils.h"

using Num = std::int64_t;
using Map = std::unordered_map<Num, Num>;

int
main() {
  Map m;

  std::for_each(std::istream_iterator<Num>(std::cin), std::istream_iterator<Num>(), [&](auto n) { ++m[n]; });
  auto counts = std::vector<std::pair<Num, Num>>(m.begin(), m.end());
  std::sort(counts.begin(), counts.end(), [&](auto a, auto b) { return a.second < b.second; });

  std::println("1: {}", std::reduce(counts.rbegin(), counts.rbegin() + 3, 1, [](auto a, auto b) { return a * b.first; }));
  std::println("2: {}", std::reduce(counts.begin(), counts.begin() + 3, 1, [](auto a, auto b) { return a * b.first; }));

  return 0;
}
