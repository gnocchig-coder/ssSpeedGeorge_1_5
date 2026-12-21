# ssSpeedGeorge 1.5 - robot inseguitore di linea

Progetto di un robot line follower per gare (pista di riferimento 9,875 m, linea larga 15 mm).
Autore: Giorgio Gnocchi - IBOT Genova.

## Stato (21/12/2026)
- Prototipo funzionante con Arduino Nano R4, driver TB6612FNG e barra sensori Yahboom a 8 canali.
- Evoluzione in corso: ESP32-S3, barra Pololu QTRX-MD-13A a 13 canali, motori N20 6 V 3000 giri/min 10:1 con encoder.
- PCB ssSpeedGeorge_1_5 (106 x 60 mm, 2 strati, 1,2 mm): DRC pulito, ordinato a JLCPCB il 21/12/2026 (5 pezzi). In attesa delle schede per il montaggio.
- Firmware per l'ESP32-S3: da adattare alla nuova mappa dei pin (il codice attuale e per la Nano R4).

## Hardware
| Parte | Componente |
|---|---|
| Microcontrollore | ESP32-S3-DevKitC-1 N8R2 (logica 3,3 V) |
| Sensori | Pololu QTRX-MD-13A, 13 canali analogici, controllo LED pari/dispari |
| Driver motori | TB6612FNG |
| Motori | N20 6 V, 3000 giri/min, rapporto 10:1, con encoder |
| Batteria | LiPo 2S 350 mAh |
| Alimentazione logica | step-down MP1584EN a 5 V sulla basetta inferiore |

Struttura meccanica: due basette sovrapposte su distanziali. La basetta superiore (106 x 60 mm) e il PCB dell'inseguitore; quella inferiore porta batteria, interruttore, fusibile e step-down.

### Mappa pin ESP32-S3 (PCB 1_5)
- Sensori S1...S13: GPIO 11, 12, 1, 2, 4, 5, 6, 7, 8, 9, 10, 13, 14
- LED sensori: CTRL_ODD = GPIO36, CTRL_EVEN = GPIO35
- Driver: AIN1 = 15, AIN2 = 16, BIN1 = 17, BIN2 = 18, PWMA = 21, PWMB = 47, STBY = 37
- Encoder: sinistro A/B = 39/40, destro A/B = 41/42
- Buzzer = 46 (tramite 2N2222), start/stop = BOOT (GPIO0), lettura batteria = GPIO3 (partitore 22 k / 10 k)
- Con il Wi-Fi acceso l'ADC2 non e utilizzabile (S1, S2, S12, S13); per la taratura da telefono e preferibile il BLE.

## Struttura del repository
```
hardware/
  KiCad/         progetto KiCad 10 (schema, PCB) e libreria delle impronte (.pretty)
  PCB/Gerber/    file di produzione (Gerber + fori) inviati a JLCPCB
  PCB/Report/    report DRC ed ERC
  Alimentatore/  schema della basetta inferiore (batteria, interruttore, fusibile, step-down)
  archivio/      schemi delle versioni precedenti
software/        sketch Arduino (una cartella per sketch)
docs/            relazione, stato del progetto, tracciato di gara, immagini
```

## Come aprire il progetto
- Hardware: aprire il file `.kicad_pro` in `hardware/KiCad/` con KiCad 10. La libreria delle impronte e relativa al progetto.
- Software: aprire uno sketch con Arduino IDE (la cartella ha lo stesso nome dello sketch).

I datasheet dei componenti non sono inclusi: vanno scaricati dai produttori (Pololu, Toshiba, Espressif, Arduino).

## Licenze
- Software (cartella `software/`): licenza MIT, vedi `software/LICENSE`.
- Hardware (schemi, PCB, Gerber in `hardware/`): CERN Open Hardware Licence v2 - Permissive (CERN-OHL-P-2.0), vedi `hardware/LICENSE-CERN-OHL-P-2.0.txt`.
- Il file `LICENSE` nella radice è la licenza MIT, valida per il codice.
- Documentazione e immagini in `docs/`: tutti i diritti riservati, salvo diversa indicazione.
- Il logo IBOT Genova e i marchi dei componenti appartengono ai rispettivi proprietari.

Copyright (c) 2026 Giorgio Gnocchi
