#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "engine.h"
#include <gtkmm/aspectframe.h>
#include <gtkmm/box.h>
#include <gtkmm/button.h>
#include <gtkmm/cssprovider.h>
#include <gtkmm/grid.h>
#include <gtkmm/label.h>
#include <gtkmm/stack.h>
#include <gtkmm/window.h>

class MainWindow : public Gtk::Window {
private:
  Gtk::Stack m_stack; // menu screen
  Gtk::Label m_lbl_title;
  Gtk::Label m_lbl_subtitle;
  Gtk::Button m_btn_play, m_btn_quit;
  Gtk::Box m_menu_screen;

  std::array<std::array<Gtk::Button, 3>, 3> m_tiles; // play screen
  Gtk::Grid m_grid;
  Gtk::Label m_lbl_info;
  Gtk::Button m_btn_back, m_btn_again;
  Gtk::Box m_play_screen;
  Game m_game;

  void setupMenuScreen();
  void setupPlayScreen();
  void setupGrid();
  void setupStyles();
  void setStatusPlayer(char player);
  void updateTurnStatus();
  void resetGame();

  void on_quit();
  void on_play();
  void on_clicked_tile(int y, int x);
  void on_clicked_back();
  void on_finished_game();

public:
  MainWindow();
};
#endif
