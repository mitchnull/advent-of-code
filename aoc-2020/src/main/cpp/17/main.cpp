#include <unordered_set>
#include "../utils.h"

using Num = int64_t;

struct Pos3 {
  int x, y, z;
  auto friend operator<=>(const Pos3 &a, const Pos3 &b) = default;
};

template <>
struct std::hash<Pos3> {
  std::size_t operator()(const Pos3 &p) const { return hashCombine(p.x, hashCombine(p.y, p.z)); }
};

template <>
struct std::formatter<Pos3> {
  template <typename FormatContext>
  constexpr auto parse(FormatContext &ctx) {
    return ctx.begin();
  }

  template <typename FormatContext>
  constexpr auto format(const Pos3 &pos, FormatContext &ctx) const {
    return format_to(ctx.out(), "{{{}, {}, {}}}", pos.x, pos.y, pos.z);
  }
};


using Set = std::unordered_set<Pos3>;

static Set
step(Set lit) {
  Set newLit;
  Set unlit;
  for (auto p : lit) {
    int count = 0;
    for (int x = -1; x <= 1; ++x) {
      for (int y = -1; y <= 1; ++y) {
        for (int z = -1; z <= 1; ++z) {
          if (x == 0 && y == 0 && z == 0) {
            continue;
          }
          Pos3 pp = {p.x + x, p.y + y, p.z + z};
          if (lit.contains(pp)) {
            ++count;
          } else {
            unlit.insert(pp);
          }
        }
      }
    }
    if (2 <= count && count <= 3) {
      newLit.insert(p);
    }
  }
  for (auto p : unlit) {
    int count = 0;
    for (int x = -1; x <= 1; ++x) {
      for (int y = -1; y <= 1; ++y) {
        for (int z = -1; z <= 1; ++z) {
          if (x == 0 && y == 0 && z == 0) {
            continue;
          }
          Pos3 pp = {p.x + x, p.y + y, p.z + z};
          if (lit.contains(pp) && ++count > 3) {
            goto next;
          }
        }
      }
    }
    if (count == 3) {
      newLit.insert(p);
    }
next:
  }
  return newLit;
}

/* ------------------------------------------------------------------------ */

int
main() {
  Set lit;
  std::string line;
  int y = 0;
  while (std::getline(std::cin, line)) {
    for (int x = 0; x < line.size(); ++x) {
      if (line[x] == '#') {
        lit.emplace(x, y, 0);
      }
    }
    ++y;
  }

  for (int i = 0; i < 6; ++i) {
    lit = step(lit);
  }

  println("1: {}", lit.size());

  return 0;
}
