Project4 – Pong för DTEK‑V
==========================

Det här projektet är en komplett Pong-port till DTEK‑V-hårdvaran. All rendering sker direkt mot VGA-minnet och inmatning läses via tio-switcharna på brädan.

Bygga spelet
------------
1. Se till att `riscv32-unknown-elf`-toolchainen finns i PATH.
2. Gå in i `src/` och kör:
   ```
   make clean
   make
   ```
3. Efter byggt stek genereras `main.elf`, `main.bin` och `main.elf.txt`. RWX-varningen från `ld` är normal.

Köra på hårdvaran
-----------------
1. Starta JTAG-servern:
   ```
   killall jtagd
   jtagd --user-start
   ```
2. Ladda ner binären till kortet:
   ```
   dtekv-run main.bin
   ```
3. Konsolen visar bannern och spelet startar direkt.

Styrning (tio-switchar)
-----------------------
| Switch | Funktion                 |
|--------|--------------------------|
| 0      | Vänster paddel nedåt     |
| 1      | Vänster paddel uppåt     |
| 2      | Höger paddel nedåt       |
| 3      | Höger paddel uppåt       |
| 4      | PLAY / start / rematch   |
| 5      | PAUSE (håll inne för paus) |
| 6      | STOP / tillbaka till meny |

Nyckelfiler
-----------
- `boot.S` – initierar stack, maskar avbrott och hoppar till main.
- `dtekv-lib.c` – UART-utskrifter och trap-hantering.
- `main.c` – hela spel-loopen (meny → match → game over).
- `timer.c` och `klocka.c` – driver den visade matchklockan.
- `animation.c` – sprites för knappar, game over, m.m.
- `input.c` – läser tio-switchar och flyttar paddlarna.

Tips
----
- För VGA-simulering, definiera `VGA_SIMULATION` i `CFLAGS` och använd `presentFrame()`.
- `main.elf.txt` (objdump) är praktiskt vid felsökning av adresser och symboler.

Instruktioner från kurs-PM (sammanfattning)
------------------------------------------
- Projektet är ett mini-projekt på DTEK-V med grupper om högst två personer.
- All utveckling sker på DTEK-V, men ni får lägga till extra hårdvara via GPIO.
- Prestudiefasen räcker fram till inlämningen av DRAFT-abstracten; då ska idén vara beslutad.
- Projektexempel: datahantering, externa sensorer, VGA-spel (Pong, Snake, Tetris).
- Krav:
  * Kör på DTEK-V
  * Ska vara interaktivt och “icke-trivialt”
  * Skrivs i C eller ASM med kursens toolchain
- Siktar du på A/B måste du göra en prestanda-analys (2-sidors rapport) innan EXPO. Utan den är högsta slutbetyg C.
- Extended abstract:
  * DRAFT (PDF) via Canvas mitt i kursen – titel, mål/krav, lösning, verifiering.
  * Slutversion klar innan EXPO (tas med till EXPO, ej Canvas). Den ska beskriva vad som faktiskt gjorts.
  * Innehåll: Titel, Objective/Requirements, Solution, Verification, Contributions, Reflections.
- Samarbeta gärna men se till att kodansvaret är tydligt (50/50). Markera i koden vem som gjort vad.
- Vid EXPO ska projektet fungera, abstract tas med och ni gör en kort demo. Alla i gruppen ska vara närvarande.
