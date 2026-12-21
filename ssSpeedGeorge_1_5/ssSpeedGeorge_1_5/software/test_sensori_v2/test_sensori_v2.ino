// TEST SENSORI v2 - contrasto, rumore e variazione del fondo
// Monitor seriale a 115200 baud.
//
// MOTORI = false : solo lettura sensori (robot fermo, SW1 aperto, USB collegato)
// MOTORI = true  : come sopra + ruote che girano a PWM costante, per misurare
//                  il rumore sui sensori con i motori accesi.
//                  SOLLEVARE IL ROBOT (ruote in aria) e chiudere SW1.

const bool MOTORI = true;      // <-- cambiare a true per la prova con i motori
const int  MOTORI_PWM = 150;    // PWM costante usato con MOTORI = true
const unsigned long PERIODO_MS = 5000;   // durata di ogni riepilogo

#define STBY 4
#define AIN1 7
#define AIN2 8
#define PWMA 5
#define BIN1 9
#define BIN2 10
#define PWMB 6
#define BUZZER 13

const int sensorPins[8] = {A0, A1, A2, A3, A4, A5, A6, A7};
int minV[8];
int maxV[8];
long sommaV[8];
long campioni = 0;
unsigned long lastSummary = 0;

void resetStat() {
  for (int i = 0; i < 8; i++) {
    minV[i] = 1023;
    maxV[i] = 0;
    sommaV[i] = 0;
  }
  campioni = 0;
}

void beep(int ms) {
  digitalWrite(BUZZER, HIGH);
  delay(ms);
  digitalWrite(BUZZER, LOW);
}

void stampaRiga(const char* nome, int* v) {
  Serial.print(nome);
  Serial.print('\t');
  for (int i = 0; i < 8; i++) {
    Serial.print(v[i]);
    Serial.print('\t');
  }
  Serial.println();
}

void setup() {
  Serial.begin(115200);
#if defined(ARDUINO_ARCH_RENESAS) || defined(ARDUINO_ARCH_RENESAS_UNO)
  analogReadResolution(10);     // Nano R4: stessa scala 0-1023 dell'AVR
#endif

  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  if (MOTORI) {
    Serial.println("ATTENZIONE: i motori partono tra 3 secondi (ruote in aria!)");
    beep(300); delay(500); beep(300); delay(500); beep(300); delay(1000);

    pinMode(STBY, OUTPUT);  digitalWrite(STBY, HIGH);
    pinMode(AIN1, OUTPUT);  pinMode(AIN2, OUTPUT);
    pinMode(BIN1, OUTPUT);  pinMode(BIN2, OUTPUT);
    pinMode(PWMA, OUTPUT);  pinMode(PWMB, OUTPUT);
    digitalWrite(AIN1, LOW); digitalWrite(AIN2, HIGH);
    digitalWrite(BIN1, LOW); digitalWrite(BIN2, HIGH);
    analogWrite(PWMA, MOTORI_PWM);
    analogWrite(PWMB, MOTORI_PWM);
  }

  resetStat();
  lastSummary = millis();
  Serial.println("Valori grezzi S1..S8 ogni 100 ms.");
  Serial.println("Ogni riepilogo: MIN, MAX, DIFF (rumore o variazione), MEDIA.");
}

void loop() {
  for (int i = 0; i < 8; i++) {
    int v = analogRead(sensorPins[i]);
    if (v < minV[i]) minV[i] = v;
    if (v > maxV[i]) maxV[i] = v;
    sommaV[i] += v;
    Serial.print(v);
    Serial.print('\t');
  }
  Serial.println();
  campioni++;

  if (millis() - lastSummary > PERIODO_MS) {
    int diff[8];
    int media[8];
    for (int i = 0; i < 8; i++) {
      diff[i] = maxV[i] - minV[i];
      media[i] = (int)(sommaV[i] / campioni);
    }
    Serial.println("--- RIEPILOGO ---");
    stampaRiga("MIN  ", minV);
    stampaRiga("MAX  ", maxV);
    stampaRiga("DIFF ", diff);
    stampaRiga("MEDIA", media);
    Serial.println("-----------------");
    resetStat();
    lastSummary = millis();
  }
  delay(100);
}
