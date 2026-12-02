#include "../utils.h"

using Num = int64_t;

/* ------------------------------------------------------------------------ */

#define WPD "roygbv"
static constexpr const char *WP = WPD;
static constexpr const int N = sizeof(WPD) - 1;

using Map = std::unordered_map<char, int>;

static char
getWp(int idx) {
  return WP[(idx + N) % N];
}

static int
idx(char c, int from) {
  for (int i = 0; ; ++i) {
    if (getWp(from + i) == c) {
      return i;
    }
  }
}

static int
dist(char from, char to) {
  return idx(to, idx(from, 0) + 1) + 1;
}

int
main() {
  std::string path;
  std::cin >> path;
  Num res1{}, res2{};
  Map counts;

  char p = 'r';
  for (char n: path) {
    res1 += dist(p, n);
    ++counts[n];
    p = n;
  }

  p = 'r';
  for (int i = 0; i < path.size(); ++i) {
    for (int ii = idx(p, 0); ; --ii) {
      char n = getWp(ii);
      if (counts[n] > 0) {
        --counts[n];
        res2 += dist(p, n);
        p = n;
        break;
      }
    }
  }

  println("1: {}", res1);
  println("2: {}", res2);

  return 0;
}
