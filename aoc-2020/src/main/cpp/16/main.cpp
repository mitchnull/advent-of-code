#include "../utils.h"
#include <regex>
#include <unordered_map>

using Num = int32_t;
using Fields = std::unordered_map<string, std::vector<std::pair<Num, Num>>>;
using Ticket = std::vector<Num>;
using Tickets= std::vector<Ticket>;

static bool
isValid(Num v, const Fields& fields) {
  for (auto& [k, rs] : fields) {
    for (auto& r : rs) {
      if (r.first <= v && v <= r.second) {
        return true;
      }
    }
  }
  return false;
}

/* ------------------------------------------------------------------------ */

int
main() {
  std::regex fieldRe("(.*): ([0-9]*)-([0-9]*) or ([0-9]*)-([0-9]*)");
  std::regex ticketRe("([0-9-]+)");
  string line;
  std::smatch m;
  Fields fields;
  while (std::getline(std::cin, line) && std::regex_match(line, m, fieldRe)) {
    fields[m[1]] ={std::make_pair(std::stoi(m[2]), std::stoi(m[3])), std::make_pair(std::stoi(m[4]), std::stoi(m[5]))};
  }
  std::getline(std::cin, line); // your ticket:
  std::getline(std::cin, line);
  Ticket mt;
  for (auto it = std::sregex_iterator(line.begin(), line.end(), ticketRe); it != std::sregex_iterator(); ++it) {
    mt.push_back(std::stoi(it->str()));
  }
  std::getline(std::cin, line); //
  std::getline(std::cin, line); // nearby tickets:
  Tickets tickets;
  Num res1{};
  while (std::getline(std::cin, line)) {
    Ticket t;
    for (auto it = std::sregex_iterator(line.begin(), line.end(), ticketRe); it != std::sregex_iterator(); ++it) {
      Num v = std::stoi(it->str());
      t.push_back(v);
      if (!isValid(v, fields)) {
        res1 += v;
      }
      tickets.push_back(std::move(t));
    }
  }

  println("1: {}", res1);

  return 0;
}
