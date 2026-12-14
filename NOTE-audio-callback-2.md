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

Restano aperti anche i punti di `NOTE-audio-callback.md` non ancora toccati
(ordine nel costruttore, spegnimento del flag nel loop principale, pulizia della classe).
