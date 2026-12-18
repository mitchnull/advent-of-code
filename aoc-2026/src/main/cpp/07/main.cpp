#include <iostream>
#include <numeric>
#include <regex>
#include <string>
#include <unordered_map>
#include <valarray>
#include "../utils.h"

static const auto R_AT = std::regex("([A-Z]*) is at ([0-9+-]*),([0-9+-]*)");
static const auto R_FROM = std::regex("([A-Z]*) is ([0-9+-]*),([0-9+-]*) from ([A-Z]*)");
static const auto R_BETWEEN = std::regex("([A-Z]*) is between ([A-Z]*) and ([A-Z]*)");

using Num = std::int64_t;
using Idxs = std::unordered_map<string, int>;
using VA = std::valarray<Num>;
using Mat = std::vector<VA>;

static void
degauss(Mat &g, std::vector<int>& order) {
  for (int i = 0; i < g.size();) {
    if (g[i][i] == 0) {
      for (int k = i + 1; k < g.front().size() - 1; ++k) {
        if (g[i][k] != 0) {
          for (int j = 0; j < g.size(); ++j) {
            std::swap(g[j][i], g[j][k]);
          }
          std::swap(order[i], order[k]);
          break;
        }
      }
    }
    if (g[i][i] == 0) {
      g.erase(g.begin() + i);
      continue;
    }
    for (int j = i + 1; j < g.size(); ++j) {
      if (g[j][i] != 0) {
        int lcm = std::lcm(g[j][i], g[i][i]);
        g[j] = g[j] * (lcm / g[j][i]) - g[i] * (lcm / g[i][i]);
      }
    }
    ++i;
  }
  for (int i = g.size() - 1; i > 0; --i) {
    for (int j = i - 1; j >= 0; --j) {
      if (g[j][i] != 0) {
        int lcm = std::lcm(g[j][i], g[i][i]);
        g[j] = g[j] * (lcm / g[j][i]) - g[i] * (lcm / g[i][i]);
      }
    }
  }
}

static int
idx(Idxs &idxs, const string& key) {
  if (auto it = idxs.find(key); it != idxs.end()) {
    return it->second;
  }
  return idxs[key] = idxs.size();
}

static Pos
findResult(const Mat& mat, const std::vector<int>& order, const Idxs& idxs, const string& key) {
  int i = ranges::find(order, idxs.at(key)) - order.begin();
  return {static_cast<int>(mat[i][idxs.size()] / mat[i][i]), static_cast<int>(mat[i][idxs.size() + 1] / mat[i][i])};
}

int
main() {
  Idxs idxs;
  std::string line;
  std::vector<std::vector<std::pair<int, int>>> eqs;
  std::vector<Pos> ps;
  std::smatch match;
  while (std::getline(std::cin, line)) {
    if (std::regex_match(line, match, R_AT)) {
      eqs.push_back({{1, idx(idxs, match[1])}});
      ps.emplace_back(std::stoi(match[2]), std::stoi(match[3]));
    } else if (std::regex_match(line, match, R_FROM)) {
      eqs.push_back({{1, idx(idxs, match[1])}, {-1, idx(idxs, match[4])}});
      ps.emplace_back(std::stoi(match[2]), std::stoi(match[3]));
    } else if (std::regex_match(line, match, R_BETWEEN)) {
      eqs.push_back({{2, idx(idxs, match[1])}, {-1, idx(idxs, match[2])}, {-1, idx(idxs, match[3])}});
      ps.emplace_back(0, 0);
    }
  }

  int N = idxs.size();
  Mat mat;
  for (int i = 0; i < eqs.size(); ++i) {
    VA va = VA(N + 2);
    for (auto c : eqs[i]) {
      va[c.second] = c.first;
    }
    va[N] = ps[i].x;
    va[N + 1] = ps[i].y;
    mat.push_back(va);
  }
  auto order = views::iota(0) | views::take(idxs.size()) | ranges::to<std::vector<int>>();
  degauss(mat, order);

  Pos res1 = findResult(mat, order, idxs, "SHOVEL");
  Pos res2 = findResult(mat, order, idxs, "X");

  println("1: {},{}", res1.x, res1.y);
  println("2: {},{}", res2.x, res2.y);

  return 0;
}
