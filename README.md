# Project: Pong Game for IS1500 (RISC-V, Bare Metal C)

## Description
This project implements a Pong game on the IS1500 RISC-V development board. The VGA output is memory-mapped, and the player input comes directly from the board’s GPIO switches/buttons. No timer interrupts are used; a polling-based loop updates the ball and paddlarna.

## How to Compile
1. Open a terminal in the project root.
2. Run:
   ```bash
   make clean
   make
   ```
3. The build produces `main.elf`, `main.bin`, and `main.elf.txt` in `src/`.

## How to Run on the Development Board
1. Connect USB-Blaster och VGA-kabeln.
2. Starta JTAG-servern (`killall jtagd; jtagd --user-start` eller motsv KTH-server).
3. Kör:
   ```bash
   dtekv-run main.bin
   ```

## Controls
- Switch 0/1: vänster paddel ned/upp.
- Switch 2/3: höger paddel ned/upp.
- Switch 4: PLAY/start/rematch.
- Switch 5: PAUSE (håll inne).
- Switch 6: STOP/tillbaka till meny.

## Authors
- Silan Cetinkaya — game logic, graphics, ball physics, timer + dokumentation.
- Zeynep Öztürk — switch input, hårdvarutimern, registerintegration.

# Project4 – Pong för DTEK-V

Det här repo:t innehåller en komplett Pong-port för DTEK‑V-plattformen. Grafiken skrivs direkt mot VGA-minnet, inmatning sker via tio-switcharna och spelet körs antingen på kortet eller i VGA-simulering.

## Bygga

1. Se till att `riscv32-unknown-elf`-toolchainen finns i PATH.
2. Från `src/`:
   ```bash
   make clean
   make
   ```
   Det genererar `main.elf`, `main.bin` och `main.elf.txt`. RWX-varningen från `ld` är förväntad eftersom vi kör utan OS.

## Köra på hårdvara

1. Starta JTAG-servern:
   ```bash
   killall jtagd
   jtagd --user-start
   ```
2. Ladda ner binären:
   ```bash
   dtekv-run main.bin
   ```
3. Konsolen visar välkomstbannern och går sedan in i spel-loopen.

## Styrning (tio-switchar)

| Switch | Funktion                |
|--------|-------------------------|
| 0      | Vänster paddel nedåt    |
| 1      | Vänster paddel uppåt    |
| 2      | Höger paddel nedåt      |
| 3      | Höger paddel uppåt      |
| 4      | PLAY / start / rematch  |
| 5      | PAUSE (hålls in)        |
| 6      | STOP / tillbaka till meny |

## Arkitektur i korthet

- `boot.S` initierar stack, maskar avbrott och hoppar till `main`.
- `dtekv-lib.c` innehåller UART-debug och trap-hanterare.
- `main.c` implementerar hela spelets tillståndsmaskin (meny → spel → gameover).
- `timer.c` + `klocka.c` driver matchklockan som visas längst upp på skärmen.
- `animation.c` hanterar sprites, knappar och game-over-grafik.
- `input.c` läser tio-switcharna och flyttar paddlarna.

## Tips

- Vid felsökning av grafik: sätt `#define VGA_SIMULATION` i `CFLAGS` eller kör `presentFrame()`-spåret i `main.c`.
- `main.elf.txt` visar disassemblerad kod från `objdump -D` och är praktisk när man behöver kontrollera adresslayouten.

## Arbetsfördelning

- **Silan Cetinkaya** – byggde upp hela renderingstacken (grafikrutiner, sprites i `animation.c`, färgscheman i `graphics.c`), implementerade poängräkning och ritsiffror i `points.c`, skrev paddellogiken och spelgluen i `paddle.c`/`main.c`, samt byggde timergränssnittet (`timer.c`) och dokumentation (`README.md/.txt`).
- **Zeynep Öztürk** – ansvarade för inmatning och hårdvaru-timing: implementerade tio-switchläset i `input.c`, hårdvarutimern och dess registerkod i `klocka.c`, samt såg till att handshake mot DTEK‑V:s register fungerade under alla speltilstånd.
