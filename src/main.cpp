#include <gtkmm/application.h>
#include <mainWindow.h>

int main(int argc, char *argv[]) {
  auto app = Gtk::Application::create("com.leocredo.bulldog-tictactoe");
  return app->make_window_and_run<MainWindow>(argc, argv);
}
