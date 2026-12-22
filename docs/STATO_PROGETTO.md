# LINE FOLLOWER – STATO DEL PROGETTO

Ultimo aggiornamento: dicembre 2026
Scopo del documento: fotografare il robot che oggi funziona, registrare le decisioni prese e quelle ancora aperte, e fare da base per le prossime evoluzioni. Da ricaricare nel Progetto Claude dopo ogni modifica importante.

**Convenzione degli stati:** CONFERMATO = in uso o deciso dall'autore · RACCOMANDATO = proposto da Claude, non ancora confermato · DA DECIDERE · DA VERIFICARE = dato non misurato o non letto sulla documentazione.

---

## 1. Obiettivo

Robot seguilinea (line follower) per gare. Percorso di riferimento della gara: **9,875 m, linea larga 15 mm**, sfondo bianco, illuminazione forte e superficie che può essere lucida (file `Percorso_LF_EXPERT.pdf`). Il percorso ha lunghi rettilinei, curve di raggio circa 16–24 cm, un tratto a S, un incrocio a 90°, uno zig-zag con angoli di 90° e una sezione a U stretta. Ingombro circa 0,95 × 2,3 m.

Percorso di prova a casa: nastro adesivo nero (19 mm) su piastrelle da 33 cm. Lunghezza **stimata dalla foto circa 5,7 m (5,65–5,68 m nelle tre stime, errore reale probabile ±5 %)**: da confermare con un filo steso lungo la linea o con gli encoder.

---

## 2. Configurazione attuale (il robot che funziona)

### 2.1 Componenti e masse

| Componente | Caratteristiche | Massa |
|---|---|---|
| Motori N20 con encoder (2×) | 6 V, riduttore 1:50, encoder magnetico | 14,47 g cad. (28,94 g) |
| Supporti motore Pololu 989 (2×) | staffe 1,62 g + viteria 1,95 g | 3,54 g |
| Ruote (2×) | Ø 60 mm, asse 3 mm | 4,49 g cad. (8,98 g) |
| Ball caster | sotto il gruppo sensori, al centro | 4,29 g |
| Driver TB6612FNG | 2 motori DC, 1,2 A medi / 3,2 A picco per canale (1,0 A con VM ≥ 4,5 V) | 2,52 g |
| Batteria LiPo 2S GAONENG GNB | 7,4 V, 350 mAh, 60C/120C, PH2.0/XT30 | 20,89 g |
| Scheda Arduino | Nano R4 (Renesas RA4M1, 5 V, 48 MHz) alimentata dal pin VIN (**CONFERMATO: sul robot è montata la R4**). Prima: Nano clone CH340 / ATmega328P (5,79 g). La R4 è da pesare | n.d. |
| Gruppo sensori | Yahboom 8 Channel Infrared Tracking Sensor Module, 10 pin, GPIO/I²C/USART, interasse 11 mm | 21,23 g |
| Buzzer attivo 5 V | su D13 tramite NPN 2N2222 e resistenza 1 kΩ | n.d. |
| Interruttore SW1 e fusibile F1 | previsti nello schema, fusibile lento 2 A (DA VERIFICARE se montati, taglia da confermare) | n.d. |
| Basetta forata, cavi, connettori, condensatori, viti | – | non pesati |

**Massa totale misurata: 208 g** (ruote Ø60). Carico sul ball caster 28 g (13,5 %). Somma dei componenti noti (escluse la scheda Arduino e il resto): 86,10 g.

### 2.2 Alimentazione (architettura attuale)

