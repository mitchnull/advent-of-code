#include "../utils.h"

using Num = int64_t;
using Nums = std::array<Num, 2>;

static constexpr const Num D = 20201227;
static constexpr const Num SN = 7;

/* ------------------------------------------------------------------------ */

int
main() {
  Nums pks{}, lcs{};
  std::cin >> pks[0] >> pks[1];

  for (Num r = 1, s = 1; lcs[0] == 0 || lcs[1] == 0; ++r) {
    s = (s * SN) % D;
    for (int i = 0; i < 2; ++i) {
      if (s == pks[i]) {
        lcs[i] = r;
      }
    }
  }

  Num res1 = 1;
  for (Num i = 0; i < lcs[0]; ++i) {
    res1 = (res1 * pks[1]) % D;
  }
  println("1: {}", res1);
  return 0;
}
