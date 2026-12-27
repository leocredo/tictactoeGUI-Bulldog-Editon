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

## Download
Le versioni precompilate sono nella [release GitHub](https://github.com/leocredo/tictactoeGUI-Bulldog-Editon/releases/tag/v1.0.0):
- Windows x64: [ZIP portatile](https://github.com/leocredo/tictactoeGUI-Bulldog-Editon/releases/download/v1.0.0/TicTacToe-Bulldog-v1.0.0-windows-x64.zip)
- Linux x86_64 (glibc 2.36 o superiore): [AppImage](https://github.com/leocredo/tictactoeGUI-Bulldog-Editon/releases/download/v1.0.0/TicTacToe-Bulldog-v1.0.0-x86_64.AppImage) o [archivio portatile](https://github.com/leocredo/tictactoeGUI-Bulldog-Editon/releases/download/v1.0.0/TicTacToe-Bulldog-v1.0.0-linux-x86_64.tar.gz), senza installazione di GTK

## Crediti

Fork di [Pogdie/tictactoeGUI](https://github.com/Pogdie/tictactoeGUI).
