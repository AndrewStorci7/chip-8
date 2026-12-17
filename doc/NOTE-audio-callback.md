# Note: callback audio (da riprendere)

Lo stato della revisione della callback in `src/audio.cpp`.

Già a posto: `Sint16` come tipo dei campioni e `VOLUME` (ora circa 3276, non più 0).

## I tre equivoci da cui nascono quasi tutti i problemi

### 1. Il flag ha due significati diversi
Nel codice `flag` vuol dire sia "il beep è acceso/spento", deciso dal thread principale in base al timer,
sia "questo campione è alto/basso" (righe ~54-58). Sono due informazioni diverse.

Inoltre la callback ora **scrive** il flag. Ricorda la divisione dei compiti:

| | Thread principale (60 Hz) | Callback (thread SDL) |
|---|---|---|
| legge | `timer.sound` | `flag` |
| scrive | `flag` | campioni nello stream, `idx_cicle` |

Il flag va solo **letto**. Alto o basso lo decidi con `idx_cicle` e lo scrivi **nel campione**, non nel flag.

### 2. Un campione = un passo
Ci sono due cicli annidati: per **ogni** campione `i` viene percorso **tutto** il ciclo dell'onda `b`.
Domanda: per *un solo* campione, quante posizioni dell'onda bisogna consumare? Una o cento?

### 3. Byte o bit?
`additional_amount * 16`: il 16 viene dai 16 bit. Ma `additional_amount` è in **byte**,
e un campione occupa **2 byte**. Per ottenere il numero di campioni devi moltiplicare o dividere? E per cosa?

## Esercizio: compila la tabella (senza codice)

Ipotesi: ciclo di **4** campioni (metà = 2), flag **acceso**, `idx_cicle = 1` all'inizio della chiamata,
`VOLUME = 10`, SDL chiede **6 byte**.

| campione `i` | `idx_cicle` prima | valore scritto | `idx_cicle` dopo |
|---|---|---|---|
| 0 | 1 | ? | ? |
| 1 | ? | ? | ? |
| 2 | ? | ? | ? |

- Quanti campioni hai dovuto riempire?
- Con che valore arriva `idx_cicle` alla chiamata successiva?
- Se il flag fosse spento, cosa cambierebbe nella tabella, e cosa no?

Una volta compilata la tabella, la struttura del codice viene fuori da sola.

## Altri punti aperti

- **Invio dei campioni**: alla fine della callback vanno mandati a SDL con `SDL_PutAudioStreamData`.
  La lunghezza va in **byte**.
- **Condizione alto/basso**: attenzione all'off-by-one. Verifica gli estremi (prima posizione,
  ultima, quella sul confine). Ricava metà e lunghezza del ciclo da `SAMPLE_RATE` e dalla frequenza del tono
  invece di scrivere `50`/`100` direttamente nel codice.
- **Ordine nel costruttore** (`src/audio.cpp`): subito dopo `SDL_ResumeAudioStreamDevice` la callback può
  partire, ma `flag` e `idx_cicle` non sono ancora inizializzati. Come dar loro un valore **prima** di tutto?
  (Guarda come è inizializzato `stream` in `inc/audio.h`.)
- **Loop principale** (`src/chip8.cpp`, fine di `start()`): il flag diventa 1 quando `timer.sound > 0`.
  Quando torna a 0?
- **Ancora da fare in `chip8_audio`**: vietare copia e assegnamento, controllare che `stream` non sia `nullptr`,
  rendere privati `flag`/`idx_cicle` ed esporre un metodo pubblico per accendere/spegnere il suono.
- **VLA** (`Sint16 samples[n]` con `n` noto a runtime): è un'estensione di GCC, non C++ standard.
  In C++ standard si usa `std::vector`.

## Rimandati (da `TODO.md`)

- Quirk dello shift `8XY6`/`8XYE` (COSMAC vs CHIP-48/SCHIP), da verificare con `5-quirks.ch8`.
- `case 0x000E` in `decode` senza `break`, da sistemare con la tastiera.
- Ritardo dell'ultimo carattere in `3-corax+`.
- Renderer che fallisce dopo la creazione della finestra: finestra non distrutta (RAII / `unique_ptr` con deleter).

Test finale per l'audio: `tests/7-beep.ch8`.

# Note: callback audio, seconda revisione (da riprendere)

Seguito di `NOTE-audio-callback.md`. Revisione di `src/audio.cpp:40-63`.

Già chiarito: flag solo letto nella callback, un solo ciclo, numero di campioni = `additional_amount / 2`,
condizione alto/basso con `>= metà`, ALTO = `VOLUME` e BASSO = `-VOLUME` (onda centrata sullo zero, niente offset DC).

La struttura c'è: flag letto, un solo ciclo, `SDL_PutAudioStreamData` al suo posto nella logica.
Restano quattro cose, dalla più importante.

## 1. Il ciclo dell'onda e il buffer sono due cose diverse (righe 47, 51, 57)

Ora la lunghezza del ciclo è `size`, cioè quanti campioni SDL chiede in quella chiamata,
e `idx_cicle` viene preso da `i`.

- La lunghezza dell'onda dovrebbe cambiare a seconda di quanti byte chiede SDL?
  Da cosa dipende, invece, la nota che senti? (Rileggi `NOTE-audio-callback.md`, riga 52.)
- Rifai la tabella con il codice così com'è: `idx_cicle = 1` all'inizio, 3 campioni.
  Il valore con cui arriva `idx_cicle` viene usato o viene sovrascritto?
  Che fine fa la continuità tra una chiamata e l'altra, cioè lo scopo del commento in `audio.h:24-25`?

## 2. Righe 51-55

Confronta i due rami: cosa scrivono?

## 3. Riga 58

- Quante volte viene chiamata `SDL_PutAudioStreamData` in una callback? E quante ne servono?
- `size` è in campioni o in byte?

## 4. Tipo di `idx_cicle` (`audio.h:26`)

È un `uint8_t`. Fino a che valore arriva? Una volta che avrai la lunghezza del ciclo, tienilo a mente.

## Da dove ripartire

Comincia dalla 1, perché cambia la forma di tutto il resto.
Cosa rappresenta per te `idx_cicle` adesso, e cosa dovrebbe rappresentare?

