# Appunti di teoria

## I registri

I registri sono le **variabili della CPU**: pochissimi, piccolissimi, ma sono l'unico posto dove le istruzioni possono fare calcoli. Nel CHIP-8 ognuno ha un compito:

| Registro | Dimensione | A cosa serve |
|---|---|---|
| `V0`–`VE` | 8 bit | Numeri di uso generale (0–255): coordinate, contatori, punteggi… |
| `VF` | 8 bit | Come gli altri, ma certe istruzioni lo usano come *flag* (collisione, riporto) |
| `I` | 16 bit | Un **indirizzo** di memoria, di solito quello di uno sprite |
| `PC` | 16 bit | L'indirizzo della prossima istruzione da eseguire |

Un registro `V` da 8 bit arriva al massimo a 255, mentre la memoria va fino a `0xFFF` (4095): un `V` non può contenere un indirizzo completo. Per questo esiste `I`. I compiti sono divisi: i `V` contengono **valori**, `I` contiene **dove** si trova qualcosa.

## Come si disegna uno sprite

Uno sprite è solo una sequenza di byte in memoria, **un byte per ogni riga**. Ogni bit a 1 è un pixel acceso. Per esempio, se a partire dall'indirizzo `0x300` ci sono questi 3 byte:

```
0x300:  0xF0  →  1111 0000  →  ████....
0x301:  0x90  →  1001 0000  →  █..█....
0x302:  0xF0  →  1111 0000  →  ████....
```

Per disegnarlo, un programma fa più o meno così:

1. `ANNN` con NNN = `300` → `I` punta allo sprite;
2. `6XNN` due volte → mette le coordinate in due registri V, per esempio `V1 = 10` e `V2 = 5`;
3. `D123` → "disegna lo sprite che sta a `I`, alto **3** righe, alle coordinate contenute in **V1** e **V2**".

Attenzione: `D123` dice "**1**" e "**2**", cioè quali registri leggere, non "10" e "5". Le coordinate vere stanno *dentro* quei registri.

Lo sprite è un piccolo rettangolo di 8×N pixel, e (`V1`, `V2`) indica dove va a finire il suo **angolo in alto a sinistra** sullo schermo. Ogni pixel acceso dello sprite viene combinato con lo **XOR** sul pixel dello schermo che gli sta sotto.

## Esercizio di verifica

Nell'esempio, il pixel in alto a sinistra dello sprite finisce sullo schermo nella colonna 10, riga 5. In quale colonna e in quale riga finisce l'ultimo pixel acceso della riga in basso?
