# Il tuo orologio DW-20 e il firmware nuovo — Guida facilissima 🐣

> **Il mio computer** (annotato qui per non dimenticarlo): **MacBook Air con
> processore Intel**, macOS. Tutta questa guida è scritta per QUESTO computer:
> niente Linux, niente Windows, solo Mac. 💻

Ciao! Questo è il "libro di istruzioni" per mettere dentro il tuo orologio un
**cervello nuovo fatto da noi**.

Prima di iniziare, tre cose che devi sapere:

1. L'orologio è un **piccolissimo computer**. Il "cervello" si chiama firmware.
2. Noi abbiamo **fatto un cervello nuovo** e te lo diamo qui.
3. Per metterlo dentro serve un **cavetto speciale** e un po' di pazienza.

⚠️ **La regola d'oro**: NON saltare mai il passo 5 (il salvataggio). È come
scattare una foto di com'è l'orologio ADESSO, così se sbagliamo qualcosa
possiamo farlo tornare esattamente com'era prima. 📸

---

## 🧸 Cosa fa il cervello nuovo

- Dice l'ora in grande ⏰
- Conta i tuoi passi 👣
- Dice quanta batteria è rimasta 🔋
- Fa un piccolo "bzzz" quando tocchi il bottone 🐝
- Ti lascia sistemare l'ora con il bottone (premendo lungo)

Cosa NON fa ancora: non parla col telefono (niente Bluetooth). Per ora l'orologio
funziona da solo, come un orologio normale ma con i passi.

---

## 🛒 Cosa ti serve

| Cosa | Quanto costa | A cosa serve |
|---|---|---|
| **ST-Link V2** (mini apparecchietto da ~10 €) | ~10 € | È il "corriere" che porta il cervello nuovo dentro l'orologio |
| 3 fili piccoli | ~2 € | Sono la strada su cui cammina il corriere |
| Un cacciavite piccolo | in casa | Per aprire l'orologio |
| **Eventuale adattatore USB-C → USB-A** | ~5 € | Il MacBook Air moderno ha solo porte USB-C, lo ST-Link ha la spina USB-A |

Sul Mac installiamo due cose gratis:
- **gcc-arm-none-eabi** → il "traduttore" che trasforma il codice in linguaggio dell'orologio
- **OpenOCD** → l'interfono per parlare col corriere

Su Mac Intel tutto funziona **in modo nativo**, senza trucchi. ✨

---

## 📦 Passo 1 — Prepara il Mac (15 minuti, solo la prima volta)

### 1a. Gli attrezzi base di Apple
Apri **Terminale** (lo trovi con Spotlight: premi `⌘ + spazio`, scrivi `Terminale`,
Invio). Poi copia-incolla questo e premi Invio:
```bash
xcode-select --install
```
Si apre una finestra: clicca **Installa** e aspetta. (Questo mette `make` e `git`.)

### 1b. Homebrew (il "negozio di app" da Terminale)
Sempre nel Terminale, vai sul sito **brew.sh** e copia il comando di
installazione che trovi in home (è quello che inizia con `/bin/bash -c`).
Incollalo nel Terminale, premi Invio.
Ti chiederà la password del Mac (mentre la scrivi non compare niente: è normale!).
Quando finisce, ti farà eventualmente un consiglio da copiare — copialo e incollalo.

### 1c. Il traduttore e l'interfono
```bash
brew install --cask gcc-arm-embedded
brew install openocd
```
Su Mac Intel si installano le versioni **giuste per il tuo processore**
(Intel), è automatico. 👍

Chiudi e riapri il Terminale, poi controlla che tutto funzioni:
```bash
arm-none-eabi-gcc --version
openocd --version
make --version
```
Tutti e tre devono rispondere con un numero di versione. Se uno dice
"command not found", dimmelo. 🎉

### 1d. Piccola cosa da sapere su macOS
La prima volta che colleghi lo ST-Link, il Mac può chiedere:
**"OpenOCD vuole accedere a un dispositivo USB — Consenti?"** → clicca **Consenti**.
Se il Mac blocca OpenOCD dicendo "sviluppatore non verificato":
**Impostazioni di Sistema → Privacy e sicurezza → scendi in fondo → "Consenti comunque"**.

---

## 🏗️ Passo 2 — Prepara il pacco (compila il cervello nuovo)

Nel Terminale, entra nella cartella del progetto (scaricata da GitHub:
pulsante verde **Code → Download ZIP**, poi doppio clic sul file ZIP):
```bash
cd Downloads/dw20-firmware-main
```
(se la cartella si chiama diversamente, scrivi `cd ` + trascina la cartella
dentro la finestra del Terminale, poi Invio)

Poi:
```bash
make
make test
```
- `make` prepara il file `build/firmware.hex` — è il pacco con dentro il cervello nuovo
- `make test` fa i controlli — deve finire con le parole **ALL TESTS PASSED**

Se finisce così, il pacco è pronto! 🎁
Se no, fermati e copiami qui quello che ha scritto.

---

## 🔍 Passo 3 — Apri l'orologio e trova la porticina segreta

1. Apri il retro dell'orologio con delicatezza (come si apre un uovo 🥚)
2. Dentro trovi una **batteria sottile**: non bucarla, non schiacciarla!
3. Cerca sulla scheda verde **quattro puntini in fila** (si chiamano pad):
   `SWDIO`, `SWCLK`, `GND`, `VDD`
   - Sono la **porticina segreta** del cervello
   - Se non hanno nomi scritti: mandami una foto e ti dico io quali sono
