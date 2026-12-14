#include <algorithm>
#include "../utils.h"

using Num = int64_t;
using Board = Grid<>;
using Positions = std::vector<Pos>;

/* ------------------------------------------------------------------------ */

static bool
find(string_view tiles, char t) {
  return tiles.find(t) != string_view::npos;
}

static Num
cost(char t) {
  switch (t) {
    case '|': return 2;
    case '-': return 3;
    case 'F': return 5;
    case '7': return 7;
    case 'L': return 11;
    case 'J': return 13;
  }
  return 0;
}

static char
next(char t) {
  switch (t) {
    case '.': return '|';
    case '|': return '-';
    case '-': return 'F';
    case 'F': return '7';
    case '7': return 'L';
    case 'L': return 'J';
    case 'J': return '.';
  }
  return 0;
}


static Num cost(const Board &b) {
  return ranges::fold_left(b.iter() | views::transform([](auto it) { return cost(it.v) * (1000 * it.x + it.y + 1); }), 0, std::plus<>{});
}

static char
findPipe(const Board& b, int x, int y) {
  if (find("F-L", b[x - 1, y])) {
    if (find("F|7", b[x, y - 1])) {
      return 'J';
    } else if (find("7-J", b[x + 1, y])) {
      return '-';
    } else if (find("L|J", b[x, y + 1])) {
      return '7';
    }
  } else if (find("F|7", b[x, y - 1])) {
    if (find("7-J", b[x + 1, y])) {
      return 'L';
    } else if (find("L|J", b[x, y + 1])) {
      return '|';
    }
  } else if (find("7-J", b[x + 1, y])) {
    if (find("L|J", b[x, y + 1])) {
      return 'F';
    }
  }
  if (find("#7|J", b[x - 1, y])) {
    if (find("#L-J", b[x, y - 1])) {
      return 'F';
    } else if (find("#F|L", b[x + 1, y])) {
      return '|';
    } else if (find("#F-7", b[x, y + 1])) {
      return 'L';
    }
  } else if (find("#L-J", b[x, y - 1])) {
    if (find("#F|L", b[x + 1, y])) {
      return '7';
    } else if (find("#F-7", b[x, y + 1])) {
      return '-';
    }
  } else if (find("#F|L", b[x + 1, y])) {
    if (find("#F-7", b[x, y + 1])) {
      return 'J';
    }
  }
  return '.';
}

static bool
isValid(const Board& b, int x, int y, char t) {
  switch (t) {
    case '|': return find("F|7.", b[x, y - 1])
              && find("F|L.#", b[x + 1, y])
              && find("L|J.", b[x, y + 1])
              && find("7|J.#", b[x - 1, y]);
    case '-': return find("J-L.#", b[x, y - 1])
              && find("7-J.", b[x + 1, y])
              && find("F-7.#", b[x, y + 1])
              && find("F-L.", b[x - 1, y]);
    case 'F': return find("J-L.#", b[x, y - 1])
              && find("7-J.", b[x + 1, y])
              && find("L|J.", b[x, y + 1])
              && find("7|J.#", b[x - 1, y]);
    case '7': return find("J-L.#", b[x, y - 1])
              && find("F|L.#", b[x + 1, y])
              && find("L|J.", b[x, y + 1])
              && find("F-L.", b[x - 1, y]);
    case 'L': return find("F|7.", b[x, y - 1])
              && find("7-J.", b[x + 1, y])
              && find("F-7.#", b[x, y + 1])
              && find("7|J.#", b[x - 1, y]);
    case 'J': return find("F|7.", b[x, y - 1])
              && find("F|L.#", b[x + 1, y])
              && find("F-7.#", b[x, y + 1])
              && find("F-L.", b[x - 1, y]);
    default: return false;
  }

  if (find("F-L", b[x - 1, y])) {
    if (find("F|7", b[x, y - 1])) {
      return 'J';
    } else if (find("7-J", b[x + 1, y])) {
      return '-';
    } else if (find("L|J", b[x, y + 1])) {
      return '7';
    }
  } else if (find("F|7", b[x, y - 1])) {
    if (find("7-J", b[x + 1, y])) {
      return 'L';
    } else if (find("L|J", b[x, y + 1])) {
      return '|';
    }
  } else if (find("7-J", b[x + 1, y])) {
    if (find("L|J", b[x, y + 1])) {
      return 'F';
    }
  }
  if (find("#7|J", b[x - 1, y])) {
    if (find("#L-J", b[x, y - 1])) {
      return 'F';
    } else if (find("#F|L", b[x + 1, y])) {
      return '|';
    } else if (find("#F-7", b[x, y + 1])) {
      return 'L';
    }
  } else if (find("#L-J", b[x, y - 1])) {
    if (find("#F|L", b[x + 1, y])) {
      return '7';
    } else if (find("#F-7", b[x, y + 1])) {
      return '-';
    }
  } else if (find("#F|L", b[x + 1, y])) {
    if (find("#F-7", b[x, y + 1])) {
      return 'J';
    }
  }
  return '.';
}

static Board
solve1(Board b) {
  for (bool changed = true; changed; ) {
    changed = false;
    for (int y = 0; y < b.h(); ++y) {
      for (int x = 0; x < b.w(); ++x) {
        if (b[x, y] == '.') {
          changed |= (b[x, y] = findPipe(b, x, y)) != '.';
        }
      }
    }
  }
  return b;
}

static char
next(const Board& b, Pos p) {
  for (char t = next(b[p]); t != '.'; t = next(t)) {
    if (isValid(b, p.x, p.y, t)) {
      return t;
    }
  }
  return '.';
}

static bool
isSingleLoop(const Board& b) {
  return false;
}

static Board
solve2(Board b) {
  Positions dots = b.iter() | views::filter([](auto n) { return n.v == '.'; }) | views::transform([](auto n) { return Pos{n.x, n.y}; }) | ranges::to<Positions>();
  int i = 0;
  while (i >= 0) {
    while (i >= 0 && i < dots.size()) {
      Pos p = dots[i];
      if ((b[p] = next(b, p)) == '.') {
        --i;
      } else {
        ++i;
      }
    }
    println("cost: {}\n{}", cost(b), b);
    if (isSingleLoop(b)) {
      return b;
    }
    --i;
  }
  return b;
}

int
main() {
  std::vector<std::string> lines;
  std::string line;
  while (std::getline(std::cin, line) && !line.empty()) {
    lines.push_back(line);
  }
  Board board(lines, '#');

  board = solve1(board);
  println("{}", board);

  // println("1: {}", cost(board));
  println("---");
  println("2: {}", cost(solve2(board)));
  return 0;
}
