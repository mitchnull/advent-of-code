#include <algorithm>
#include <deque>
#include <functional>
#include <unordered_map>
#include "../utils.h"

using Num = int64_t;
using Board = Grid<>;
using Boards = std::unordered_map<Num, Board>;
using Q = std::deque<Num>;
using Transform = std::function<Pos(Pos, int, int)>;
using Map = std::unordered_map<Num, std::pair<Pos, Transform>>;
using RevMap = std::unordered_map<Pos, Num>;

static const Board Monster = Board(std::vector<string>{
    "                  # ",
    "#    ##    ##    ###",
    " #  #  #  #  #  #   ",
    });

static Pos
trans(Pos p) {
  return {p.y, p.x};
}

static Pos
flip(Pos p, int h) {
  return {p.x, h - p.y - 1};
}

static Pos
flop(Pos p, int w) {
  return {w - p.x - 1, p.y};
}

static const std::vector<Transform> Transforms{
    [](Pos p, int w, int h) { return p; },
    [](Pos p, int w, int h) { return trans(p); },
    [](Pos p, int w, int h) { return flip(p, h); },
    [](Pos p, int w, int h) { return flip(trans(p), w); },
    [](Pos p, int w, int h) { return flop(p, w); },
    [](Pos p, int w, int h) { return flop(trans(p), h); },
    [](Pos p, int w, int h) { return flop(flip(p, h), w); },
    [](Pos p, int w, int h) { return flop(flip(trans(p), w), h); },
};

static bool
matches(const Board &b0, Transform op0, Pos p0, const Board& b, Pos p, Dir d, Transform op) {
  while (0 <= p.x && p.x < b.w() && 0 <= p.y && p.y < b.h()) {
    println("@@@ checking {}->{}->{}, {}->{}->{}", p0, op0(p0, b0.w(), b0.h()), b0[op0(p0, b0.w(), b0.h())], p, op(p, b.w(), b.h()), b[op(p, b.w(), b.h())]);
    if (b0[op0(p0, b0.w(), b0.h())] != b[op(p, b.w(), b.h())]) {
      println("@@@ no match");
      return false;
    }
    p0 += d;
    p += d;
    println("@@@ d: {}, p0: {}, p: {}", d, p0, p);
  }
  println("@@@ match");
  return true;
}

static std::optional<Transform>
orient(const Board &b0, Transform op0, Pos p0, const Board& b, Pos p, Dir d) {
  int i = 0;
  for (auto op : Transforms) {
    if (matches(b0, op0, p0, b, p, d, op)) {
      println("@@@ match : {}", i);
      return {op};
    }
    ++i;
  }
  println("@@@ orient: no match");
  return {};
}

static Board
transform(const Board& b, Transform op) {
  auto tl = op({0, 0}, b.w(), b.h());
  auto br = op({b.w(), b.h()}, b.w(), b.h());
  Board bb(std::max(tl.x, br.x), std::max(tl.y, br.y));
  for (int y = 0; y < b.h(); ++y) {
    for (int x = 0; x < b.w(); ++x) {
      bb[x, y] = b[op(Pos(x, y), b.w(), b.h())];
    }
  }
  return bb;
}

static std::pair<Map, RevMap>
arrange(const Boards& boards) {
  Map m;
  RevMap rm;
  Q q;
  auto tiles = boards | views::transform(get<0>()) | ranges::to<std::vector<Num>>();
  Num t = tiles.back();
  tiles.pop_back();
  m[t] = std::make_pair(Pos{0, 0}, Transforms[0]);
  rm[Pos{0, 0}] = t;
  q.push_back(t);
  while (!q.empty()) {
    Num t = q.front();
    q.pop_front();
    const Board& b = boards.at(t);
    for (auto d : std::vector<std::tuple<Dir, Pos, Pos, Dir>> {
        {{0, -1}, {0, 0}, {0, b.h() - 1}, {1, 0}},
        {{1, 0}, {b.w() - 1, 0}, {0, 0}, {0, 1}},
        {{0, 1}, {0, b.h() - 1}, {0, 0}, {1, 0}},
        {{-1, 0}, {0, 0}, {b.w() - 1, 0}, {0, 1}},
        }) {
      auto& tt = m[t];
      Pos pp = tt.first + std::get<0>(d);
      if (rm.contains(pp)) {
        continue;
      }
      for (auto it = tiles.begin(); it != tiles.end(); ++it) {
        if (auto op = orient(boards.at(t), tt.second, std::get<1>(d), boards.at(*it), std::get<2>(d), std::get<3>(d)); op) {
          {
            println("@@@ d: {}", d);
            println("@@@ b0: {} {}\n{}", t, tt.first, transform(boards.at(t), tt.second));
            println("@@@ b: {} {}\n{}", *it, pp, transform(boards.at(*it), tt.second));
          }
          m[*it] = std::make_pair(pp, *op);
          rm[pp] = *it;
          q.push_back(*it);
          tiles.erase(it);
          break;
        }
      }
    }
  }
  return {m, rm};
}

/* ------------------------------------------------------------------------ */

int
main() {
  string str;
  Num id;
  Boards boards;

  while (std::cin >> str >> id >> str) {
    std::getline(std::cin, str);
    std::vector<string> lines;
    while (std::getline(std::cin, str) && !str.empty()) {
      lines.push_back(str);
    }
    boards.emplace(id, Board{lines});
  }

  auto [m, rm]= arrange(boards);
  int N = std::sqrt(boards.size());
  int w = boards.begin()->second.w();
  int h = boards.begin()->second.h();
  Pos corner = std::min_element(m.begin(), m.end(), [](auto &a, auto& b) { return a.second.first < b.second.first; })->second.first;
  Board pic(N * (w - 2), N * (h - 2));
  for (int y = 0, py = 0; y < N; ++y) {
    for (int yy = 1; yy < h - 1; ++yy, ++py) {
      for (int x = 0, px = 0; x < N; ++x) {
        Num t = rm[corner + Dir{x, y}];
        Transform op = m[t].second;
        const auto &b = boards.at(t);
        for (int xx = 1; xx < w - 1; ++xx) {
          pic[px++, py] = b[op({xx, yy}, w, h)];
        }
      }
    }
  }
  println("@@@ rm: {}", rm);
  println("@@@ corner: {}", corner);
  println("!: {}", ranges::fold_left(std::array<Dir, 4>{Dir{0, 0}, {0, N - 1}, {N - 1 , 0}, {N - 1, N - 1}} | views::transform([&](auto d) { return rm.at(corner + d); }), Num{1}, std::multiplies<>{}));
  println("pic:\n{}", pic);
  return 0;
}
