#ifndef ENGINE_H
#define ENGINE_H
#include <array>
struct Pos {
  int x{};
  int y{};
};

class Game {
private:
  std::array<std::array<char, 3>, 3> m_grid{};
  char m_cur{'X'};
  Pos m_last_pos{};

public:
  void switchCur();
  void setMove(int y, int x);
  char getCell(int y, int x);
  char getCur();
  Pos getLastMovePos();
  char getLastMoveChar();
  bool checkWin();
  bool checkDraw();
  void reset();
};
#endif
