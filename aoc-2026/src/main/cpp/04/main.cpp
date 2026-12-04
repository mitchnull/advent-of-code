#include "../utils.h"

using Num = int32_t;

/* ------------------------------------------------------------------------ */

static Num
matches(string_view code, string pattern) {
  for (int p = 0; p < code.size(); p += pattern.size()) {
    for (int i = 0; i < pattern.size() && p + i < code.size(); ++i) {
      if (code[p + i] == '?' || code[p + i] == pattern[i]) {
        continue;
      } else if (pattern[i] == '?') {
        pattern[i] = code[p + i];
      } else {
        return false;
      }
    }
  }
  return true;
}

static Num
solve1(string_view code) {
  for (int i = 1; i < code.size(); ++i) {
    auto pattern = string(i, '?');
    if (matches(code, pattern)) {
      return i;
    }
  }
  return code.size();
}

int
main() {
  Num res1{};
  string line, line2;

  while (std::cin >> line) {
    res1 += solve1(line);
    line2 += line;
  }

  Num res2 = solve1(line2);

  println("1: {}", res1);
  println("2: {}", res2);

  return 0;
}
