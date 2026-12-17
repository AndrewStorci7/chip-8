# Emulatore CHIP-8

Emulatore CHIP-8 del COSMAC-VIP, include le gestione delle varianti moderne (CHIP-48, SUPER-CHIP, XO-CHIP).

##### Link importanti
- Tutorial Blog di [Tobias V. I. Langhoff](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/#instructions)
- Documentazione della libreria [SDL](https://wiki.libsdl.org/SDL3/SDL_SetRenderDrawColor)

---

## Documentazione dello sviluppo

#### Spiegazione

Lo scopo di questo progetto è incentrato sullo studio del funzionamento degli emulatori e come punto di partenza per lo studio di questo ramo dell'informatica ho pensato di iniziare con l'emulatore **CHIP-8** (in verità poi ho capito che è meglio definirlo **interprete di comandi**). Nel corso del progetto sono state anche implementate le varianti per la gestioni dei [**quirk**]() delle varie versioni moderne: **SUPER-CHIP** ed **XO-CHIP** [***17/12/2026 - l'implementazione è ancora in corso***].

### Metodo e ambiente di sviluppo

Lo sviluppo dell'emulatore è stato fatto interamente con il linguaggio `C++ 17` e con l'ausilio della libreria **SDL** per la gestione dei driver audio e video.
Nel progetto è stato configurato **Claude** per il solo scopo di insegnamento e come linea guida, infatti il suo compito non era quello di scrivere codice ma guidarmi al ragionamento per raggungere una soluzione (non è detto che fosse la migliore). A Claude, infatti, è stato vietato esplicitamente tramite il file `.claude/settings.json` di non scrivere in alcun file del progetto, tranne nei file `.md`.

### Dimostrazioni

Queste sono immagini di test stampate direttamente dall'emulatore. Ho utilizzato la suite di [Tobias V. I. Langhoff](https://github.com/Timendus/chip8-test-suite/tree/main/bin).

##### Test 1 della suite di Tobias
![Foto visuale del test 1 della suite di Tobias](doc/assets/test1-chip8.jpg)

##### Test 2 della suite di Tobias
![Foto visuale del test 2 della suite di Tobias](doc/assets/test2-chip8.jpg)
