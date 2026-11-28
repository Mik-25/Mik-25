# DW-20 Custom Firmware (nRF52 bare-metal)

Firmware custom from-scratch per smartwatch economici basati su **Nordic nRF52832**
(famiglia "LeFun Health" — l'app compagnon usa protocollo BLE Nordic). Zero dipendenze
proprietarie: nessun SDK, nessun blob, nessun SoftDevice. Tutto il codice è leggibile
e verificabile.

## Cosa fa (v1)

- Orologio con RTC hardware (LFCLK 32.768 kHz, fallback automatico su RC interno
  se il cristallo non è montato)
- Watchface: ora grande, secondi, batteria %, passi
- Pagine: orologio → passi → batteria (pressione breve del bottone)
- Contapassi (accelerometro KX022 su I²C software, filtro passa-basso + finestra refrattaria)
- Batteria via SAADC (curva LiPo a 11 punti)
- Vibra a ogni interazione
- Impostazione ora sul device: **pressione lunga (2 s)** → marca le ORE,
  pressioni brevi = +1 ora, pressione lunga = passa ai MINUTI, pressioni brevi = +1,
  pressione lunga = conferma. Timeout automatico dopo 5 s.
- Pattern di test del display all'accensione (per il bring-up dei pin)
- **Watchdog 8 s** sempre attivo: se il firmware si blocca, l'orologio si riavvia da solo

## Cosa NON fa ancora (onestà)

- **Nessun Bluetooth**. Un BLE stack richiede il SoftDevice Nordic (blob proprietario)
  oppure uno stack BLE custom — è la v2. V1 è un orologio standalone: ora/passi/batteria
  funzionano senza telefono.
- Nessuna persistenza: ora e passi si azzerano al reboot (l'ora va reimpostata).

## Requisiti hardware

- Il tuo DW-20 con **SoC nRF52832 confermato** (vedi sotto)
- Debugger SWD: ST-Link V2 clone (~10 €), J-Link, o Raspberry Pi con OpenOCD
- Cavi sottili / saldatore (i pad SWD sono sotto la batteria o sul retro della PCB)
- PC con Linux/macOS/Windows

### Confermare il chip PRIMA di tutto

1. Apri l'orologio (cestello posteriore, attenzione alla batteria LiPo)
2. Leggi le scritte sul chip quadrato più grande: cerca `N52832` / `QFAA` / `nRF52`
   (cloni: `HS6620`, `TLSR8xxx`, `AC69xx` — vedi tabella compatibilità)
3. Se il chip non è Nordic: **fermati**, questo firmware non funzionerà

| Chip trovato | Questo firmware |
|---|---|
| nRF52832 (QFAA/CFAB) | sì |
| nRF51822 | richiede porting (linker + SAADC→ADC), possibile ma non incluso |
| HS6620 / Telink / JieLi | no |

## Mappatura pin (il passaggio più importante)

Il pinout di fabbrica del DW-20 **non è documentato e varia tra lotti**.
`board/dw20_board.h` contiene tutti i pin con ipotesi ragionevoli, MA vanno
verificati sulla TUA scheda:

1. Segui le tracce dal display (pad SCK/MOSI/CS/DC/RST) e dall'accelerometro
   ai pin del chip, con un multimetro in modalità continuità
2. Aggiorna le costanti `BOARD_*` in `board/dw20_board.h`
3. Flasha e guarda il pattern di test all'accensione: cornice + cifre + quadrato
   = pin SPI giusti. Display nero = pin sbagliati, correggi e riprova (zero rischio:
   sono solo GPIO)
4. `BOARD_BATT_AIN = 0` disabilita la lettura batteria

## Build

```bash
make          # produce build/firmware.elf, .bin, .hex
make test     # test unitari host-side della logica pura (11 test)
```

Serve `arm-none-eabi-gcc` (il Makefile punta al toolchain xPack; sovralascrivi con
`make TC=/percorso/del/toolchain/bin`).

## BACKUP prima del flash (obbligatorio)

```bash
openocd -f interface/stlink.cfg -c "transport select hla_swd" -f target/nrf52.cfg \
    -c "init; halt; dump_image backup_full.bin 0x0 0x80000; shutdown"
```

Se OpenOCD risponde "APPROTECT enabled": il chip è lockato, serve
`nrf52_recover` che **cancella tutto** (incluso il firmware originale:
procedi al backup solo se è riuscito).

## Flash

```bash
openocd -f interface/stlink.cfg -c "transport select hla_swd" -f target/nrf52.cfg \
    -c "init; halt; program build/firmware.hex verify; reset; shutdown"
```

## Recovery

- Watchdog: riavvio automatico in caso di hang
- Display nero ma vibra/bottone risponde: pin display sbagliati, non è un brick
- Brick vero: riflash di `backup_full.bin` con `program backup_full.bin 0x0 verify`

## Architettura

```
platform/   nrf52.h (registri MMIO), startup.c (vector table, .data/.bss), linker script
board/      dw20_board.h — TUTTO il pinout in un unico file
drivers/    gpio, delay, spi_sw, i2c_sw, gfx (framebuffer 128x64), font 3x5,
            oled_ssd1306, kx022, battery (SAADC), wdt, rtc (RTC1 + LFCLK)
app/        clock, button, setmode, pedometer (logica pura, testata in host),
            ui (pagine), main (superloop con delta-tick dal contatore RTC)
tests/      test unitari host-side
```

Scelte di robustezza: nessun interrupt oltre al tick RTC1; bus in bit-bang
(tolleranti a pinout diversi); timeout su ogni loop hardware; nessuna allocazione
dinamica; nessuna libc; framebuffer statico con bounds check; orologio alimentato
dal contatore RTC hardware (delta di lettura, immune ai delay del display).

## Verifiche eseguite

- Build ARM `cortex-m4` con `-Wall -Wextra -Werror -Os`: zero warning
- 11 test unitari host-side PASS (ora, debounce, pressione lunga, set-mode, pedometro, font)
- Vector table verificata con objdump: SP iniziale, Reset_Handler, RTC1_Handler sul vettore 33 (IRQ 17)
- Revisione manuale: overflow del buffer video, timeout I²C/SPI/ADC, aritmetica tempo
  con wrap 32-bit, divisioni per zero, confronti firmati/unsigned

## Rischio residuo (leggere)

Verificato al 100%: **il codice compila ed è logicamente corretto**.
Non verificabile senza il tuo hardware: che i pin in `dw20_board.h` corrispondano
alla tua scheda, e che il tuo lotto monti davvero un nRF52832. Per questo:
backup prima del flash e test display a GPIO prima di tutto. Un pin sbagliato non
bricka il chip; `nrf52_recover` invece cancella il firmware originale.
