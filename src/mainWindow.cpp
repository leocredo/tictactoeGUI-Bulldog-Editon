#include "mainWindow.h"
#include "gtkmm/enums.h"
#include "gtkmm/grid.h"
#include <array>
#include <string>

MainWindow::MainWindow()
    : m_lbl_title("Tic Tac Toe"),
      m_lbl_subtitle("Sfida un amico sullo stesso dispositivo"),
      m_btn_play("Gioca"), m_btn_quit("Esci"),
      m_menu_screen{Gtk::Orientation::VERTICAL, 16},
      m_btn_back("Menu"), m_btn_again("Gioca ancora"),
      m_play_screen{Gtk::Orientation::VERTICAL, 20} {
  setupStyles();
  set_title("Tic Tac Toe - Bulldog Edition");
  set_default_size(464, 680);
  setupMenuScreen();
  setupPlayScreen();
  m_stack.add(m_menu_screen, "menu");
  m_stack.add(m_play_screen, "play");
  set_child(m_stack);
}

void MainWindow::setupMenuScreen() {
  m_btn_quit.signal_clicked().connect([this]() { on_quit(); });
  m_btn_play.signal_clicked().connect([this]() { on_play(); });
  m_menu_screen.set_hexpand(true);
  m_menu_screen.set_vexpand(true);
  m_menu_screen.set_halign(Gtk::Align::FILL);
  m_menu_screen.set_valign(Gtk::Align::CENTER);
  m_menu_screen.set_margin(32);
  m_lbl_title.add_css_class("app-title");
  m_lbl_subtitle.add_css_class("subtitle");
  m_btn_play.add_css_class("start-button");
  m_btn_quit.add_css_class("secondary");
  m_menu_screen.append(m_lbl_title);
  m_menu_screen.append(m_lbl_subtitle);
  m_menu_screen.append(m_btn_play);
  m_menu_screen.append(m_btn_quit);
}

void MainWindow::setupPlayScreen() {
  setupGrid();
  m_btn_again.set_visible(false);
  m_btn_again.signal_clicked().connect([this]() { resetGame(); });
  m_btn_back.set_visible(false);
  m_btn_back.signal_clicked().connect([this]() { on_clicked_back(); });
  m_btn_again.add_css_class("primary");
  m_btn_back.add_css_class("secondary");
  m_lbl_info.add_css_class("status");
  m_lbl_info.set_justify(Gtk::Justification::CENTER);
  m_lbl_info.set_halign(Gtk::Align::CENTER);
  m_grid.add_css_class("board");
  updateTurnStatus();
  m_play_screen.append(m_lbl_info);
  m_play_screen.append(m_grid);
  m_play_screen.append(m_btn_again);
  m_play_screen.append(m_btn_back);
  m_play_screen.set_halign(Gtk::Align::CENTER);
  m_play_screen.set_valign(Gtk::Align::CENTER);
  m_play_screen.set_margin(24);
}

void MainWindow::setupGrid() {
  m_grid.set_row_spacing(12);
  m_grid.set_column_spacing(12);
  for (int i{}; i < 3; ++i) {
    for (int j{}; j < 3; ++j) {
      m_grid.attach(m_tiles[i][j], j, i);
      m_tiles[i][j].set_size_request(104, 104);
      m_tiles[i][j].set_hexpand(true);
      m_tiles[i][j].set_vexpand(true);
      m_tiles[i][j].add_css_class("tile");
      m_tiles[i][j].signal_clicked().connect(
          [this, i, j]() { on_clicked_tile(i, j); });
    }
  }
}

void MainWindow::setupStyles() {
  auto provider = Gtk::CssProvider::create();
  provider->load_from_data(
      "window { background-color: #f7f4ee; color: #1f1b16; }"
      "label.app-title { color: #1f1b16; font-size: 34px; font-weight: 600; }"
      "label.subtitle { color: #5e554a; font-size: 15px; }"
      "label.status { color: #5e554a; font-size: 18px; font-weight: 500; min-height: 24px; }"
      "label.status.turn-x { color: #38566a; }"
      "label.status.turn-o { color: #92531a; }"
      "grid.board { margin: 16px 0; }"
      "button { border-radius: 10px; font-size: 16px; font-weight: 500;"
      " padding: 12px 20px; transition: background-color 140ms ease-out,"
      " color 140ms ease-out, border-color 140ms ease-out; }"
      "button:focus-visible { outline: 2px solid #92531a; outline-offset: 2px; }"
      "button.start-button { background-color: #d79a3b; background-image: none;"
      " color: #261b11; border: 1px solid #a96d27; box-shadow: none;"
      " min-height: 48px; font-weight: 600; }"
      "button.start-button label { color: #261b11; }"
      "button.start-button:hover { background-color: #e4ab53; }"
      "button.start-button:active { background-color: #c7872e; }"
      "button.secondary { background-color: #fdfbf7; color: #1f1b16;"
      " background-image: none; box-shadow: none; min-height: 48px;"
      " border: 1px solid #ddd5c9; }"
      "button.secondary:hover { background-color: #efe9df; }"
      "button.tile { background-color: #fdfbf7; color: #1f1b16; font-size: 48px;"
      " font-weight: 500; border-radius: 16px; min-width: 104px; min-height: 104px;"
      " background-image: none; box-shadow: none; padding: 0;"
      " border: 1px solid #e1d9cf; }"
      "button.tile:hover { background-color: #efe9df; }"
      "button.tile:active { background-color: #e8dfd2; }"
      "button.tile:disabled { opacity: 1; }"
      "button.tile.mark-x { color: #38566a; }"
      "button.tile.mark-o { color: #92531a; }");
  Gtk::StyleContext::add_provider_for_display(
      get_display(), provider, 600);
}

void MainWindow::on_quit() { close(); }

void MainWindow::on_play() {
  resetGame();
  m_stack.set_visible_child("play");
}

void MainWindow::on_clicked_tile(int y, int x) {
  if (!m_game.setMove(y, x))
    return;

  const char mark_char = m_game.getLastMoveChar();
  const std::string mark(1, mark_char);
  m_tiles[y][x].set_label(mark);
  m_tiles[y][x].set_sensitive(false);
  m_tiles[y][x].add_css_class(mark == "X" ? "mark-x" : "mark-o");

  if (m_game.checkWin()) {
    setStatusPlayer(mark_char);
    m_lbl_info.set_text(mark + " ha vinto la partita");
    on_finished_game();
  } else if (m_game.checkDraw()) {
    m_lbl_info.remove_css_class("turn-x");
    m_lbl_info.remove_css_class("turn-o");
    m_lbl_info.set_text("Pareggio");
    on_finished_game();
  } else {
    updateTurnStatus();
  }
}

void MainWindow::updateTurnStatus() {
  const char player = m_game.getCur();
  setStatusPlayer(player);
  m_lbl_info.set_text(std::string("Turno di ") + player);
}

void MainWindow::setStatusPlayer(char player) {
  m_lbl_info.remove_css_class("turn-x");
  m_lbl_info.remove_css_class("turn-o");
  m_lbl_info.add_css_class(player == 'X' ? "turn-x" : "turn-o");
}

void MainWindow::resetGame() {
  for (int i{}; i < 3; ++i) {
    for (int j{}; j < 3; ++j) {
      m_tiles[i][j].set_label("");
      m_tiles[i][j].set_sensitive(true);
      m_tiles[i][j].remove_css_class("mark-x");
      m_tiles[i][j].remove_css_class("mark-o");
    }
  }
  m_btn_back.set_visible(false);
  m_btn_again.set_visible(false);
  m_game.reset();
  updateTurnStatus();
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
