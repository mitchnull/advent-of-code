#include <algorithm>
#include <numeric>
#include <regex>
#include <string>
#include "../utils.h"

using Num = std::int64_t;
using Range = std::pair<Num, Num>;
using Ranges = std::vector<Range>;

static const auto R_ADD_IF = std::regex("acc = acc [+] ([0-9+-]*) if acc ([<>]) ([0-9+-]*)");
static const auto R_ADD = std::regex("acc = acc [+] ([0-9+-]*)");
static const auto R_SUB_IF = std::regex("acc = ([0-9+-]*) - acc if acc ([<>]) ([0-9+-]*)");
static const auto R_SUB = std::regex("acc = ([0-9+-]*) - acc");

static Num
eval(Num acc, const string& line) {
  std::smatch m;
  if (std::regex_match(line, m, R_ADD_IF)) {
    if (m[2] == '<') {
      return acc < std::stol(m[3]) ? acc + std::stol(m[1]) : acc;
    } else {
      return acc > std::stol(m[3]) ? acc + std::stol(m[1]) : acc;
    }
  } else if (std::regex_match(line, m, R_ADD)) {
    return acc + std::stol(m[1]);
  } else if (std::regex_match(line, m, R_SUB_IF)) {
    if (m[2] == '<') {
      return acc < std::stol(m[3]) ? std::stol(m[1]) - acc : acc;
    } else {
      return acc > std::stol(m[3]) ? std::stol(m[1]) - acc : acc;
    }
  } else if (std::regex_match(line, m, R_SUB)) {
    return std::stol(m[1]) - acc;
  }
  abort();
}

// acc = acc + 10 if acc < 15
// 
// thr: 15, (25)
// 30 -> 30 (n), if n >= thr && n - diff >= thr
// 20 -> 10 (n - diff), 20 (n), if n => thr && n - diff < thr
// 10 -> 0 (n - diff), if n < thr && n - diff < thr
// 0 -> -10
// 
// acc = acc + -10 if acc < 15
// thr: 15 (5)
// 30 -> 30 
// 20 -> 20
// 10 -> drop (n < thr && n - diff >= thr
// 0 -> 10
// 
// if (n - diff < thr) -> n - diff
// if (n >= thr) -> n
// 

// static constexpr auto lt = [](Num a, Num b) { return a < b; };
// static constexpr auto gt = [](Num a, Num b) { return a > b; };

static void
insert(Ranges& rs, Range r) {
  if (r.first > r.second) {
    std::swap(r.first, r.second);
  }
  auto it = std::lower_bound(rs.begin(), rs.end(), r, [](auto r1, auto r2) { return r1.first < r2.first; });
  it = rs.insert(std::lower_bound(rs.begin(), rs.end(), r, [](auto r1, auto r2) { return r1.first < r2.first; }), r);
  if (it != rs.begin() && std::prev(it)->second + 1 >= r.first) {
    --it;
    it->second = std::max(r.second, it->second);
  }
  for (auto jt = std::next(it); jt != rs.end() && jt->first <= it->second + 1; jt = rs.erase(jt)) {
    it->second = std::max(it->second, jt->second);
  }
  // println("@@@ ins: {} ", r);
}

