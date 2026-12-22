#include <sstream>
#include <functional>
#include "../utils.h"

using Num = int64_t;
using Values = std::vector<Num>;
using Ops = std::vector<char>;
using Precedences = std::unordered_map<char, int>;

static auto
pop(auto& stack) {
  auto res = stack.back();
  stack.pop_back();
  return res;
};

static Num
eval(char op, Num a, Num b) {
  switch (op) {
    case '+': return a + b;
    case '*': return a * b;
  }
  abort();
}

static Num
eval(const string& line, std::function<int(char)> prec = [](char op) { return 0; }) {
  Values vals;
  Ops ops;
  std::stringstream ss(line);
  char ch;
  while (ss >> ch) {
    switch (ch) {
      case '+': case '*':
        while (!ops.empty() && ops.back() != '(' && prec(ops.back()) >= prec(ch)) {
          vals.push_back(eval(pop(ops), pop(vals), pop(vals)));
        }
        ops.push_back(ch);
        break;
      case '(':
        ops.push_back(ch);
        break;
      case ')':
        for (char op = pop(ops); op != '('; op = pop(ops)) {
          vals.push_back(eval(op, pop(vals), pop(vals)));
        }
        break;
      default:
        vals.push_back(ch - '0');
        break;
    }
  }
  while (!ops.empty()) {
    vals.push_back(eval(pop(ops), pop(vals), pop(vals)));
  }
  return vals.back();
}

/* ------------------------------------------------------------------------ */

int
main() {
  Num res1{}, res2{};
  std::string line;
  while (std::getline(std::cin, line)) {
    res1 += eval(line);
    res2 += eval(line, [](char op) { return op == '+'; });
  }

  println("1: {}", res1);
  println("2: {}", res2);

  return 0;
}
