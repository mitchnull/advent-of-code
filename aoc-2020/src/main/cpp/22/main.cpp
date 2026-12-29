#include <algorithm>
#include <deque>
#include <unordered_set>
#include "../utils.h"

using Num = std::int64_t;
using Deck = std::deque<int>;
using Decks = std::array<Deck, 2>;
using Span = std::span<int>;
using Visited = std::unordered_set<Decks>;

template <>
struct std::hash<Deck> {
  std::size_t operator()(const Deck &d) const { return ranges::fold_left(d, d.size(), [](auto a, auto b) { return hashCombine(a, std::hash<int>{}(b)); }); }
};

template <>
struct std::hash<Decks> {
  std::size_t operator()(const Decks &ds) const { return hashCombine(std::hash<Deck>{}(ds[0]), std::hash<Deck>{}(ds[1])); }
};

static Num
score(const Deck& cards) {
  Num res{};
  for (int i = 1; i <= cards.size(); ++i) {
    res += i * cards[cards.size() - i];
  }
  return res;
}

static std::pair<bool, Deck>
play(Decks decks, auto winner, Visited& v) {
  while (!decks[0].empty() && !decks[1].empty()) {
    if (!v.insert(decks).second) {
      return std::make_pair(0, decks[0]);
    }
    int w = winner(decks[0], decks[1], v);
    decks[w].push_back(decks[w].front());
    decks[w].push_back(decks[!w].front());
    decks[0].pop_front();
    decks[1].pop_front();
  }
  return decks[0].empty() ? std::make_pair(1, decks[1]) : std::make_pair(0, decks[0]);
}

static std::pair<bool, Deck>
play(Decks decks, auto winner) {
  Visited v;
  return play(decks, winner, v);
}

static int
winner1(const Deck& p1, const Deck& p2, Visited& v) {
  return p2.front() > p1.front();
}

static int
winner2(const Deck& p1, const Deck& p2, Visited &v) {
  if (p1.front() >= p1.size() || p2.front() >= p2.size()) {
    return p2.front() > p1.front();
  }
  return play(Decks{Deck(p1.begin() + 1, p1.begin() + p1.front() + 1), Deck(p2.begin() + 1, p2.begin() + p2.front() + 1)}, winner2).first;
}


/* ------------------------------------------------------------------------ */

int
main() {
  string str;
  Decks decks;

  std::getline(std::cin, str);
  while (std::getline(std::cin, str) && !str.empty()) {
    decks[0].push_back(std::stoi(str));
  }
  std::getline(std::cin, str);
  while (std::getline(std::cin, str) && !str.empty()) {
    decks[1].push_back(std::stoi(str));
  }

  println("1: {}", score(play(decks, winner1).second));
  println("2: {}", score(play(decks, winner2).second));
  return 0;
}
