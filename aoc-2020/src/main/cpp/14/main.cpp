#include "../utils.h"
#include <numeric>
#include <regex>
#include <unordered_map>

using Num = uint64_t;
using Mem = std::unordered_map<Num, Num>;

static std::pair<Num, Num>
parseMask(sv m) {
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

/* ------------------------------------------------------------------------ */

int
main() {
  Mem mem;
  string line;
  Num ma{}, mo{};
  std::regex re("([0-9-]+)");
  while (std::getline(std::cin, line)) {
    if (line.starts_with("mask = ")) {
      std::tie(ma, mo) = parseMask(line.substr(sizeof("mask = ") - 1));
    } else {
      auto it = std::sregex_iterator(line.begin(), line.end(), re);
      auto addr = std::stol(it->str());
      auto v = std::stoi((++it)->str());
      mem[addr] = (v & ma) | mo;
    }
  }
  std::println("1: {}", std::transform_reduce(mem.begin(), mem.end(), Num{0}, std::plus<>{}, get<1>{}));

  return 0;
}
