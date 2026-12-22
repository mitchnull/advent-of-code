#include "../utils.h"
#include <algorithm>
#include <cassert>
#include <regex>
#include <unordered_map>

using Num = int64_t;
using Range = std::pair<Num, Num>;
using Fields = std::unordered_map<string, std::vector<Range>>;
using Ticket = std::vector<Num>;
using Tickets= std::vector<Ticket>;

static bool
isValid(Num v, const Range& r) {
  return (r.first <= v && v <= r.second);
}

static bool
isAnyValid(Num v, const std::vector<Range>& rs) {
  for (auto& r : rs) {
    if (isValid(v, r)) {
      return true;
    }
  }
  return false;
}

static bool
isAnyValid(Num v, const Fields& fields) {
  for (auto& [k, rs] : fields) {
    if (isAnyValid(v, rs)) {
      return true;
    }
  }
  return false;
}

static bool
isValid(const Fields& fields, const Tickets& tickets, const string& fn, int i) {
  for (auto& t : tickets) {
    if (!isAnyValid(t[i], fields.at(fn))) {
      return false;
    }
  }
  return true;
}

static std::vector<string>
findOrder(const Fields& fields, const Tickets& tickets) {
  auto fns = fields | views::transform(get<0>{}) | ranges::to<std::vector<string>>();
  std::vector<std::pair<string, std::vector<int>>> valids;
  for (int i = 0; i < fns.size(); ++i) {
    std::vector<int> vs;
    for (int j = 0; j < fns.size(); ++j) {
      if (isValid(fields, tickets, fns[i], j)) {
        vs.push_back(j);
      }
    }
    valids.emplace_back(fns[i], vs);
  }
  std::sort(valids.begin(), valids.end(), [](auto& a, auto& b) { return a.second.size() < b.second.size(); });
  for (int i = 0; i < valids.size(); ++i) {
    assert(valids[i].second.size() == 1);
    fns[valids[i].second.front()] = valids[i].first;
    for (int j = i + 1; j < valids.size(); ++j) {
      std::erase(valids[j].second, valids[i].second.front());
    }
  }
  return fns;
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
      if (!isAnyValid(v, fields)) {
        res1 += v;
      } else {
        t.push_back(v);
      }
    }
    if (t.size() == mt.size()) {
      tickets.push_back(std::move(t));
    }
  }
  println("1: {}", res1);

  auto fns = findOrder(fields, tickets);
  Num res2{1};
  for (int i = 0; i < mt.size(); ++i) {
    if (fns[i].starts_with("departure")) {
      res2 *= mt[i];
    }
  }
  println("2: {}", res2);

  return 0;
}
