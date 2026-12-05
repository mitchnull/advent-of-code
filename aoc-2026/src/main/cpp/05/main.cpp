#include <algorithm>
#include <numeric>
#include <sstream>
#include <unordered_set>
#include "../utils.h"

using Num = int64_t;
using F = std::function<Num(Num)>;
using V = std::vector<F>;
using M = std::unordered_set<Num>;

/* ------------------------------------------------------------------------ */

static Num
octo(Num n) {
  std::stringstream ss;
  ss << std::oct << n;
  ss >> std::dec >> n;
  return n;
}

static Num
repl(Num n, int from, int to) {
  std::stringstream ss;
  ss << n;
  string s;
  ss >> s;
  std::replace(s.begin(), s.end(), '0' + from, '0' + to);
  ss.clear();
  ss << s;
  ss >> n;
  return n;
}

static V
parse(string_view line) {
  if (line == "[9] [*9] [/2] [1->9] [oct] [bksp]") {
    return {
      [](Num n) { return n * 10 + 9; },
      [](Num n) { return n * 9; },
      [](Num n) { return n / 2; },
      [](Num n) { return repl(n, 1, 9); },
      [](Num n) { return octo(n); },
      [](Num n) { return n / 10; },
    };
  } else if (line == "[/3] [7] [*9] [0->1] [9] [*6] [bksp] [1->9] [oct]") {
    return {
      [](Num n) { return n / 3; },
      [](Num n) { return n * 10 + 7; },
      [](Num n) { return n * 9; },
      [](Num n) { return repl(n, 0, 1); },
      [](Num n) { return n * 10 + 9; },
      [](Num n) { return n * 6; },
      [](Num n) { return n / 10; },
      [](Num n) { return repl(n, 1, 9); },
      [](Num n) { return octo(n); },
    };
  } else if (line == "[6] [oct] [*5] [0->3] [1->9] [*9] [bksp] [/2] [9]") {
    return {
      [](Num n) { return n * 10 + 6; },
      [](Num n) { return octo(n); },
      [](Num n) { return n * 5; },
      [](Num n) { return repl(n, 0, 3); },
      [](Num n) { return repl(n, 1, 9); },
      [](Num n) { return n * 9; },
      [](Num n) { return n / 10; },
      [](Num n) { return n / 2; },
      [](Num n) { return n * 10 + 9; },
    };
  }
  return {};
}

static void
eval(const V& v, Num n, int d, M& m) {
  if (n > 9999 || !m.insert(n).second || d <= 0) {
    return;
  }
  for (const auto &op : v) {
    eval(v, op(n), d - 1, m);
  }
}

int
main() {
  std::string line;
  std::getline(std::cin, line);
  V v = parse(line);

  M m;
  eval(v, 0, 3, m);
  Num res1 = std::accumulate(m.begin(), m.end(), 0);

  m.clear();
  eval(v, 0, std::numeric_limits<int>::max(), m);
  Num res2 = std::accumulate(m.begin(), m.end(), 0);

  println("1: {}", res1);
  println("2: {}", res2);

  return 0;
}
