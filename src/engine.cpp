#include "engine.h"

// Pos definitions
Pos::Pos(int x, int y) : m_x{x}, m_y{y} {}
int Pos::getX() { return m_x; }
int Pos::getY() { return m_y; }
void Pos::setX(int x) { m_x = x; }
void Pos::setY(int y) { m_y = y; }

// Game definitions
Game::Game() : m_cur{'X'} {}
void Game::switchCur() {
  if (m_cur == 'X') {
    m_cur = 'O';
    return;
  }
  m_cur = 'X';
}
void Game::setMove(int y, int x) {
  m_last_pos = Pos{x, y};
  if (m_grid[y][x] != '\0')
    return;
  m_grid[y][x] = m_cur;
  switchCur();
}
Pos Game::getLastMovePos() { return m_last_pos; }
char Game::getLastMoveChar() {
  return m_grid[m_last_pos.getY()][m_last_pos.getX()];
}
bool Game::checkWin() {
  for (int i{}; i < 3; ++i) {
    if ((m_grid[i][0] == m_grid[i][1] && m_grid[i][1] == m_grid[i][2] &&
         m_grid[i][1] != '\0') ||
        (m_grid[0][i] == m_grid[1][i] && m_grid[1][i] == m_grid[2][i] &&
         m_grid[1][i] != '\0'))
      return true;
  }
  if ((m_grid[0][0] == m_grid[1][1] && m_grid[1][1] == m_grid[2][2] &&
       m_grid[1][1] != '\0') ||
      (m_grid[0][2] == m_grid[1][1] && m_grid[1][1] == m_grid[2][0] &&
       m_grid[1][1] != '\0'))
    return true;
  return false;
}
bool Game::checkDraw() {
  for (int i{}; i < 3; ++i) {
    for (int j{}; j < 3; ++j) {
      if (m_grid[i][j] == '\0')
        return false;
    }
  }
  return true;
}
char Game::getCur() { return m_cur; }
