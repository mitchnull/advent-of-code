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
repl(Num n, char from, char to) {
  std::stringstream ss;
  ss << n;
  string s;
  ss >> s;
  std::replace(s.begin(), s.end(), from, to);
  ss.clear();
  ss << s;
  ss >> n;
  return n;
}

static F
parse(string_view op) {
  switch (op[1]) {
    case '*': {
      int m = op[2] - '0';
      return [=](Num n) { return n * m; };
    }
    case '/': {
      int m = op[2] - '0';
      return [=](Num n) { return n / m; };
    }
    case 'o': {
      return ::octo;
    }
    case 'b': {
      return [](Num n) { return n / 10; };
    }
  }
  if (op[2] == '-') {
    char f = op[1];
    char t = op[4];
    return [=](Num n) { return repl(n, f, t); };
  } else {
    int m = op[1] - '0';
    return [=](Num n) { return n * 10 + m; };
  }
}

static void
eval1(Num n, const V& v, int d, M& m) {
  m.insert(n);
  if (d <= 0) {
    return;
  }
  for (const auto &op : v) {
    eval1(op(n), v, d - 1, m);
  }
}

static void
eval2(Num n, const V& v, M& m) {
  if (n > 9999 || !m.insert(n).second) {
    return;
  }
  for (const auto &op : v) {
    eval2(op(n), v, m);
  }
}

int
main() {
  V v;
  string op;
  while (std::cin >> op) {
    v.push_back(parse(op));
  }

  M m;
  eval1(0, v, 3, m);
  Num res1 = std::accumulate(m.begin(), m.end(), 0);

  m.clear();
  eval2(0, v, m);
  Num res2 = std::accumulate(m.begin(), m.end(), 0);

  println("1: {}", res1);
  println("2: {}", res2);

  return 0;
}