- Batteria → SW1 → F1 → rail 7,4 V (8,4 V a piena carica; **stop consigliato 6,6 V**, mai sotto 6,0 V).
- Il rail alimenta direttamente **VM del TB6612FNG** e il **pin VIN della Nano R4** (6–21 V).
- I **5 V** sono prelevati dal pin 5V della Nano R4 e vanno a VCC del driver, gruppo sensori (circa 85 mA), encoder e buzzer. Il pin 5V è un'uscita: non collegarvi altre sorgenti. **Corrente massima del pin 5V non verificata**; tensione misurata sul VCC del driver in funzione: 4,9 V.
- L'MP1584EN è stato eliminato (il primo modulo si è guastato: fumava e assorbiva 70–90 mA a vuoto).
- Motori da 6 V alimentati a 7,4–8,4 V, compensati nel codice da `PWM_SCALE`.
- Condensatori: C1 1000 µF ≥16 V, C5 e C7 100 nF su VM; C2 100 µF e C6 100 nF sul 5 V; C3 e C4 100 nF; C8 e C9 (encoder, opzionali).
- Misure tipiche: batteria 8,3 V, VM 8,24 V, VCC driver 4,9 V.
- Carica del codice: con SW1 aperto e USB collegata (la R4 sceglie la sorgente da sola; non collegare altro al pin 5V).

### 2.3 Mappa dei pin (Nano R4)

| Pin | Funzione |
|---|---|
| A0–A7 | Gruppo sensori S1–S8 (S1 = sinistra) |
| D2 | Encoder SX canale A (interrupt) |
| D3 | Encoder DX canale A (interrupt) |
| D4 | STBY del driver (alto = attivo) |
| D5 / D6 | PWMA (motore SX) / PWMB (motore DX) |
| D7 / D8 | AIN1 / AIN2 (direzione SX) |
| D9 / D10 | BIN1 / BIN2 (direzione DX) |
| D11 | Encoder DX canale B |
| D12 | Encoder SX canale B |
| D13 | Buzzer, tramite Q1 e R3 (è anche il pin del LED integrato) |
| VIN / 5V | Ingresso dalla batteria / uscita 5 V |

Marcia avanti: AIN1 = LOW, AIN2 = HIGH, BIN1 = LOW, BIN2 = HIGH. Fili motore: AO1/BO1 bianchi, AO2/BO2 rossi. Gli encoder sono cablati ma **non usati dal codice**.

### 2.4 Meccanica

