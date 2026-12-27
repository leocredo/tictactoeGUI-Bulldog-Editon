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
  bool setMove(int y, int x);
  char getCell(int y, int x) const;
  char getCur() const;
  Pos getLastMovePos();
  char getLastMoveChar();
  bool checkWin() const;
  bool checkDraw() const;
  void reset();
};
#endif
