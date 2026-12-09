# chip-8

Emulator for a CHIP-8, firat oh aspe ti learn how emulatore works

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