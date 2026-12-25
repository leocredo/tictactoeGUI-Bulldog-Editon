#include <array>
#include <iostream>

char curSymbol{'x'};
char bgChar{'/'};
void switchSymbol() {
  if (curSymbol == 'x') {
    curSymbol = 'o';
    return;
  }
  curSymbol = 'x';
  return;
}

class Pos {
private:
  int m_x{};
  int m_y{};

public:
  Pos(int x, int y) : m_x{x}, m_y{y} {}
  Pos() = default;
  int getX() { return m_x; }
  int getY() { return m_y; }
  void setX(int x) { m_x = x; }
  void setY(int y) { m_y = y; }
};

class Tile {
private:
  char m_symbol{};

public:
  Tile(char c) : m_symbol{c} {}
  Tile() : m_symbol{bgChar} {}
  char getSymbol() { return m_symbol; }
};

std::ostream &operator<<(std::ostream &out, Tile &t) {
  std::cout << t.getSymbol();
  return out;
}

class Board {
private:
  std::array<std::array<Tile, 3>, 3> m_board{};
  Pos m_cur{1, 1};

public:
  Board() = default;
  void showBoard() {
    for (int i{}; i < 3; ++i) {
      for (int j{}; j < 3; ++j) {
        if (i == m_cur.getY() && j == m_cur.getX()) {
          std::cout << "# ";
          continue;
        }
        std::cout << m_board[i][j] << ' ';
      }
      std::cout << '\n';
    }
    std::cout << "**************\n";
  }
  void switchCur() {
    if (m_board[m_cur.getY()][m_cur.getX()].getSymbol() == 'x' ||
        m_board[m_cur.getY()][m_cur.getX()].getSymbol() == 'o')
      return;
    m_board[m_cur.getY()][m_cur.getX()] = curSymbol;
    switchSymbol();
  }
  bool handleInput(char c) {
    Pos tmp{m_cur};
    switch (c) {
    case 'w':
      m_cur.setY(m_cur.getY() - 1);
      break;
    case 's':
      m_cur.setY(m_cur.getY() + 1);
      break;
    case 'd':
      m_cur.setX(m_cur.getX() + 1);
      break;
    case 'a':
      m_cur.setX(m_cur.getX() - 1);
      break;
    case 'x':
      switchCur();
      break;
    case 'q':
      return true;
    }
    if (m_cur.getX() > 2 || m_cur.getX() < 0 || m_cur.getY() > 2 ||
        m_cur.getY() < 0) {
      m_cur = tmp;
    }
    return false;
  }
  bool checkWin() {
    for (int i{}; i < 3; ++i) {
      if (m_board[i][0].getSymbol() == m_board[i][1].getSymbol() &&
          m_board[i][1].getSymbol() == m_board[i][2].getSymbol() &&
          m_board[i][1].getSymbol() != bgChar) {
        return true;
      }
      if (m_board[0][i].getSymbol() == m_board[1][i].getSymbol() &&
          m_board[1][i].getSymbol() == m_board[2][i].getSymbol() &&
          m_board[1][i].getSymbol() != bgChar) {
        return true;
      }
    }
    if (m_board[0][0].getSymbol() == m_board[1][1].getSymbol() &&
        m_board[1][1].getSymbol() == m_board[2][2].getSymbol() &&
        m_board[1][1].getSymbol() != bgChar) {
      return true;
    }
    if (m_board[2][0].getSymbol() == m_board[1][1].getSymbol() &&
        m_board[1][1].getSymbol() == m_board[0][2].getSymbol() &&
        m_board[1][1].getSymbol() != bgChar) {
      return true;
    }
    return false;
  }
  bool checkDraw() {
    for (int i{}; i < 3; ++i) {
      for (int j{}; j < 3; ++j) {
        if (m_board[i][j].getSymbol() == bgChar)
          return false;
      }
    }
    return true;
  }
};

int main() {
  Board board{};
  char c{};
  while (true) {
    board.showBoard();
    std::cin >> c;
    if (board.handleInput(c)) {
      return 0;
    }
    if (board.checkWin()) {
      std::cout << "you won!\n";
      return 0;
    }
    if (board.checkDraw()) {
      std::cout << "draw!\n";
      return 0;
    }
  }
  board.showBoard();
}
