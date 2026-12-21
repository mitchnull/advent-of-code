#include "../utils.h"

using Num = int64_t;
using Nums = std::vector<Num>;

static Num
solve1(Nums& nums, Num count) {
  while (nums.size() < count) {
    if (auto it = std::find(nums.rbegin() + 1, nums.rend(), nums.back()); it != nums.rend()) {
      nums.push_back(it - nums.rbegin());
    } else {
      nums.push_back(0);
    }
  }
  return nums.back();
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

  return 0;
}
