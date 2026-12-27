#include "mainWindow.h"
#include "gtkmm/enums.h"
#include "gtkmm/grid.h"
#include <array>
#include <string>

MainWindow::MainWindow()
    : m_lbl_title("Tic Tac Toe"),
      m_lbl_subtitle("Sfida un amico sullo stesso dispositivo"),
      m_btn_play("Gioca"), m_btn_quit("Esci"),
      m_menu_screen{Gtk::Orientation::VERTICAL, 14},
      m_btn_back("Menu"), m_btn_again("Gioca ancora"),
      m_play_screen{Gtk::Orientation::VERTICAL, 18} {
  setupStyles();
  set_title("Tic Tac Toe - Bulldog Edition");
  set_default_size(420, 650);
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
  m_menu_screen.set_margin(28);
  m_lbl_title.add_css_class("app-title");
  m_lbl_subtitle.add_css_class("subtitle");
  m_btn_play.add_css_class("primary");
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
  m_play_screen.set_margin(18);
}

void MainWindow::setupGrid() {
  m_grid.set_row_spacing(10);
  m_grid.set_column_spacing(10);
  for (int i{}; i < 3; ++i) {
    for (int j{}; j < 3; ++j) {
      m_grid.attach(m_tiles[i][j], j, i);
      m_tiles[i][j].set_size_request(96, 96);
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
      "window { background: #f4efe6; }"
      "label.app-title { color: #183153; font-size: 38px; font-weight: 800; }"
      "label.subtitle { color: #667085; font-size: 16px; margin-bottom: 14px; }"
      "label.status { color: #183153; font-size: 20px; font-weight: 700; min-height: 30px; }"
      "grid.board { margin: 10px 0; }"
      "button { border: none; border-radius: 14px; font-size: 17px; font-weight: 700;"
      " padding: 12px 20px; box-shadow: 0 3px 10px rgba(24,49,83,0.12); transition: 160ms ease; }"
      "button.primary { background: #e5a84b; color: #183153; }"
      "button.primary:hover { background: #f0bd67; }"
      "button.secondary { background: #ffffff; color: #183153; border: 1px solid #dbe3ea; }"
      "button.tile { background: #ffffff; color: #183153; font-size: 48px;"
      " border-radius: 18px; min-width: 96px; min-height: 96px;"
      " border: 1px solid #dbe3ea; box-shadow: 0 5px 14px rgba(24,49,83,0.10); }"
      "button.tile:hover { background: #fffaf0; transform: translateY(-2px); }"
      "button.tile:active { transform: translateY(0); }"
      "button.tile:disabled { opacity: 1; }"
      "button.tile.mark-x { color: #d97706; }"
      "button.tile.mark-o { color: #2463a1; }");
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
    m_lbl_info.set_text(mark + " ha vinto la partita!");
    on_finished_game();
  } else if (m_game.checkDraw()) {
    m_lbl_info.set_text("Pareggio!");
    on_finished_game();
  } else {
    updateTurnStatus();
  }
}

void MainWindow::updateTurnStatus() {
  m_lbl_info.set_text(std::string("Turno di ") + m_game.getCur());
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
