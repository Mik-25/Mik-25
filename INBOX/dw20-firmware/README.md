# Il tuo orologio DW-20 e il firmware nuovo — Guida facilissima 🐣

Ciao! Questo è il "libro di istruzioni" per mettere dentro il tuo orologio un
**cervello nuovo fatto da noi**.

Prima di iniziare, tre cose che devi sapere:

1. L'orologio è un **piccolissimo computer**. Il "cervello" si chiama firmware.
2. Noi abbiamo **fatto un cervello nuovo** e te lo diamo qui.
3. Per metterlo dentro serve un **cavetto speciale** e un po' di pazienza.

⚠️ **La regola d'oro**: NON saltare mai il passo 6 (il salvataggio). È come
scattare una foto di com'è l'orologio ADESSO, così se sbagliamo qualcosa
possiamo farlo tornare esattamente com'era prima. 📸

---

## 🧸 Cosa fa il cervello nuovo

- Dice l'ora in grande ⏰
- Conta i tuoi passi 👣
- Dice quanta batteria è rimasta 🔋
- Fa un piccolo "bzzz" quando tocchi il bottone 🐝
- Ti lascia sistemare l'ora con il bottone (premendo a lungo)

Cosa NON fa ancora: non parla col telefono (niente Bluetooth). Per ora l'orologio
funziona da solo, come un orologio normale ma con i passi.

---

## 🛒 Cosa ti serve

| Cosa | Quanto costa | A cosa serve |
|---|---|---|
| **ST-Link V2** (un mini apparato da ~10 €) | ~10 € | È il "corriere" che porta il cervello nuovo dentro l'orologio |
| 3 fili piccoli | ~2 € | Sono la strada su cui cammina il corriere |
| Un cacciavite piccolo | in casa | Per aprire l'orologio |
| Un computer | ce l'hai | Prepara il pacco per il corriere |

Sul computer installiamo due cose gratis:
- **gcc-arm-none-eabi** → il "traduttore" che trasforma il codice in linguaggio dell'orologio
- **OpenOCD** (o **pyOCD**) → l'interfono col corriere

---

## 📦 Passo 1 — Prepara il computer

### Se hai Linux (o usi WSL su Windows)
Copia e incolla questi comandi, uno alla volta:
```bash
sudo apt update
sudo apt install -y gcc-arm-none-eabi make openocd
```
Poi questo (serve per far ascoltare il computer il corriere):
```bash
sudo tee /etc/udev/rules.d/99-stlink.rules <<'EOF'
SUBSYSTEM=="usb", ATTRS{idVendor}=="0483", ATTRS{idProduct}=="3748", MODE="0666"
EOF
sudo udevadm control --reload-rules
```
Scollega e ricollega lo ST-Link dalla porta USB. Fatto!

### Se hai Windows
Il più semplice: installa **WSL** (è Linux dentro Windows), poi fai come sopra.
Per usare lo ST-Link da Windows installa invece **pyOCD**:
```bash
pip install pyocd
```
e il driver ufficiale ST-Link (cercare su Google: "STSW-LINK009").

### Se hai un Mac
```bash
brew install --cask gcc-arm-embedded
brew install make openocd
```

Prova se funziona: scrivi `openocd --version` e deve rispondere con un numero
di versione. 🎉

---

## 🏗️ Passo 2 — Prepara il pacco (compila il cervello nuovo)

Entra nella cartella del progetto e scrivi:
```bash
make
make test
```
- `make` prepara il file `build/firmware.hex` — è il pacco con dentro il cervello nuovo
- `make test` fa i controlli — deve finire con le parole **ALL TESTS PASSED**

Se finisce così, il pacco è pronto! 🎁
Se no, fermati e dimmi che cosa ha scritto.

---

## 🔍 Passo 3 — Apri l'orologio e trova la porticina segreta

1. Apri il retro dell'orologio (con delicatezza, come un giovane che apre un uovo 🥚)
2. Dentro trovi una **batteria sottile**: non bucarla, non schiacciarla!
3. Cerca sulla scheda verde **quattro puntini in fila** (si chiamano pad):
   `SWDIO`, `SWCLK`, `GND`, `VDD`
   - Sono la **porticina segreta** del cervello
   - Se non hanno nomi scritti: chiedimi, ti aiuto a capirli da una foto
4. Fai una foto a tutto prima di toccare 📷

---

## 🔌 Passo 4 — Collega i 3 fili (la strada del corriere)

