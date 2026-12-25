#include "mainWindow.h"
#include "gtkmm/enums.h"
#include "gtkmm/grid.h"
#include <array>

MainWindow::MainWindow()
    : m_lbl_title("Tic Tac Toe"), m_btn_play("Play"), m_btn_quit("Quit"),
      m_menu_screen{Gtk::Orientation::VERTICAL, 4}, m_cur{"X"} {

  setupMenuScreen();
  setupPlayScreen();
  m_stack.add(m_menu_screen, "menu");
  m_stack.add(m_play_screen, "play");
  set_child(m_stack);
}

void MainWindow::setupMenuScreen() {
  m_btn_quit.signal_clicked().connect([this]() { on_quit(); });
  m_btn_play.signal_clicked().connect([this]() { on_play(); });
  m_menu_screen.append(m_lbl_title);
  m_menu_screen.append(m_btn_play);
  m_menu_screen.append(m_btn_quit);
}

void MainWindow::setupPlayScreen() {
  setupGrid();
  m_play_screen.append(m_grid);
  m_play_screen.append(m_lbl_info);
  m_play_screen.set_halign(Gtk::Align::CENTER);
  m_play_screen.set_valign(Gtk::Align::CENTER);
}

void MainWindow::setupGrid() {
  m_grid.set_row_spacing(5);
  m_grid.set_column_spacing(5);
  for (int i{}; i < 3; ++i) {
    for (int j{}; j < 3; ++j) {
      m_grid.attach(m_tiles[i][j], j, i);
      m_tiles[i][j].set_size_request(80, 80);
      m_tiles[i][j].signal_clicked().connect(
          [this, i, j]() { on_clicked_tile(m_tiles[i][j]); });
    }
  }
}

void MainWindow::on_quit() { close(); }

void MainWindow::on_play() { m_stack.set_visible_child("play"); }

void MainWindow::on_clicked_tile(Gtk::Button &btn) {
  if (btn.get_label() == "O" || btn.get_label() == "X")
    return;
  btn.set_label(m_cur);
  if (checkWin()) {
    m_lbl_info.set_text(m_cur + " Won!");
    return;
  }
  if (checkDraw()) {
    m_lbl_info.set_text("Draw!");
    return;
  }
  switchCur();
}

void MainWindow::switchCur() {
  if (m_cur == "X") {
    m_cur = "O";
    return;
  }
  m_cur = "X";
  return;
}

bool MainWindow::checkWin() {
  for (int i{}; i < 3; ++i) {
    if (m_tiles[i][0].get_label() == m_tiles[i][1].get_label() &&
        m_tiles[i][1].get_label() == m_tiles[i][2].get_label() &&
        (m_tiles[i][1].get_label() == "X" ||
         m_tiles[i][1].get_label() == "O")) {
      return true;
    }
    if (m_tiles[0][i].get_label() == m_tiles[1][i].get_label() &&
        m_tiles[1][i].get_label() == m_tiles[2][i].get_label() &&
        (m_tiles[1][i].get_label() == "X" ||
         m_tiles[1][i].get_label() == "O")) {
      return true;
    }
  }
  if (m_tiles[0][0].get_label() == m_tiles[1][1].get_label() &&
      m_tiles[1][1].get_label() == m_tiles[2][2].get_label() &&
      (m_tiles[1][1].get_label() == "X" || m_tiles[1][1].get_label() == "O")) {
    return true;
  }
  if (m_tiles[2][0].get_label() == m_tiles[1][1].get_label() &&
      m_tiles[1][1].get_label() == m_tiles[0][2].get_label() &&
      (m_tiles[1][1].get_label() == "X" || m_tiles[1][1].get_label() == "O")) {
    return true;
  }
  return false;
}

bool MainWindow::checkDraw() {
  for (int i{}; i < 3; ++i) {
    for (int j{}; j < 3; ++j) {
      if (m_tiles[i][j].get_label() != "O" || m_tiles[i][j].get_label() != "X")
        return false;
    }
  }
  return true;
}
