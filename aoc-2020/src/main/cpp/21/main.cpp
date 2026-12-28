#include <algorithm>
#include <deque>
#include <numeric>
#include <unordered_set>
#include "../utils.h"

using Num = int64_t;
using Strings = std::unordered_set<string>;
using Pair = std::pair<Strings, Strings>;
using Pairs = std::vector<Pair>;
using Q = std::deque<string>;

static Strings
intersect(const Strings& a, const Strings& b) {
  Strings res;
  ranges::copy_if(a, std::inserter(res, res.end()), [&](auto s) { return b.contains(s); });
  return res;
}

/* ------------------------------------------------------------------------ */

int
main() {
  string str;
  Pairs foods;
  Strings allergs;
  Strings ingreds;
  while (std::cin) {
    Strings ingred, allerg;
    while (std::cin >> str && str != "(contains") {
      ingred.insert(str);
    }
    while (std::cin >> str && str.back() != ')') {
      allerg.insert(str.substr(0, str.size() - 1));
    }
    if (!std::cin) {
      break;
    }
    allerg.insert(str.substr(0, str.size() - 1));
    ranges::copy(allerg, std::inserter(allergs, allergs.end()));
    ranges::copy(ingred, std::inserter(ingreds, ingreds.end()));
    foods.push_back(std::make_pair(std::move(ingred), std::move(allerg)));
  }
  println("@@@ foods: {}", foods);
  println("@@@ allAllergs: {}", allergs);
  println("@@@ {}", allergs | views::transform([&](auto s) {
        auto v = foods | views::filter([&](auto &f) { return ranges::find(f.second, s) != f.second.end(); }) | views::transform([](auto& f) { return f.second.size(); });
        return std::make_tuple(s,
          std::transform_reduce(foods.begin(), foods.end(), 0, std::plus<>{}, [&](auto& f) { return ranges::find(f.second, s) != f.second.end(); }),
          *ranges::min_element(v)); }));
  std::vector<std::pair<string, Strings>> mapping;
  for (auto allerg : allergs) {
    auto v = foods | views::filter([&](auto &f) { return f.second.contains(allerg); }) | views::transform(get<0>());
    auto s = std::reduce(std::next(v.begin()), v.end(), v.front(), ::intersect);
    println("@@@ {} -> {}", allerg, s);
    mapping.emplace_back(allerg, s);
  }
  Q q(std::from_range, mapping | views::filter([](auto &e) { return e.second.size() == 1; }) | views::transform([](auto& e) { return *e.second.begin(); }));
  while (!q.empty()) {
    string allerg = q.front();
    q.pop_front();
    for (auto& [k, v] : mapping) {
      if (v.size() > 1 && v.erase(allerg) && v.size() == 1) {
        q.push_back(*v.begin());
      }
    }
  }
  ranges::sort(mapping, [](auto& a, auto& b) { return a.first < b.first; });
  Strings knowns(std::from_range, mapping | views::transform([](auto& e) { return *e.second.begin(); }));
  println("@@@ mapping: {}, knowns: {}", mapping, knowns);
  println("1: {}", ranges::fold_left(foods | views::transform([&](auto& f) { return ranges::count_if(f.first, [&](auto i) { return !knowns.contains(i); }); }), Num{}, std::plus<>{}));
  println("2: {:s}", mapping | views::transform([](auto& e) { return *e.second.begin(); }) | views::join_with(','));
  return 0;
}
