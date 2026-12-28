<p align="center">
  <img src="assets/icona.png" alt="Icona di Bulldog Edition" width="240">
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
Scegli il pacchetto per il tuo sistema nella [release v1.1.1](https://github.com/leocredo/tictactoeGUI-Bulldog-Editon/releases/tag/v1.1.1). Non serve scaricare i file **Source code**: sono solo per chi vuole compilare il progetto.

- **Windows 10/11 x64** — [Scarica il pacchetto ZIP](https://github.com/leocredo/tictactoeGUI-Bulldog-Editon/releases/download/v1.1.1/TicTacToe-Bulldog-v1.1.1-windows-x64.zip), estrailo e avvia `Start.bat`. GTK e MSYS2 sono inclusi.
- **Linux x86_64** — [Scarica l'AppImage](https://github.com/leocredo/tictactoeGUI-Bulldog-Editon/releases/download/v1.1.1/TicTacToe-Bulldog-v1.1.1-x86_64.AppImage) (glibc 2.36 o superiore). Se il sistema non supporta FUSE, usa l'[archivio portatile](https://github.com/leocredo/tictactoeGUI-Bulldog-Editon/releases/download/v1.1.1/TicTacToe-Bulldog-v1.1.1-linux-x86_64.tar.gz) ed esegui `AppRun`.

## Crediti

Fork di [Pogdie/tictactoeGUI](https://github.com/Pogdie/tictactoeGUI).
