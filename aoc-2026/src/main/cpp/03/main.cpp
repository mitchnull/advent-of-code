#include "../utils.h"

using Num = int64_t;
using Board = Grid<>;

static std::pair<Num, Num>
solve(const Board &board) {
  Num res1{}, res2{};
  for (int y = 0; y < board.h(); ++y) {
    for (int x = 0; x < board.w(); ++x) {
      if (board[x, y] == '#') {
        for (int w = 1; x + w < board.w() && y + w < board.h(); ++w) {
          res1 += board[x + w, y] == '#' && board[x, y + w] == '#' && board[x + w, y + w] == '#';
        }
      }
    }
  }
  return {res1, res2};
}

/* ------------------------------------------------------------------------ */

int
main() {
  Board board = Board::read(std::cin, '.');

  auto res = solve(board);
  println("1: {}", res.first);
  println("2: {}", res.second);

  return 0;
}