static Ranges
reval(const Ranges& rs, const string& line) {
  // print("@@@ reval: {}, {} -> ", rs, line);
  Ranges res;
  std::smatch m;
  if (std::regex_match(line, m, R_ADD_IF)) {
    Num diff = std::stol(m[1]);
    Num thr = std::stol(m[3]);
    if (m[2] == '<') {
      for (Range r : rs) {
        if (r.first - diff < thr) {
          insert(res, Range{r.first - diff, std::min(r.second - diff, thr - 1)});
        }
        if (r.second >= thr) {
          insert(res, Range{std::max(r.first, thr), r.second});
        }
      }
    } else {
      for (Range r : rs) {
        if (r.second - diff > thr) {
          insert(res, Range{std::max(r.first - diff, thr + 1), r.second - diff});
        }
        if (r.first <= thr) {
          insert(res, Range{r.first, std::min(r.second, thr)});
        }
      }
    }
  } else if (std::regex_match(line, m, R_ADD)) {
    Num diff = std::stol(m[1]);
    std::transform(rs.begin(), rs.end(), std::back_inserter(res), [&](auto r) { return std::make_pair(r.first - diff, r.second - diff); });
  } else if (std::regex_match(line, m, R_SUB_IF)) {
    Num diff = std::stol(m[1]);
    Num thr = std::stol(m[3]);
    if (m[2] == '<') {
      for (Range r : rs) {
        if (diff - r.second < thr) {
          insert(res, {diff - r.second, std::min(diff - r.first, thr - 1)});
        }
        if (r.second >= thr) {
          insert(res, {std::max(r.first, thr), r.second});
        }
      }
    } else {
      for (Range r : rs) {
        if (diff - r.first > thr) {
          insert(res, {std::max(diff - r.second, thr + 1), diff - r.first});
        }
        if (r.first <= thr) {
          insert(res, {r.first, std::min(r.second, thr)});
        }
      }
    }
  } else if (std::regex_match(line, m, R_SUB)) {
    Num diff = std::stol(m[1]);
    for (auto r : rs) {
      insert(res, std::make_pair(diff - r.second, diff - r.first));
    }
  }
  // println("@@@ result: {}", res);
  return res;
}

static Ranges
reval1(const Ranges& rs, const string& line) {
  // print("@@@ REVAL: {}, {} -> ", rs, line);
  Ranges res;
  std::smatch m;
  if (std::regex_match(line, m, R_ADD_IF)) {
    Num diff = std::stol(m[1]);
    Num thr = std::stol(m[3]);
    if (m[2] == '<') {
      for (Range r : rs) {
        for (Num n = r.first; n <= r.second; ++n) {
          if (n - diff < thr) {
            insert(res, Range{n - diff, n - diff});
          }
          if (n >= thr) {
            insert(res, Range{n, n});
          }
        }
      }
    } else {
      for (Range r : rs) {
        for (Num n = r.first; n <= r.second; ++n) {
          if (n - diff > thr) {
            insert(res, Range{n - diff, n - diff});
          }
          if (n <= thr) {
            insert(res, Range{n, n});
          }
        }
      }
    }
  } else if (std::regex_match(line, m, R_ADD)) {
    Num diff = std::stol(m[1]);
    std::transform(rs.begin(), rs.end(), std::back_inserter(res), [&](auto r) { return std::make_pair(r.first - diff, r.second - diff); });
  } else if (std::regex_match(line, m, R_SUB_IF)) {
    Num diff = std::stol(m[1]);
    Num thr = std::stol(m[3]);
    if (m[2] == '<') {
      for (Range r : rs) {
        for (Num n = r.first; n <= r.second; ++n) {
          if (diff - n < thr) {
            insert(res, {diff - n, diff - n});
          }
          if (n >= thr) {
            insert(res, {n, n});
          }
        }
      }
    } else {
      for (Range r : rs) {
        for (Num n = r.first; n <= r.second; ++n) {
          if (diff - n > thr) {
            insert(res, {diff - n, diff - n});
          }
          if (n <= thr) {
            insert(res, {n, n});
          }
        }
      }
    }
  } else if (std::regex_match(line, m, R_SUB)) {
    Num diff = std::stol(m[1]);
    for (auto r : rs) {
      insert(res, std::make_pair(diff - r.second, diff - r.first));
    }
  }
  // println("@@@ result: {}", res);
  return res;
}



int
main() {
  Num res1 = 2026;
  string line;
  std::vector<string> lines;
  while (std::getline(std::cin, line)) {
    lines.push_back(line);
    res1 = eval(res1, line);
  }
  println("1: {}", res1);


  for (Ranges r: {/*Ranges{{0, 10}}, Ranges{{-10, 0}}, Ranges{{10, 20}},*/ Ranges{{-100, 100}}}) {
    reval(r, "acc = 10 - acc if acc > 10");
    reval1(r, "acc = 10 - acc if acc > 10");
  }
  // abort();

  Ranges rs{{2026, 2026}};
  for (auto it = lines.rbegin(); it != lines.rend(); ++it) {
    rs = reval(rs, *it);
  }
  println("2: {}", std::transform_reduce(rs.begin(), rs.end(), Num{}, std::plus<>{}, [](auto r) { return r.second - r.first + 1; }));
  return 0;
}
