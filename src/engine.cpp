#include "engine.h"
#include <array>

// Game definitions
void Game::switchCur() {
  if (m_cur == 'X') {
    m_cur = 'O';
    return;
  }
  m_cur = 'X';
}
bool Game::setMove(int y, int x) {
  if (y < 0 || y >= 3 || x < 0 || x >= 3)
    return false;
  if (m_grid[y][x] != '\0')
    return false;

  m_last_pos = Pos{x, y};
  m_grid[y][x] = m_cur;
  switchCur();
  return true;
}
char Game::getCell(int y, int x) const {
  if (y < 0 || y >= 3 || x < 0 || x >= 3)
    return '\0';
  return m_grid[y][x];
}
Pos Game::getLastMovePos() { return m_last_pos; }
char Game::getLastMoveChar() { return m_grid[m_last_pos.y][m_last_pos.x]; }
bool Game::checkWin() const {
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
bool Game::checkDraw() const {
  for (int i{}; i < 3; ++i) {
    for (int j{}; j < 3; ++j) {
      if (m_grid[i][j] == '\0')
        return false;
    }
  }
  return true;
}
char Game::getCur() const { return m_cur; }
void Game::reset() {
  m_grid = std::array<std::array<char, 3>, 3>{};
  m_cur = 'X';
  m_last_pos = Pos{};
}