4. Fai una foto a tutto prima di toccare 📷

---

## 🔌 Passo 4 — Collega i 3 fili (la strada del corriere)

Collega lo ST-Link al Mac e l'orologio allo ST-Link, **solo 3 fili**:

| Dallo ST-Link (pin) | All'orologio (pad) |
|---|---|
| Pin 2 (SWCLK) | SWCLK |
| Pin 4 (SWDIO) | SWDIO |
| Un pin dispari (GND) | GND |

⚠️ **NON collegare il pin 1 (3.3V)**! L'orologio è già alimentato dalla sua
batteria. Dare energia da due posti insieme lo può rompere. ❌⚡

Per controllare che il Mac veda il corriere:
```bash
system_profiler SPUSBDataType | grep -B1 -A4 -i st-link
```
Se compare qualcosa tipo "ST-Link" → perfetto! ✅

---

## 📸 Passo 5 — SALVA il cervello vecchio (LA REGOLA D'ORO)

Nel Terminale, sempre dalla cartella del progetto:
```bash
openocd -f interface/stlink.cfg -c "transport select hla_swd" -f target/nrf52.cfg \
    -c "init; halt; dump_image backup_full.bin 0x0 0x80000; shutdown"
```

Poi controlla:
```bash
ls -l backup_full.bin
```
Il numero deve essere **524288**. È la foto completa del cervello vecchio! 📸

Metti questa foto al sicuro (Mac + iCloud/Drive) e chiamala con un nome ricordo:
`backup_sw_v8.11.bin` (v8.11 è la versione che c'era scritta nel tuo orologio).

### E se il Mac dice "APPROTECT"?
Vuol dire che la porticina segreta è **chiusa a chiave** 🔒 e lo sblocco
cancella tutto il cervello vecchio (e la foto non si può fare).
Fermati e dimmi prima di decidere: è una scelta importante, non un errore tuo.

---

## 🚚 Passo 6 — CONSEGNA! (metti il cervello nuovo)

Il grande momento:
```bash
openocd -f interface/stlink.cfg -c "transport select hla_swd" -f target/nrf52.cfg \
    -c "init; halt; program build/firmware.hex verify; reset run; shutdown"
```

Se alla fine legge **verified OK** → è fatta! 🎉🎉🎉
L'orologio si accende da solo con il cervello nuovo.

---

## 👀 Passo 7 — Cosa deve succedere adesso

1. Lo schermo mostra per 1 secondo dei **disegni di prova** (una cornice, dei numeri)
2. Poi compare l'ora: **12:00** ⏰
3. Prova il bottone:
   - **Tocco breve** → pagina passi 👣
   - **Tocco breve** → pagina batteria 🔋
   - **Tocco breve** → torna all'ora ⏰
   - **Premi lungo 2 secondi** → "bzzz", ora puoi cambiare l'ora col bottone

### Problemi? Tabella dei sospetti 🕵️

| Che succede | Perché | Cosa fare |
|---|---|---|
| Schermo tutto nero ma vibra quando tocchi | I fili dello schermo sono "sbagliati" | Mandami foto scheda: sistemiamo i pin, nessun pericolo |
| Schermo nero, non vibra, niente | Servono altri aggiustamenti | Rifai il passo 6; se non cambia, dimmelo |
| OpenOCD non vede l'orologio | Fili male collegati | Controlla i 3 fili e riprova `system_profiler` |
| Mac blocca OpenOCD | Sicurezza macOS | Impostazioni → Privacy e sicurezza → "Consenti comunque" |
| Il Mac dice "APPROTECT" | Porticina chiusa a chiave 🔒 | Torna al passo 5, leggi il box |
| Si riavvia continuamente | Qualcosa non va nel firmware | Dimmelo: lo sistemiamo in fretta |
| **Voglio il cervello vecchio di nuovo** | — | Passo 8 qui sotto! |

---

## ⏪ Passo 8 — Torna al cervello vecchio

Se cambi idea (o vuoi l'orologio com'era):
```bash
openocd -f interface/stlink.cfg -c "transport select hla_swd" -f target/nrf52.cfg \
    -c "init; halt; program backup_sw_v8.11.bin 0x0 verify; reset run; shutdown"
```
L'orologio torna **esattamente com'era prima**: stessa versione, stesso numero
F6:37:5F:66:29:2E, l'app LeFun Health lo ritrova. Come per magari. ✨

---

## 🎨 BONUS — Se i numeri sullo schermo sono mezzi sbagliati

I puntini della scheda possono variare tra orologi "gemelli". Tutti i numeri
dei fili stanno in **un solo file**: `board/dw20_board.h`. Mandami una foto
della scheda e ti dico io quali cambiare. Dopo ogni cambio: `make` + passo 6.

---

## 💛 Ultima parola

- Il cervello nuovo è **controllato e provato**: compila senza errori e supera
  tutti i test automatici (11 su 11 ✅)
- L'unica cosa che nessuno può sapere dal computer è **dove sono i puntini
  sulla TUA scheda** — e per questo esistono la foto del passo 5 e il passo 8
- Avanza piano, un passo alla volta, e chiedi appena qualcosa non torna 🐢

Buon divertimento! 🎉