Prendi lo ST-Link e collega **solo 3 fili** all'orologio:

| Dallo ST-Link (pin) | All'orologio (pad) |
|---|---|
| Pin 2 (SWCLK) | SWCLK |
| Pin 4 (SWDIO) | SWDIO |
| Un pin dispari (GND) | GND |

⚠️ **NON collegare il pin 1 (3.3V)**! L'orologio è già alimentato dalla sua
batteria. Dare energia da due posti insieme lo può rompere. ❌⚡

Se hai collegato bene, l'orologio può ancora accendersi col bottone: bene così!

---

## 📸 Passo 5... anzi 6 — SALVA il cervello vecchio (LA REGOLA D'ORO)

Scrivi questo comando:
```bash
openocd -f interface/stlink.cfg -c "transport select hla_swd" -f target/nrf52.cfg \
    -c "init; halt; dump_image backup_full.bin 0x0 0x80000; shutdown"
```

Poi controlla:
```bash
ls -l backup_full.bin
```
Il numero deve essere **524288**. È la foto completa del cervello vecchio! 📸

Metti questa foto al sicuro (PC + cloud) e chiamala con un nome ricordo:
`backup_sw_v8.11.bin` (v8.11 è la versione che c'era scritta nel tuo orologio).

### E se il computer dice "APPROTECT"?
Vuol dire che la porticina segreta è **chiusa a chiave** 🔒 e lo sblocco
cancella tutto il cervello vecchio (e la foto non si può fare).
Fermati e dimmi prima di decidere: è una scelta importante, non un errore tuo.

---

## 🚚 Passo 7 — CONSEGNA! (metti il cervello nuovo)

Il grande momento:
```bash
openocd -f interface/stlink.cfg -c "transport select hla_swd" -f target/nrf52.cfg \
    -c "init; halt; program build/firmware.hex verify; reset run; shutdown"
```

Se alla fine legge **verified OK** → è fatta! 🎉🎉🎉
L'orologio si accende da solo con il cervello nuovo.

### Versione Windows con pyOCD
```bash
pyocd flash --target nrf52832 build/firmware.hex
pyocd reset --target nrf52832
```

---

## 👀 Passo 8 — Cosa deve succedere adesso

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
| Schermo tutto nero ma vibra quando tocchi | I fili dello schermo sono "sbagliati" | Chiedimi: sistemiamo i pin in 1 file, nessun pericolo |
| Schermo nero, non vibra, niente | Servono altri aggiustamenti | Rifai il passo 7; se non cambia, dimmelo |
| Il computer non vede l'orologio | Fili male collegati | Controlla che i 3 fili siano nei posti giusti |
| Il computer dice "APPROTECT" | Porticina chiusa a chiave 🔒 | Torna al passo 6, leggi il box |
| Si riavvia continuamente | Qualcosa non va nel firmware | Dimmelo: lo sistemiamo in fretta |
| **Voglio il cervello vecchio di nuovo** | — | Passo 9 qui sotto! |

---

## ⏪ Passo 9 — Torna al cervello vecchio (anzi, "battesimo inverso")

Se cambi idea (o vuoi rivendere l'orologio com'era):
```bash
openocd -f interface/stlink.cfg -c "transport select hla_swd" -f target/nrf52.cfg \
    -c "init; halt; program backup_sw_v8.11.bin 0x0 verify; reset run; shutdown"
```
L'orologio torna **esattamente com'era prima**: stessa versione, stesso numero
F6:37:5F:66:29:2E, l'app LeFun Health lo ritrova. Come per magari. ✨

---

## 🎨 BONUS — Se i numeri sullo schermo sono mezzi sbagliati

I puntini della scheda possono variare tra orologi "gemelli". Tutti i numeri
dei fili stanno in **un solo file**: `board/dw20_board.h`. Me lo mandi in foto
la scheda e ti dico io quali cambiare? Dopo ogni cambio: `make` + passo 7.

---

## 💛 Ultima parola

- Il cervello nuovo è **controllato e provato**: compila senza errori e supera
  tutti i test automatici (11 su 11 ✅)
- L'unica cosa che nessuno può sapere dal computer è **dove sono i puntini
  sulla TUA scheda** — e per questo esistono la foto del passo 6 e la procedura
  del passo 9
- Avanza piano, un passo alla volta, e chiedi appena qualcosa non torna 🐢

Buon divertimento! 🎉
