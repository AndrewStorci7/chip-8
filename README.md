# chip-8
Emulatore CHIP-8 del COSMAC-VIP, include le gestione delle varianti moderne (CHIP-48, SUPER-CHIP, XO-CHIP).

Tutorial Blog di [Tobias V. I. Langhoff](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/#instructions)

Documentazione a [SDL](https://wiki.libsdl.org/SDL3/SDL_SetRenderDrawColor)

---

## Cos'è il CHIP-8

Il CHIP-8 non è una console vera. È una **macchina virtuale** inventata nel 1977 da Joseph Weisbecker per far girare piccoli giochi sui microcomputer di allora, come il COSMAC VIP. Esisteva solo come software. Per questo è il punto di partenza classico: è abbastanza semplice da emulare in pochi giorni, ma ha tutti i pezzi di un emulatore vero (CPU, memoria, schermo, input, timer). Ci giri giochi come Pong, Tetris e Space Invaders.

## L'"hardware" da emulare

| Componente | Specifiche |
|---|---|
| **Memoria** | 4 KB (indirizzi da `0x000` a `0xFFF`). I programmi si caricano a partire da `0x200` |
| **Registri** | 16 registri da 8 bit, da `V0` a `VF`. `VF` fa anche da flag (riporto, collisioni) |
| **Registro I** | 16 bit, punta a un indirizzo di memoria (di solito agli sprite) |
| **PC** | Program counter: l'indirizzo dell'istruzione corrente |
| **Stack** | Contiene gli indirizzi di ritorno delle subroutine (16 livelli) |
| **Timer** | Due contatori, *delay* e *sound*, che scendono di 1 sessanta volte al secondo. Finché il sound timer è sopra zero, suona un beep |
| **Schermo** | 64×32 pixel, bianco e nero |
| **Tastiera** | 16 tasti esadecimali (da 0 a F) |
| **Font** | Sprite già pronti per le cifre da 0 a F, 5 byte ciascuno, che metti tu in memoria |

## Come gira: il ciclo fetch → decode → execute

Il cuore di ogni emulatore è un ciclo infinito:

1. **Fetch**: legge 2 byte dalla memoria all'indirizzo del PC (ogni istruzione è lunga 2 byte), li unisce in un numero a 16 bit e avanza il PC di 2.
2. **Decode**: capisce di che istruzione si tratta guardando le sue cifre esadecimali.
3. **Execute**: esegue l'istruzione.

Intanto, 60 volte al secondo, aggiorna i timer e ridisegna lo schermo.

Le istruzioni sono circa 35. Prendiamo per esempio `0x6A05`:
- la prima cifra (`6`) dice il tipo: "imposta un registro";
- `X = A`: il registro è `VA`;
- `NN = 05`: il valore è 5.

Quindi significa `VA = 5`.

Le altre istruzioni seguono lo stesso schema, con poche variabili che ritornano sempre: `X` e `Y` (numeri di registro), `N` (4 bit), `NN` (8 bit), `NNN` (un indirizzo a 12 bit).

## L'istruzione più interessante: disegnare

`DXYN` disegna uno sprite alto `N` righe alle coordinate `(VX, VY)`. I pixel non vengono semplicemente accesi: vengono combinati con quelli già sullo schermo tramite **XOR**. Se un pixel acceso si spegne, `VF` diventa 1, e così il gioco sa che c'è stata una collisione. Disegnando due volte lo stesso sprite lo cancelli, ed è così che i giochi lo muovono.

## Il percorso consigliato

Il trucco è non implementare tutto subito. Con **solo 6 istruzioni** riesci già a far girare la ROM di test "IBM Logo", che disegna il logo IBM sullo schermo:

- `00E0`: pulisce lo schermo
- `1NNN`: salta all'indirizzo NNN
- `6XNN`: VX = NN
- `7XNN`: VX += NN
- `ANNN`: I = NNN
- `DXYN`: disegna

Vedere quel logo apparire è il primo grande traguardo. Dopo aggiungi le altre istruzioni una per volta e le verifichi con la **chip8-test-suite di Timendus**, una raccolta di ROM che controllano che ogni istruzione funzioni. Come riferimento ci sono la guida di **Tobias V. Langhoff** ("Guide to making a CHIP-8 emulator"), che spiega cosa fare senza darti il codice, e il documento tecnico di **Cowgod** per la lista completa delle istruzioni.

Un'avvertenza utile da subito: alcune istruzioni si comportano in modo leggermente diverso nelle varie versioni storiche del CHIP-8. Se un gioco funziona male, spesso il motivo è questo e non un tuo bug.

Per lo schermo e la tastiera ti serve una libreria grafica semplice: **SDL2** o **raylib** se usi C/C++, **pygame** se usi Python.

## Lista delle istruzioni completa:

Il CHIP-8 classico ha 35 istruzioni (opcode da 2 byte in big-endian), dove `nnn` è un indirizzo a 12 bit, `kk` o `nn` un valore a 8 bit, e `x` / `y` indicano i registri a 8 bit `V0–VF` (con `VF` spesso usato come flag di riporto/prestito o collisione). Puoi consultare una tabella in italiano nella guida alla programmazione CHIP-8 su SomeBitsOfMe o i riferimenti completi nel Chip-8 Instruction Set e nel CHIP-8 Instruction Set PDF.

Controllo flusso e subroutine

* 0nnn (SYS addr): chiama una routine macchina all'indirizzo nnn (ignorata nei moderni emulatori).
* 00EE (RET): ritorna da una subroutine.
* 1nnn (JP addr): salta all'indirizzo nnn.
* 2nnn (CALL addr): chiama la subroutine all'indirizzo nnn.
* Bnnn (JP V0, addr): salta all'indirizzo nnn + V0.

Salti condizionali

* 3xkk (SE Vx, byte): salta l'istruzione successiva se Vx == kk.
* 4xkk (SNE Vx, byte): salta l'istruzione successiva se Vx != kk.
* 5xy0 (SE Vx, Vy): salta l'istruzione successiva se Vx == Vy.
* 9xy0 (SNE Vx, Vy): salta l'istruzione successiva se Vx != Vy.

Caricamento, matematica e logica

* 6xkk (LD Vx, byte): imposta Vx = kk.
* 7xkk (ADD Vx, byte): imposta Vx = Vx + kk (senza modificare VF).
* 8xy0 (LD Vx, Vy): imposta Vx = Vy.
* 8xy1 (OR Vx, Vy): imposta Vx = Vx OR Vy.
* 8xy2 (AND Vx, Vy): imposta Vx = Vx AND Vy.
* 8xy3 (XOR Vx, Vy): imposta Vx = Vx XOR Vy.
* 8xy4 (ADD Vx, Vy): somma Vx + Vy in Vx; imposta VF = 1 se c'è riporto (> 255), altrimenti 0.
* 8xy5 (SUB Vx, Vy): imposta Vx = Vx - Vy; VF = 1 se Vx >= Vy (nessun prestito), altrimenti 0.
* 8xy6 (SHR Vx {, Vy}): sposta Vx a destra di 1 bit (Vx >> 1); VF riceve il bit meno significativo uscente.
* 8xy7 (SUBN Vx, Vy): imposta Vx = Vy - Vx; VF = 1 se Vy >= Vx, altrimenti 0.
* 8xyE (SHL Vx {, Vy}): sposta Vx a sinistra di 1 bit (Vx << 1); VF riceve il bit più significativo uscente.
* Annn (LD I, addr): imposta il registro indice I = nnn.
* Cxkk (RND Vx, byte): imposta Vx = (byte casuale) AND kk.
* Fx1E (ADD I, Vx): imposta I = I + Vx.

Grafica e input

* 00E0 (CLS): pulisce lo schermo (64x32 monocromatico).
* Dxyn (DRW Vx, Vy, nibble): disegna uno sprite largo 8 pixel e alto n righe alle coordinate (Vx, Vy) tramite XOR; imposta VF = 1 se viene spento almeno un pixel già acceso (collisione), altrimenti 0.
* Ex9E (SKP Vx): salta l'istruzione successiva se il tasto con valore Vx è premuto.
* ExA1 (SKNP Vx): salta l'istruzione successiva se il tasto con valore Vx non è premuto.

Timer, font e memoria

* Fx07 (LD Vx, DT): imposta Vx con il valore del delay timer.
* Fx0A (LD Vx, K): attende la pressione di un tasto e salva il suo valore in Vx.
* Fx15 (LD DT, Vx): imposta il delay timer a Vx.
* Fx18 (LD ST, Vx): imposta il sound timer a Vx.
* Fx29 (LD F, Vx): imposta I all'indirizzo dello sprite del carattere esadecimale in Vx.
* Fx33 (LD B, Vx): salva in memoria da I, I+1 e I+2 le cifre decimali (centinaia, decine, unità) di Vx.
* Fx55 (LD [I], Vx): copia i registri da V0 a Vx in memoria a partire da I.
* Fx65 (LD Vx, [I]): legge dalla memoria a partire da I e riempie i registri da V0 a Vx.
