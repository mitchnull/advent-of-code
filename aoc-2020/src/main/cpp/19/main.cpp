#include <algorithm>
#include <cassert>
#include <iterator>
#include <regex>
#include <unordered_map>
#include "../utils.h"

using Num = int64_t;
using List = std::vector<string>;
using Lists = std::vector<List>;
using Rule = std::variant<char, List, Lists>;
using Rules = std::unordered_map<string, Rule>;

template<class... Ts>
struct overloads : Ts... { using Ts::operator()...; };

static string
rebuild(const Rules& rules, string k, int magicDepth = 0) {
  auto rebuildList = [&](const List& list) {
    return ranges::fold_left(list | views::transform([&](const string &k) { return rebuild(rules, k, magicDepth); }), "", std::plus<>{});
  };
  
  if (magicDepth > 0) {
    if (k == "8") {
      string r42 = rebuild(rules, "42", magicDepth);
      return r42 + "+";
    } else if (k == "11") {
      string r31 = rebuild(rules, "31", magicDepth);
      string r42 = rebuild(rules, "42", magicDepth);
      string res = r42 + r31;
      string tmp = res;
      for (int i = 0; i < magicDepth; ++i) {
        tmp = r42 + tmp + r31;
        res = res + "|" + tmp;
      }
      return "(" + res + ")";
    }
  }

  const auto visitor = overloads {
      [](char ch) {
        return string{ch};
      },
      [&](const List& list) {
        return rebuildList(list);
      },
      [&](const Lists& lists) {
        return "(" + rebuildList(lists[0]) + "|" + rebuildList(lists[1]) + ")";
      }
  };
  return std::visit(visitor, rules.at(k));
}

/* ------------------------------------------------------------------------ */

int
main() {
  std::regex singleRe("([0-9]+):(( [0-9]+)+)");
  std::regex doubleRe("([0-9]+):(( [0-9]+)+) [|](( [0-9]+)+)");
  std::regex termRe("([0-9]+): \"([a-z])\"");
  std::regex numsRe("([0-9]+)");
  string line;
  std::smatch m;
  Rules rules;
  while (std::getline(std::cin, line) && !line.empty()) {
    if (std::regex_match(line, m, doubleRe)) {
      Lists lists;
      for (int i : {2, 4}) {
        string nums = m[i].str();
        List list;
        for (auto it = std::sregex_iterator(nums.begin(), nums.end(), numsRe); it != std::sregex_iterator(); ++it) {
          list.push_back(it->str());
        }
        lists.push_back(list);
      }
      rules.emplace(m[1].str(), lists);
    } else if (std::regex_match(line, m, singleRe)) {
      string nums = m[2].str();
      List list;
      for (auto it = std::sregex_iterator(nums.begin(), nums.end(), numsRe); it != std::sregex_iterator(); ++it) {
        list.push_back(it->str());
      }
      rules.emplace(m[1].str(), list);
    } else if (std::regex_match(line, m, termRe)) {
      rules.emplace(m[1].str(), m[2].str().front());
    } else {
      println("no match: {}", line);
      abort();
    }
  }

  std::regex re1 = std::regex(rebuild(rules, "0"));
  std::regex re2 = std::regex(rebuild(rules, "0", 3));
  Num res1{}, res2{};
  while (std::getline(std::cin, line)) {
    if (std::regex_match(line, m, re1)) {
      ++res1;
    }
    if (std::regex_match(line, m, re2)) {
      ++res2;
    }
  }

  println("1: {}", res1);
  println("2: {}", res2);

  return 0;
}