- Distanza asse ruote – asse sensori: **153 mm** (era 170 mm). Carreggiata (distanza tra le ruote): **210 mm**. L'asse del ball caster dista **15 mm dall'asse dei sensori** (verso l'asse ruote: circa 138 mm dall'asse; DA CONFERMARE il verso).
- Barra sensori sostenuta da **due strisce di basetta forata** 17 × 125 mm, spessore 1,6 mm, interasse 44 mm lato sensori e 54 mm lato base.
- **Altezza barra dal pavimento: 5 mm** (prima 4,5 mm, sotto il minimo dichiarato di 5 mm). A 6,5 mm sul circuito di casa (fondo grigio non omogeneo) perdeva la linea, ma in quella prova era cambiata anche la calibrazione: confronto non ancora pulito.
- Baricentro: con il braccio a 170 mm misurato N = 28 g su W = 208 g (circa 20 mm davanti all'asse). Con il braccio a 153 mm stima circa 18 mm e N ≈ 27 g (stima da rimisurare con la bilancia).

---

## 3. Software attuale

File di riferimento: **`codice8sensori_v5.ino`** (compila come AVR e con la parte per la R4). Sketch di supporto: `test_componenti.ino`, `test_sensori.ino`, `test_sensori_v2.ino`, `encoder_misura.ino`.

### 3.1 Funzionamento

1. All'accensione: un bip, pausa di 0,5 s, **calibrazione con rotazione sul posto** (destra 750 ms, sinistra 1200 ms, destra 750 ms, PWM 80) che memorizza minimo e massimo di ogni canale, poi **centratura con i sensori** (fino a 2 s, soglia ±0,5), due bip, pausa di 1 s.
2. Loop: lettura degli 8 canali, normalizzazione tra 0 e 1, nero = 1; canali sotto `NOISE_CUT` azzerati; posizione = media pesata con pesi da −3,5 a +3,5 (passo 1).
3. PID sull'errore (la posizione), con integrale limitato a ±40 e correzione limitata a ±130; velocità di base dinamica; velocità ruote = base ± correzione, moltiplicate per `PWM_SCALE`.
4. Linea persa (somma dei canali sotto `MIN_SUM`): errore forzato a ±4 verso l'ultimo errore; dopo `LOST_TIMEOUT` il robot si ferma con bip intermittente e riparte da solo se ritrova la linea.

### 3.2 Parametri

| Parametro | Valore | Note |
|---|---|---|
| baseSpeed | 250 (provato anche 255) | massimo 255, prima della scala |
| Kp / Ki / Kd | 24 / 0,0015 / 22 | con Kd = 30 il robot deviava; Ki praticamente ininfluente |
| Velocità dinamica | base − 30·\|e\|, +10 se \|e\| < 0,3, limite 140–base | |
| PWM_SCALE | 0,81 nel file; **nelle prove sul giro usato 0,81 e 1,0** | 0,81 = 6 V / 7,4 V |
| NOISE_CUT / MIN_SUM | 0,15 / 0,25 | tarati sul modello analogico (vedi 5.4) |
| LOST_TIMEOUT | 1500 ms | |
| CAL_SPEED, tempi | 80; 750 / 1200 / 750 ms | tempi regolabili: il giro a sinistra risultava più ampio |
| Ciclo | circa 500 Hz sul clone AVR (delay 1 ms) | sulla R4 (montata) **non misurato**: da misurare e, se serve, ritarare Kd |
| Frequenza PWM | circa 976 Hz su D5/D6 (clone AVR) | sulla R4 (montata) **da verificare** nella documentazione del core |

### 3.3 Formule utili

- Velocità lineare: v = π · D · n / 60.
- Tensione media sui motori ≈ V_batteria × PWM / 255 (con PWM_SCALE incluso).
- Peso sul caster: d = N · L / W (d = distanza del baricentro davanti all'asse).
- Velocità media misurata sul giro: circa **0,065 m/s per ogni volt sui motori** (lunghezza 5,67 m).

---

## 4. Risultati misurati

### 4.1 Tempi sul percorso di casa (stima 5,67 m; scheda: Nano R4)

| baseSpeed | PWM_SCALE | Batteria | Tempo | Velocità media |
|---|---|---|---|---|
| 250 | 0,81 | 7,89 V | 13,46 s | 0,42 m/s |
| 250 | 1,0 | 7,89 V | 11,05 s | 0,51 m/s |
| 255 | 1,0 | 7,89 V | 10,97 s | 0,52 m/s |
| 255 | 1,0 | 8,33 V | 10,50 s | 0,54 m/s |
| 255 (impostazioni massime) | 1,0 | 8,28 V | 10,43 s (miglior giro in 5 minuti) | 0,54 m/s |

Il robot segue la linea a tutte le velocità provate: oggi il limite è la tensione sui motori, non il PID (da riverificare sul circuito vero). Il tempo sul giro cala di circa il 25 % tra batteria piena e batteria quasi scarica: annotare sempre la tensione di partenza.

### 4.1b Prova di 5 minuti (impostazioni massime)

Nano R4, ambiente 21,7 °C, batteria 8,28 V all'inizio e 8,20 V letti subito dopo la prova (quindi sotto carico appena terminato: la tensione a riposo è probabilmente un po' più alta), miglior giro 10,43 s. Temperature a fine prova: motori 26 °C, TB6612FNG 24 °C, R4 24 °C (temperature iniziali non annotate). Nessun segnale di surriscaldamento a motori da 6 V alimentati a 8,3 V per 5 minuti.

### 4.2 Sensori (modulo Yahboom, altezza 5 mm)

- Sul nero: valori 3–8, sul bianco: 684 su tutti e 8 i canali; rumore (differenza max–min in 5 s) 0–3, anche a motori accesi.
- **Inferenza da verificare:** valori identici sul bianco e due soli livelli fanno pensare a uscite **digitali** con soglia decisa dal modulo (non verificato facendo scorrere la barra sul bordo della linea). Con fondo bianco e azzurro scuro i valori erano uguali: il modulo riconosce il nero su fondo bianco.
- La scheda del produttore indica "Not anti-interference" e altezza di lavoro 5–60 mm.

### 4.3 Problemi osservati

- **Deviazione nello zig-zag** (un solo verso): recupero a linea persa che gira attorno a una ruota e aggancia un altro nastro vicino. Cause da distinguere: velocità, asimmetria dei motori, calibrazione variabile, luce.
- **Pista stampata con sole e fondo lucido:** non teneva la linea. Risolto aspettando che non ci fosse il sole e sovrapponendo il nastro nero alla linea stampata: il "nero" stampato e la luce cambiano la lettura.
- **Bordo del foglio:** la moquette scura oltre il foglio viene letta come linea.
- Il robot può perdere la linea se la calibrazione fatta in un punto del fondo non è rappresentativa.

---

## 5. Decisioni (registro)

### 5.1 Alimentazione

| Voce | Decisione | Stato |
|---|---|---|
| Scheda attuale | Nano R4 alimentata da VIN, 5 V dal suo pin 5V | CONFERMATO (montata sul robot) |
| Convertitore MP1584EN | eliminato | CONFERMATO |
| Motori | direttamente dalla batteria con PWM_SCALE | CONFERMATO |
| Protezione | diodo Schottky sul solo ramo della logica (SS14 1 A/40 V, oppure 1N5819); nessuna protezione sui motori | CONFERMATO |
| Interruttore SW1 + fusibile lento 2 A | previsti | RACCOMANDATO (taglia da confermare con la corrente di stallo) |
| Allarme bassa tensione 2S (circa 6,6 V) sul connettore di bilanciamento | non occupa pin; il buzzer su D13 non può misurare la batteria | RACCOMANDATO |

### 5.2 Sensori (evoluzione)

| Voce | Decisione | Stato |
|---|---|---|
| Modello | **Pololu QTRX-MD-13A** (13 canali, passo 8 mm, lenti, circa 31 mA, distanza ottimale 10 mm, 2,9–5,5 V, controllo LED pari/dispari) | 13 canali: CONFERMATO (scelta dell'autore); modello QTRX: RACCOMANDATO |
| Variante A (analogica) o RC (digitale a tempo) | A se si riusa il codice (togliere l'inversione `1 - norm`, perché 0 V = riflessione forte) e il Wi-Fi resta spento in corsa; RC se si vuole Wi-Fi acceso | DA DECIDERE |
| Alternative scartate | QTR-MD-13A (220 mA, senza lenti, 5 mm); QTR-MD-16A e QTRX-MD-16A (solo se 13 canali non bastano dopo l'accorciamento del braccio) | RACCOMANDATO |
| Primo test | collegare solo gli 8 canali centrali agli A0–A7 della R4 prima di cambiare scheda | RACCOMANDATO |
| Costi | Pololu (USD, spedizione e IVA escluse): QTR-MD-13A 16,43 · QTRX-MD-13A 26,87 · QTR-MD-16A 19,21 · QTRX-MD-16A 31,95. Opencircuit (€ IVA incl.): QTR-MD-13A 23,85 · QTR-MD-16A 27,55 · QTRX-MD-13A 37,70 · QTRX-MD-16A e RC 44,45 | – |

Massa e inerzia: il QTR-MD-13A dichiarato da Pololu pesa 6,2 g (101 × 16,5 × 2,5 mm), contro i 21,23 g del modulo Yahboom: circa 15 g in meno sul fronte. L'inerzia di rotazione della barra (m·L²) a 153 mm scende da circa 5,0·10⁻⁴ a circa 1,5·10⁻⁴ kg·m². La massa del QTRX non è stata verificata. Predisporre nel PCB anche i due pin di controllo LED (CTRL ODD e CTRL EVEN) per regolare la luminosità.

Calibrazione del modulo Yahboom (finché resta in uso): attendere 20 s dall'accensione, barra ferma all'altezza di lavoro per 10 s, tenere premuto Key finché il LED rosso è fisso, registrare il nero (tutte le sonde su una zona nera larga) e il bianco (tutte sul fondo), 3 s di attesa e una pressione di Key per ciascuno; LED fisso o spento = riuscita, lampeggio lento = fallita. Rifarla a ogni cambio di altezza, luce o materiale, con i motori spenti (batteria scollegata e alimentazione da USB).

### 5.3 Scheda di controllo (evoluzione)

| Voce | Decisione | Stato |
|---|---|---|
| ESP32-S3 DevKitC (modulo N8R2) | disponibile, **in standby** finché non si valutano i risultati con la R4 | DA DECIDERE |
| Logica | 3,3 V: driver VCC e sensori alimentati a 3,3 V (QTR 2,9–5,5 V; TB6612FNG VCC da 2,7 V) | DA VERIFICARE per ogni componente |
| ADC | ADC1 (GPIO1–10) funziona sempre; ADC2 (GPIO11–18) solo con Wi-Fi spento; per 13 canali analogici servono entrambi | – |
| Wireless | BLE per taratura e registrazione dati; spento in gara se il regolamento lo vieta | DA DECIDERE (regolamento da verificare) |
| Step-down 5 V per l'ESP32 | modulo con piazzole 1,5/1,8/2,5/3,3/5 V, ingresso 5–15 V, 3 A, default 1,25 V: chiudere **una sola** piazzola (5 V). Chip da identificare (induttanza 2R2). Test a banco con alimentatore regolabile a 8,4 → 5,5 V con carico a resistenza | DA VERIFICARE |

### 5.4 Motori e ruote (arrivo previsto in una settimana)

| Voce | Decisione | Stato |
|---|---|---|
| Motori | 6 V, **3000 giri/min**, rapporto 10:1 | CONFERMATO (ordinati); **DA VERIFICARE se i 3000 giri sono all'albero finale o del solo motore**, corrente di stallo, encoder |
| Ruote | Ø 30 mm, più larghe | CONFERMATO |
| Prima prova | montarli sul prototipo attuale sostituendo solo le ruote | CONFERMATO |
| Velocità teorica a vuoto | circa 4,7 m/s (se 3000 giri sono alla ruota) | irrealistico: limite pratico = aderenza, circa 1,0–1,25 m/s nelle curve di 16 cm (μ 0,6–1,0, ipotesi) |
| Cautele | abbassare PWM_SCALE per la prima prova (circa 0,3), abbassare il ball caster di 15 mm, rimisurare altezza barra e peso sul caster, misurare la corrente di stallo (limite driver 1,0 A per canale) | RACCOMANDATO |

### 5.5 Meccanica e PCB

| Voce | Decisione | Stato |
|---|---|---|
| Braccio sensori | una sola striscia larga 20–25 mm con ancoraggi allargati (osso di cane), al posto delle due strisce; due viti per estremità ben distanziate; la rigidezza non è il limite | RACCOMANDATO |
| Lunghezza del braccio | attualmente 153 mm; provare 150, 130 e 110 mm **senza tagliare**, misurando il peso sul caster a ogni prova (fino a 130 mm il margine c'è; a 110 mm conviene controllare) | RACCOMANDATO |
| Profili stampati in 3D | nero opaco, PETG o PLA+, asole per altezza e lunghezza, come distanziale e fermo del modulo | RACCOMANDATO |
| Altezza barra | 5 mm con distanziali di spessore noto | CONFERMATO (da rivalutare con i sensori nuovi) |
| Gonna di cartoncino nero attorno ai sensori | contro la luce ambiente | RACCOMANDATO |
| PCB sagomato (KiCad) | da disegnare **dopo** aver fissato lunghezza del braccio, sensori e scheda; con la R4 non serve alcun regolatore e lo spazio liberato dal convertitore eliminato si può recuperare; se in futuro si passa all'ESP32 prevedere un'area con footprint opzionale per il modulo step-down a 5 V; punti di misura per 5 V e VM; piste larghe per VM e motori (1–2 A); ritorno dei motori separato dalla massa dei sensori con un solo punto di unione; connettore sensori sul lato giusto; condensatori vicino al driver | DA DECIDERE (disegni in corso, nuova chat hardware) |
| Protezione dalla polarità invertita | solo sulla logica (Schottky); su tutto il circuito servirebbe un MOSFET a canale P | CONFERMATO (solo logica) |

---

## 6. Piano delle evoluzioni e dei test

Regola: **un solo elemento per volta**, con riferimento e annotazione di batteria, luce, superficie e parametri.

0. **Riferimento:** 5 giri con la configurazione attuale, stessa batteria carica, annotando tempo, perdite di linea e ondeggiamento. Lo scarto tra i giri dice quanto contano i confronti.
1. **Motori nuovi e ruote Ø30** sul prototipo attuale (vedi 5.4). Velocità crescente a passi, controllo temperatura di motori e driver.
2. **Correzioni senza hardware nuovo:** altezza barra con distanziali (5, 6,5, 8 mm) con calibrazione rifatta a ogni altezza e misura del contrasto, gonna di cartoncino, filtro sul derivativo, tempi di calibrazione.
3. **Meccanica:** braccio a 150, 130, 110 mm, striscia singola, profilo 3D.
4. **Sensori nuovi** sulla R4 (8 canali centrali), poi eventuali 13 canali.
5. **Nuova scheda e PCB:** ESP32-S3 se i risultati lo richiedono; PCB sagomato.

Prove sul campo: arrivare presto, misurare il contrasto sulla pista vera, calibrare sul posto, un giro a velocità ridotta e poi salire.

---

## 7. Punti aperti e misure mancanti

1. Se SW1 e fusibile sono montati.
2. Uscita dei sensori Yahboom: analogica o digitale (passaggio lento della barra sul bordo della linea).
3. Corrente di stallo dei motori attuali e nuovi; datasheet e encoder dei motori nuovi; significato dei 3000 giri.
4. Corrente massima del pin 5V della R4; tempo di ciclo e frequenza PWM sulla R4.
5. Lunghezza vera del percorso di casa; variabilità del fondo grigio (DIFF facendo scorrere la barra).
6. Taglia del fusibile; chip dello step-down e risultato del test a banco.
7. Regolamento della gara: wireless in corsa, materiali e illuminazione del campo.
8. Peso di basetta e cablaggio, per quantificare il risparmio con il PCB.
9. Temperatura di motori e driver su durate più lunghe e con i motori nuovi (prova di 5 minuti già fatta, vedi 4.1b); la temperatura misurata è quella dell'involucro, non dell'avvolgimento. Corrente assorbita dalla batteria in marcia non ancora misurata.
10. Differenza tra baseSpeed 250 e 255: ripetere 3 volte per vedere lo scarto.

---

## 8. Lezioni apprese

- I sensori misurano la riflessione di un'onda (infrarosso o luce del loro LED), non il colore: fondo lucido, inchiostro stampato, sole e distanza dal pavimento cambiano il risultato. Calibrare sempre sul posto.
- Cambiare un solo parametro per volta: più cose insieme (Kd, PWM_SCALE, superficie, luce) hanno nascosto la causa.
- Un aumento di Kd non è sempre un miglioramento: dipende dalla causa dell'ondeggiamento.
- Saldature fredde e fili allentati hanno causato guasti (buzzer, STBY, 5 V): controllare con il tester prima di cercare il guasto nel codice.
- Modulo con tensione selezionabile: misurare l'uscita a vuoto e sotto carico prima di collegare la scheda.
- Il foglio di prova deve avere margine bianco largo (almeno 20 cm) attorno alla linea.

---

## 9. Istruzioni suggerite per il Progetto Claude

> Progetto: line follower per gare (pista 9,875 m, linea 15 mm). Rispondi in italiano, in modo diretto. Usa il documento STATO_PROGETTO come riferimento per hardware, pin, parametri e decisioni. Distingui sempre tra dati misurati, dati dei datasheet e ipotesi; se un dato non è verificato, dillo. Proponi un solo cambiamento per volta e indica come misurarne l'effetto. Per ogni modifica elettrica indica verifiche con il tester e protezioni. Non assumere che il codice o lo schema attuale coincidano con la realtà: chiedi conferma sui punti elencati in "Punti aperti".

## 10. File da caricare nel Progetto

- `STATO_PROGETTO.md` (questo)
- `Relazione_line_follower_v4.docx`
- `codice8sensori_v5.ino` e gli sketch di test
- `Percorso_LF_EXPERT.pdf` e la foto della pista di casa
- datasheet: TB6612FNG, Pololu QTRX-MD-13A, Yahboom (scheda prodotto)
- le tabelle delle prove (altezza, batteria, parametri, tempi), aggiornate dopo ogni sessione
- esportazioni di KiCad (PDF dello schema e della scheda, BOM in CSV) quando pronte
