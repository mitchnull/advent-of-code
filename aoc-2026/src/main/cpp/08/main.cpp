#include "../utils.h"

using Num = int64_t;
static constexpr const Num OFFSET = 100000000000000L;

/* ------------------------------------------------------------------------ */

static string
extend(string seed, Num n) {
  for (Num i = (n - 1) + n - 1; i >= n - 1; --i) {
    seed += seed[i];
  }
  return seed;
}

int
main() {
  string str, seed;
  Num start, len;

  std::cin >> str >> seed >> str >> str >> start >> str >> str >> len;

  Num n = 0;
  while (seed.length() < start + len) {
    seed = extend(seed, ++n);
  }
  println("1: {}", seed.substr(start - 1 , len));

  return 0;
}
