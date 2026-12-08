#include <cstdint>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_map>
#include <z3++.h>
#include "../utils.h"

using uint = std::uint32_t;

static const auto R_AT = std::regex("([A-Z]*) is at ([0-9+-]*),([0-9+-]*)");
static const auto R_FROM = std::regex("([A-Z]*) is ([0-9+-]*),([0-9+-]*) from ([A-Z]*)");
static const auto R_BETWEEN = std::regex("([A-Z]*) is between ([A-Z]*) and ([A-Z]*)");

using Map = std::unordered_map<string, Pos>;
using V = std::vector<string>;
using Exprs = std::unordered_map<string, z3::expr>;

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

static z3::expr
create(z3::context& ctx, Exprs& exprs, string_view label, string_view coord) {
  auto name = std::format("{}_{}", label, coord);
  if (auto it = exprs.find(name); it != exprs.end()) {
    return it->second;
  }
  z3::expr e = ctx.real_const(name.c_str());
  println("(declare-const {}_{} Real)", label, coord);
  exprs.emplace(name, e);
  return e;
}

static Pos
solve2(const V& lines) {
  z3::context ctx;
  z3::solver s{ctx};

  Exprs exprs;

  std::smatch match;
  for (const auto& text : lines) {
    if (std::regex_match(text, match, R_AT)) {
      z3::expr x = create(ctx, exprs, match[1].str(), "x");
      z3::expr y = create(ctx, exprs, match[1].str(), "y");
      s.add(x == std::stoi(match[2]));
      println("(assert (= {}_x {}))", match[1].str(), std::stoi(match[2]));
      s.add(y == std::stoi(match[3]));
      println("(assert (= {}_y {}))", match[1].str(), std::stoi(match[3]));
    } else if (std::regex_match(text, match, R_FROM)) {
      z3::expr x = create(ctx, exprs, match[1].str(), "x");
      z3::expr y = create(ctx, exprs, match[1].str(), "y");
      z3::expr fx = create(ctx, exprs, match[4].str(), "x");
      z3::expr fy = create(ctx, exprs, match[4].str(), "y");
      s.add(x == fx + std::stoi(match[2]));
      println("(assert (= {}_x (+ {}_x {})))", match[1].str(), match[4].str(), std::stoi(match[2]));
      s.add(y == fy + std::stoi(match[3]));
      println("(assert (= {}_y (+ {}_y {})))", match[1].str(), match[4].str(), std::stoi(match[3]));
    } else if (std::regex_match(text, match, R_BETWEEN)) {
      z3::expr x = create(ctx, exprs, match[1].str(), "x");
      z3::expr y = create(ctx, exprs, match[1].str(), "y");
      z3::expr x2 = create(ctx, exprs, match[2].str(), "x");
      z3::expr y2 = create(ctx, exprs, match[2].str(), "y");
      z3::expr x3 = create(ctx, exprs, match[3].str(), "x");
      z3::expr y3 = create(ctx, exprs, match[3].str(), "y");
      s.add(x == (x2 + x3) / 2);
      println("(assert (= {}_x (/ (+ {}_x {}_x) 2)))", match[1].str(), match[2].str(), match[3].str());
      s.add(y == (y2 + y3) / 2);
      println("(assert (= {}_y (/ (+ {}_y {}_y) 2)))", match[1].str(), match[2].str(), match[3].str());
    }
  }
  println("(check-sat)");
  println("(get-value (X_x X_y))");
  s.check();
  z3::expr x = exprs.find("A_x")->second;
  z3::expr y = exprs.find("A_y")->second;
  auto model = s.get_model();
  std::cout << "### x: " << model.eval(x).as_int64() << "\n";
  std::cout << "### y: " << model.eval(y).as_int64() << "\n";
  return Pos{(int)model.eval(x).as_int64(), (int)model.eval(y).as_int64()};
}

int
main() {
  V lines;
  std::string line;
  while (std::getline(std::cin, line)) {
    lines.push_back(line);
  }

  // Pos res1 = m["SHOVEL"];
  // println("1: {},{}", res1.x, res1.y);

  Pos res2 = solve2(lines);
  println("2: {},{}", res2.x, res2.y);

  return 0;
}
