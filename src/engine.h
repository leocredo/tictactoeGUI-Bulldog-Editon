#ifndef ENGINE_H
#include <array>
class Pos {
private:
  int m_x{};
  int m_y{};

public:
  Pos(int x, int y);
  Pos() = default;
  int getX();
  int getY();
  void setX(int x);
  void setY(int y);
};

class Game {
private:
  std::array<std::array<char, 3>, 3> m_grid{};
  char m_cur{};
  Pos m_last_pos{};

public:
  Game();
  void switchCur();
  void setMove(int y, int x);
  char getCur();
  Pos getLastMovePos();
  char getLastMoveChar();
  bool checkWin();
  bool checkDraw();
};
#define ENGINE_H
#endif
