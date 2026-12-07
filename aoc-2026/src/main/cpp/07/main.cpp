#include <cstdint>
#include <iostream>
#include <iterator>
#include <optional>
#include <regex>
#include <string>
#include <unordered_map>
#include "../utils.h"

using uint = std::uint32_t;

static const auto R_AT = std::regex("([A-Z]*) is at ([0-9+-]*),([0-9+-]*)");
static const auto R_FROM = std::regex("([A-Z]*) is ([0-9+-]*),([0-9+-]*) from ([A-Z]*)");
static const auto R_BETWEEN = std::regex("([A-Z]*) is between ([A-Z]*) and ([A-Z]*)");

struct Inst {
  string text;
  std::optional<Pos> pos;
};

using Map = std::unordered_map<string, Inst>;


static Pos
findPos(string label, Map &m) {
  auto it = m.find(label);
  if (it->second.pos) {
    return *it->second.pos;
  }
  const string& text = it->second.text;
  std::smatch match;
  if (std::regex_match(text, match, R_AT)) {
    return {std::stoi(match[2]), std::stoi(match[3])};
  }
  if (std::regex_match(text, match, R_FROM)) {
    return findPos(match[4], m) + Dir{std::stoi(match[2]), std::stoi(match[3])};
  }
  if (std::regex_match(text, match, R_BETWEEN)) {
    Pos p1 = findPos(match[2], m);
    Pos p2 = findPos(match[3], m);
    return {(p1.x + p2.x) / 2, (p1.y + p2.y) / 2};
  }
  abort();
}

int
main() {
  Map m;

  std::string line;
  while (std::getline(std::cin, line)) {
    string key = line.substr(0, line.find(' '));
    m[key] = {line};
  }
  
  Pos res1 = findPos("SHOVEL", m);
  println("1: {},{}", res1.x, res1.y);

  // ------------------------------------------------------------------------ //

  return 0;
}
