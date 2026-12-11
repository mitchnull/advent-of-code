#include <iostream>
#include <regex>
#include <string>
#include "../utils.h"

using Num = std::int64_t;

static const auto R_ADD_IF = std::regex("acc = acc [+] ([0-9+-]*) if acc ([<>]) ([0-9+-]*)");
static const auto R_ADD = std::regex("acc = acc [+] ([0-9+-]*)");
static const auto R_SUB_IF = std::regex("acc = ([0-9+-]*) - acc if acc ([<>]) ([0-9+-]*)");
static const auto R_SUB = std::regex("acc = ([0-9+-]*) - acc");

static Num
eval(Num acc, const string& line) {
  std::smatch m;
  if (std::regex_match(line, m, R_ADD_IF)) {
    if (m[2] == '<') {
      return acc < std::stol(m[3]) ? acc + std::stol(m[1]) : acc;
    } else {
      return acc > std::stol(m[3]) ? acc + std::stol(m[1]) : acc;
    }
  } else if (std::regex_match(line, m, R_ADD)) {
    return acc + std::stol(m[1]);
  } else if (std::regex_match(line, m, R_SUB_IF)) {
    if (m[2] == '<') {
      return acc < std::stol(m[3]) ? std::stol(m[1]) - acc : acc;
    } else {
      return acc > std::stol(m[3]) ? std::stol(m[1]) - acc : acc;
    }
  } else if (std::regex_match(line, m, R_SUB)) {
    return std::stol(m[1]) - acc;
  }
  println("@@@ fail: {}", line);
  abort();
}

int
main() {
  Num res1 = 2026;
  string line;
  while (std::getline(std::cin, line)) {
    res1 = eval(res1, line);
  }
  println("1: {}", res1);

  return 0;
}
