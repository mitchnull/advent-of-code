#include "../utils.h"

using Num = int32_t;
using Board = Grid<>;

static std::pair<Num, Num>
solve(const Board &board) {
  Num res1{}, res2{};
  for (int y = 0; y < board.h(); ++y) {
    for (int x = 0; x < board.w(); ++x) {
      if (board[x, y] == '#') {
        for (int dx = 1; x + dx < board.w(); ++dx) {
          for (int dy = 0; y + dy < board.h(); ++dy) {
            if (board[x + dx, y + dy] == '#' && board[x + dx - dy, y + dy + dx] == '#' && board[x - dy, y + dx] == '#') {
              res1 += dy == 0;
              ++res2;
            }
          }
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
