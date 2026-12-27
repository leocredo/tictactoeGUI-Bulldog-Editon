<p align="center">
  <img src="assets/bulldog-logo.jpg" alt="Logo di Bulldog Edition" width="240">
</p>

# Tic Tac Toe — Bulldog Edition 🐶

Una versione locale del gioco del tris con interfaccia grafica, scritta in C++ con GTKMM 4.

## Funzionalità

- Due giocatori sullo stesso computer: X contro O
- Griglia 3×3 con un menu iniziale
- Rilevamento automatico di vittorie e pareggi
- Possibilità di rigiocare o tornare al menu
- Interfaccia responsive con stile personalizzato

## Requisiti

- Compilatore C++
- [Meson](https://mesonbuild.com/)
- [Ninja](https://ninja-build.org/)
- GTKMM 4

Su Ubuntu o Debian:

```bash
sudo apt install g++ meson ninja-build libgtkmm-4.0-dev
```

## Compilazione ed avvio

```bash
cd src
meson setup build
meson compile -C build
./build/tictactoeGUI
```

## Test

```bash
cd src
meson test -C build
```

## Crediti

Fork di [Pogdie/tictactoeGUI](https://github.com/Pogdie/tictactoeGUI).
