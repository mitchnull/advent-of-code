#include <unordered_map>
#include "../utils.h"

using Num = int64_t;
using Nums = std::vector<Num>;
using Map = std::unordered_map<Num, Num>;

static Num
solve1(const Nums& nums, Num count) {
  Map last;
  Num i, n;
  for (i = 1; i < nums.size(); ++i) {
    last[nums[i - 1]] = i;
  }
  for (n = nums.back(); i < count; ++i) {
    auto &p = last[n];
    n = p > 0 ? i - p : 0;
    p = i;
  }
  return n;
}

/* ------------------------------------------------------------------------ */

int
main() {
  Num n;
  char ch;
  Nums nums;
  while (std::cin >> n) {
    nums.push_back(n);
    std::cin >> ch;
  }

  println("1: {}", solve1(nums, 2020));
  println("2: {}", solve1(nums, 30000000));

  return 0;
}
