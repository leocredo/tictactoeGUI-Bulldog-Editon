#include "mainWindow.h"
#include "gtkmm/enums.h"
#include "gtkmm/grid.h"
#include <array>

MainWindow::MainWindow()
    : m_lbl_title("Tic Tac Toe"), m_btn_play("Play"), m_btn_quit("Quit"),
      m_menu_screen{Gtk::Orientation::VERTICAL, 4}, m_btn_back("back"),
      m_btn_again("again"), m_play_screen(Gtk::Orientation::VERTICAL) {

  setupMenuScreen();
  setupPlayScreen();
  m_stack.add(m_menu_screen, "menu");
  m_stack.add(m_play_screen, "play");
  set_child(m_stack);
}

void MainWindow::setupMenuScreen() {
  m_btn_quit.signal_clicked().connect([this]() { on_quit(); });
  m_btn_play.signal_clicked().connect([this]() { on_play(); });
  m_menu_screen.set_halign(Gtk::Align::CENTER);
  m_menu_screen.set_valign(Gtk::Align::CENTER);
  m_menu_screen.append(m_lbl_title);
  m_menu_screen.append(m_btn_play);
  m_menu_screen.append(m_btn_quit);
}

void MainWindow::setupPlayScreen() {
  setupGrid();
  m_btn_again.set_visible(false);
  m_btn_again.set_valign(Gtk::Align::END);
  m_btn_again.set_halign(Gtk::Align::START);
  m_btn_again.signal_clicked().connect([this]() { resetGame(); });
  m_btn_back.set_visible(false);
  m_btn_back.set_valign(Gtk::Align::END);
  m_btn_back.set_halign(Gtk::Align::START);
  m_btn_back.signal_clicked().connect([this]() { on_clicked_back(); });
  m_play_screen.append(m_lbl_info);
  m_play_screen.append(m_grid);
  m_play_screen.append(m_btn_back);
  m_play_screen.append(m_btn_again);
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
          [this, i, j]() { on_clicked_tile(i, j); });
    }
  }
}

void MainWindow::on_quit() { close(); }

void MainWindow::on_play() { m_stack.set_visible_child("play"); }

void MainWindow::on_clicked_tile(int y, int x) {
  m_game.setMove(y, x);
  std::string mark{m_game.getCell(y, x)};
  m_tiles[y][x].set_label(mark);
  if (m_game.checkWin()) {
    m_lbl_info.set_text(mark + " Won!");
    on_finished_game();
  } else if (m_game.checkDraw()) {
    m_lbl_info.set_text("Draw!");
    on_finished_game();
  }
}

void MainWindow::resetGame() {
  for (int i{}; i < 3; ++i) {
    for (int j{}; j < 3; ++j) {
      m_tiles[i][j].set_label("");
      m_tiles[i][j].set_sensitive(true);
    }
  }
  m_btn_back.set_visible(false);
  m_btn_again.set_visible(false);
  m_lbl_info.set_text("");
  m_game.reset();
}

void MainWindow::on_finished_game() {
  m_btn_again.set_visible(true);
  m_btn_back.set_visible(true);
  for (int i{}; i < 3; ++i) {
    for (int j{}; j < 3; ++j) {
      m_tiles[i][j].set_sensitive(false);
    }
  }
}

void MainWindow::on_clicked_back() {
  m_stack.set_visible_child("menu");
  resetGame();
}
