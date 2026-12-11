#include "../utils.h"

using Num = int64_t;

static char
pwChar(string_view seed, Num idx) {
  while (idx >= seed.size()) {
    Num len = idx - seed.size() + 1;
    Num n = std::ceil((std::sqrt(8 * len + 1) - 1) / 2);
    Num s = seed.size() + ((n - 1) * n) / 2;
    Num si = idx - s;
    idx = n - 1 + n - si - 1;
  }
  return seed[idx];
}

static string
pw(string_view seed, Num start, Num len) {
  string res{};
  for (Num i = 0; i < len; ++i) {
    res += pwChar(seed, start + i - 1);
  }
  return res;
}

/* ------------------------------------------------------------------------ */

int
main() {
  string str, seed;
  Num start, len;

  std::cin >> str >> seed >> str >> str >> start >> str >> str >> len;

  println("1: {}", pw(seed, start, len));
  println("2: {}", pw(seed, 100000000000000L + start, len));

  return 0;
}
