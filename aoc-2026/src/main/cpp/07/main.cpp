#include <iostream>
#include <regex>
#include <string>
#include <unordered_map>
#include <z3++.h>
#include "../utils.h"

using Exprs = std::unordered_map<string, z3::expr>;

static const auto R_AT = std::regex("([A-Z]*) is at ([0-9+-]*),([0-9+-]*)");
static const auto R_FROM = std::regex("([A-Z]*) is ([0-9+-]*),([0-9+-]*) from ([A-Z]*)");
static const auto R_BETWEEN = std::regex("([A-Z]*) is between ([A-Z]*) and ([A-Z]*)");

static z3::expr
expr(z3::context& ctx, Exprs& exprs, string_view label, string_view coord) {
  string name = std::format("{}_{}", label, coord);
  if (auto it = exprs.find(name); it != exprs.end()) {
    return it->second;
  }
  z3::expr e = ctx.real_const(name.c_str());
  exprs.emplace(name, e);
  return e;
}

int
main() {
  z3::context ctx;
  z3::solver s{ctx};
  Exprs exprs;
  std::smatch match;
  string text;
  while (std::getline(std::cin, text)) {
    if (std::regex_match(text, match, R_AT)) {
      z3::expr x = expr(ctx, exprs, match[1].str(), "x");
      z3::expr y = expr(ctx, exprs, match[1].str(), "y");
      s.add(x == std::stoi(match[2]));
      s.add(y == std::stoi(match[3]));
    } else if (std::regex_match(text, match, R_FROM)) {
      z3::expr x = expr(ctx, exprs, match[1].str(), "x");
      z3::expr y = expr(ctx, exprs, match[1].str(), "y");
      z3::expr fx = expr(ctx, exprs, match[4].str(), "x");
      z3::expr fy = expr(ctx, exprs, match[4].str(), "y");
      s.add(x == fx + std::stoi(match[2]));
      s.add(y == fy + std::stoi(match[3]));
    } else if (std::regex_match(text, match, R_BETWEEN)) {
      z3::expr x = expr(ctx, exprs, match[1].str(), "x");
      z3::expr y = expr(ctx, exprs, match[1].str(), "y");
      z3::expr x2 = expr(ctx, exprs, match[2].str(), "x");
      z3::expr y2 = expr(ctx, exprs, match[2].str(), "y");
      z3::expr x3 = expr(ctx, exprs, match[3].str(), "x");
      z3::expr y3 = expr(ctx, exprs, match[3].str(), "y");
      s.add(x == (x2 + x3) / 2);
      s.add(y == (y2 + y3) / 2);
    }
  }
  s.check();
  z3::model model = s.get_model();
  println("1: {},{}", model.eval(expr(ctx, exprs, "SHOVEL", "x")).as_int64(), model.eval(expr(ctx, exprs, "SHOVEL", "y")).as_int64());
  println("2: {},{}", model.eval(expr(ctx, exprs, "X", "x")).as_int64(), model.eval(expr(ctx, exprs, "X", "y")).as_int64());

  return 0;
}
