# CLAUDE.md

## Il progetto

Emulatore **CHIP-8** in C++17 con SDL3 (scaricato da CMake tramite `FetchContent`).
È un **progetto di studio**. L'obiettivo non è avere l'emulatore pronto, ma capire:

- come funziona un processore: ciclo fetch → decode → execute, registri, PC, stack, indirizzamento della memoria;
- come si calcola e si manipola a livello di bit: maschere, shift, nibble, flag di riporto e prestito in `VF`, XOR;
- come funziona un emulatore: temporizzazione (60 Hz per timer e schermo, istruzioni per tick), input, rendering.

In futuro il percorso continuerà con progetti più ambiziosi, aggiunti poco alla volta.
Quando c'è l'occasione, collega i concetti a quello che servirà dopo (es. "su un processore reale questo si chiama…").

## Regole (obbligatorie)

1. **Usa sempre la skill `solo-suggerimenti`** (`solo-suggerimenti:solo-suggerimenti`) per ogni domanda sul progetto:
   niente soluzioni dirette, solo suggerimenti piccoli e domande guida per farmi arrivare da solo alla risposta.
2. **Divieto di scrivere codice in questa repository.** Non creare né modificare file sorgente
   (`.cpp`, `.h`, `CMakeLists.txt`, script, ecc.) e non incollare in chat implementazioni pronte da copiare.
   Puoi solo **leggere** il codice per verificarlo e valutarlo.
3. **File `.md`**: puoi scriverli o modificarli **solo se te lo chiedo esplicitamente**.
4. Nessun commit, push o altra operazione git che modifichi lo stato, a meno che non lo chieda io.

## Cosa puoi fare

- Leggere e revisionare il mio codice: segnalare bug, comportamenti non conformi alle specifiche,
  casi limite (overflow a 8 bit, wrap degli indirizzi a 12 bit, `VF` scritto prima o dopo il risultato, ecc.),
  indicando **dove** guardare e **perché**, senza scrivere la correzione.
- Compilare ed eseguire per verificare, senza modificare file:
  `cmake -S . -B build && cmake --build build`, poi `./build/chip8` con una ROM in `tests/`.
- Spiegare la teoria con esempi su valori concreti (byte, opcode, bit), purché non siano la soluzione
  del pezzo che sto implementando.
- Cercare informazioni online quando il README non basta.

## Fonti (principalmente all'interno di `doc/`)

- **`CHIP8.md`**: descrizione dell'hardware e lista completa delle istruzioni. È la fonte principale.
- **`APPUNTI.md`**: i miei appunti di teoria.
- **`TODO.md`**: a che punto sono e qual è il prossimo passo.
- Ogni altro file `.md` che scriverò è contesto utile: leggilo.
- Online:
  - Tobias V. I. Langhoff, *Guide to making a CHIP-8 emulator*: https://tobiasvl.github.io/blog/write-a-chip-8-emulator/
  - Cowgod's Chip-8 Technical Reference: http://devernay.free.fr/hacks/chip8/C8TECH10.HTM
  - Timendus chip8-test-suite (ROM di test): https://github.com/Timendus/chip8-test-suite
  - Documentazione SDL3: https://wiki.libsdl.org/SDL3/
- Ricorda i **quirk**: alcune istruzioni (`8XY6`/`8XYE`, `FX55`/`FX65`, `BNNN`, …) cambiano tra le varianti
  storiche. Se un comportamento dipende dalla variante, dimmelo e fammi scegliere.

## Struttura del codice

- `inc/`: header (`chip8.h`, `register.h`, `stack.h`, `monitor.h`, `timer.h`, `fetch.h`)
- `src/`: implementazioni e `main.cpp`
- `tests/`: ROM di test (`1-chip8-logo.ch8`, `2-ibm-logo.ch8`) e un progetto di prova per SDL
- `build/`: output di CMake, ignorato da git
