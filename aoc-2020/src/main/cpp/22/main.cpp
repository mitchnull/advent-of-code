#include <deque>
#include "../utils.h"

using Num = std::int64_t;
using Cards = std::deque<int>;

static Num
score(const Cards& cards) {
  Num res{};
  for (int i = 1; i <= cards.size(); ++i) {
    res += i * cards[cards.size() - i];
  }
  return res;
}

static Num
play(Cards p1, Cards p2) {
  while (!p1.empty() && !p2.empty()) {
    if (p1.front() > p2.front()) {
      p1.push_back(p1.front());
      p1.push_back(p2.front());
    } else {
      p2.push_back(p2.front());
      p2.push_back(p1.front());
    }
    p1.pop_front();
    p2.pop_front();
  }
  return score(p1) + score(p2);
}

/* ------------------------------------------------------------------------ */

int
main() {
  string str;
  Cards p1, p2;

  std::getline(std::cin, str);
  while (std::getline(std::cin, str) && !str.empty()) {
    p1.push_back(std::stoi(str));
  }
  std::getline(std::cin, str);
  while (std::getline(std::cin, str) && !str.empty()) {
    p2.push_back(std::stoi(str));
  }

  println("1: {}", play(p1, p2));
  return 0;
}
