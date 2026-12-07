#include <cstdint>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_map>
#include "../utils.h"

using uint = std::uint32_t;

static const auto R_AT = std::regex("([A-Z]*) is at ([0-9+-]*),([0-9+-]*)");
static const auto R_FROM = std::regex("([A-Z]*) is ([0-9+-]*),([0-9+-]*) from ([A-Z]*)");
static const auto R_BETWEEN = std::regex("([A-Z]*) is between ([A-Z]*) and ([A-Z]*)");

using Map = std::unordered_map<string, Pos>;
using V = std::vector<string>;

bool
process(string text, Map& m) {
  std::smatch match;
  // println("### processing {}", text);
  if (std::regex_match(text, match, R_AT)) {
    m[match[1]] = {std::stoi(match[2]), std::stoi(match[3])};
    return true;
  } else if (std::regex_match(text, match, R_FROM)) {
    if (auto it = m.find(match[4]); it != m.end()) {
      m[match[1]] = it->second + Dir{std::stoi(match[2]), std::stoi(match[3])};
      return true;
    } else if (auto it = m.find(match[1]); it != m.end()) {
      m[match[4]] = it->second - Dir{std::stoi(match[2]), std::stoi(match[3])};
      return true;
    }
  } else if (std::regex_match(text, match, R_BETWEEN)) {
    auto it1 = m.find(match[1]);
    auto it2 = m.find(match[2]);
    auto it3 = m.find(match[3]);
    if (it2 != m.end() && it3 != m.end()) {
      m[match[1]] = {(it2->second.x + it3->second.x) / 2, (it2->second.y + it3->second.y) / 2};
      return true;
    } else if (it1 != m.end() && it3 != m.end()) {
      m[match[2]] = {2 * it1->second.x - it3->second.x, 2 * it1->second.y - it3->second.y};
      return true;
    } else if (it1 != m.end() && it2 != m.end()) {
      m[match[3]] = {2 * it1->second.x - it2->second.x, 2 * it1->second.y - it2->second.y};
      return true;
    }
  }
  return false;
}

int
main() {
  Map m;

  V lines;
  std::string line;
  while (std::getline(std::cin, line)) {
    lines.push_back(line);
  }

  bool changed = true;
  while (changed && !lines.empty() && (!m.contains("SHOVEL") || !m.contains("X"))) {
    changed = false;
    for (auto it = lines.begin(); it != lines.end(); ) {
      if (process(*it, m)) {
        changed = true;
        lines.erase(it);
      } else {
        ++it;
      }
    }
  }
  println("### lines: {}, SHOVEL: {}, X: {}", lines.size(), m.contains("SHOVEL"), m.contains("X"));
  
  Pos res1 = m["SHOVEL"];
  println("1: {},{}", res1.x, res1.y);

  for (auto [k, v] : m) {
    println("{}: {}", k, v);
  }

  Pos res2 = m["X"];
  println("2: {},{}", res2.x, res2.y);

  return 0;
}
