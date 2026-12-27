project('tictactoeGUI', 'cpp')
gtkmmdep = dependency('gtkmm-4.0')
executable('tictactoeGUI', 'main.cpp', 'mainWindow.h', 'mainWindow.cpp', 'engine.h', 'engine.cpp', dependencies : gtkmmdep)

engine_test = executable(
  'engine_test',
  'engine.cpp',
  'engine_test.cpp',
)
test('engine', engine_test)
