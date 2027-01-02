#include "../utils.h"

using Num = int64_t;

/* ------------------------------------------------------------------------ */

int
main() {
  Num n, res1{}, res2{};
  while (std::cin >> n) {
    n = n / 3 - 2;
    res1 += n;
    while (n > 0) {
      res2 += n;
      n = n / 3 - 2;
    }
  }
  println("1: {}", res1);
  println("2: {}", res2);

  return 0;
}
