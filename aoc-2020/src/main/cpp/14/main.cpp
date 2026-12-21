#include "../utils.h"
#include <algorithm>
#include <numeric>
#include <regex>
#include <unordered_map>

using Num = uint64_t;
using Mem = std::unordered_map<Num, Num>;
using CompMem = std::vector<std::pair<string, Num>>;

static std::pair<Num, Num>
parseMask(string_view m) {
  Num ma = 0, mo = 0;
  for (auto b : m) {
    mo <<= 1;
    ma <<= 1;
    switch (b) {
      case '1': mo |= 1; break;
      case 'X': ma |= 1; break;
    }
  }
  return {ma, mo};
}

static bool
matches(string_view pattern, string_view a) {
  for (int i = 0; i < pattern.size(); ++i) {
    if (pattern[i] != 'X' && a[i] != 'X' && a[i] != pattern[i]) {
      return false;
    }
  }
  return true;
}

static void
update(CompMem& cm, string mask, Num addr, Num v) {
  for (int i = 0; i < mask.size(); ++i) {
    mask[i] = mask[i] != '0' ? mask[i] : '0' + ((addr & (1L << (mask.size() - i - 1))) != 0);
  }
  for (int i = 0; i < mask.size(); ++i) {
    if (mask[i] != 'X') {
      for (int j = 0, e = cm.size(); j != e; ++j) {
        auto& p = cm[j];
        if (!matches(p.first, mask)) {
          continue;
        }
        if (p.first[i] == 'X') {
          p.first[i] = '0';
          auto pp = p;
          pp.first[i] = '1';
          cm.push_back(pp);
        }
      }
    }
  }
  cm.erase(std::remove_if(cm.begin(), cm.end(), [&](auto p) { return matches(mask, p.first); }), cm.end());
  cm.emplace_back(mask, v);
}

/* ------------------------------------------------------------------------ */

int
main() {
  Mem mem;
  string line;
  string mask = "000000000000000000000000000000000000";
  Num ma{}, mo{};
  std::regex re("([0-9-]+)");
  CompMem cm;
  while (std::getline(std::cin, line)) {
    if (line.starts_with("mask = ")) {
      mask = line.substr(sizeof("mask = ") - 1);
      std::tie(ma, mo) = parseMask(mask);
    } else {
      auto it = std::sregex_iterator(line.begin(), line.end(), re);
      auto addr = std::stol(it->str());
      auto v = std::stoi((++it)->str());
      mem[addr] = (v & ma) | mo;
      update(cm, mask, addr, v);
    }
  }
  std::println("1: {}", std::transform_reduce(mem.begin(), mem.end(), Num{0}, std::plus<>{}, get<1>{}));
  std::println("2: {}", std::transform_reduce(cm.begin(), cm.end(), Num{0}, std::plus<>{}, [](auto p) { return (1L << std::count(p.first.begin(), p.first.end(), 'X')) * p.second; }));

  return 0;
}
