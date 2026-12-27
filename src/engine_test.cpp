#include "engine.h"
#include <cassert>

int main() {
  Game game;

  assert(game.setMove(0, 0));
  assert(game.getCell(0, 0) == 'X');
  assert(game.getCur() == 'O');
  assert(!game.setMove(0, 0));
  assert(game.getCur() == 'O');

  assert(game.setMove(1, 0));
  assert(game.setMove(0, 1));
  assert(game.setMove(1, 1));
  assert(game.setMove(0, 2));
  assert(game.checkWin());

  assert(!game.setMove(-1, 0));
  assert(!game.setMove(3, 0));
  assert(!game.setMove(0, 3));

  game.reset();
  assert(game.getCur() == 'X');
  assert(game.checkDraw() == false);
  const int draw_moves[][2] = {
      {0, 0}, {0, 1}, {0, 2}, {1, 1}, {1, 0},
      {1, 2}, {2, 1}, {2, 0}, {2, 2}};
  for (const auto &move : draw_moves)
    assert(game.setMove(move[0], move[1]));
  assert(game.checkDraw());
  assert(!game.checkWin());
  return 0;
}
