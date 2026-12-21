/********************************************************
 * LINE FOLLOWER 8 SENSORI - VERSIONE STABILE + VELOCE
 * Scheda: Arduino Nano R4 alimentata dal pin VIN (batteria 2S).
 * Motori direttamente dalla batteria (VM), 5 V dal pin 5V della R4.
 * Buzzer su D13.
 * [MOD]   = modifiche delle revisioni precedenti
 * [MOD] = modifiche di questa revisione (Nano R4) 
 ********************************************************/

// ---------------- MOTORI ----------------
#define STBY 4

#define AIN1 7
#define AIN2 8
#define PWMA 5

#define BIN1 9
#define BIN2 10
#define PWMB 6

#define BUZZER 13   // [MOD] buzzer attivo 5 V tramite transistor NPN

// ---------------- SENSORI ----------------
const int sensorPins[8] = {A0,A1,A2,A3,A4,A5,A6,A7};   // [MOD] const: i pin non cambiano

// ---------------- PARAMETRI ----------------
int baseSpeed = 255;     // velocità più alta nei rettilinei
int maxSpeed  = 255;

// PID ottimizzato
float Kp = 24;
float Ki = 0.0015;
float Kd = 22;

float lastError = 0;
float integral = 0;

// ---------------- PESI ----------------
// meno estremi → evita inversioni negli angoli acuti
float weights[8] = {-3.5, -2.5, -1.5, -0.5, 0.5, 1.5, 2.5, 3.5};

// >>> [MOD] nuovi parametri
const bool  CAL_SPIN     = true;   // true = durante la calibrazione il robot ruota sul posto
const unsigned long CAL_T1 = 750;    // [NUOVO] ms di rotazione a destra
const unsigned long CAL_T2 = 1200;   // [NUOVO] ms di rotazione a sinistra (prima 1500)
const unsigned long CAL_T3 = 750;    // [NUOVO] ms di rotazione a destra finale
const int   CAL_SPEED    = 80;     // [MOD] PWM reale per la rotazione di calibrazione (era 100)
const float NOISE_CUT    = 0.15;   // sotto questo valore il canale è considerato "bianco"
const float MIN_SUM      = 0.25;   // somma minima dei canali per dire "linea presente" (era 0.02)
const unsigned long LOST_TIMEOUT = 1500;  // ms di linea persa dopo i quali il robot si ferma
unsigned long lostSince = 0;
// <<<

// >>> [MOD] motori alimentati direttamente dalla batteria
// I motori N20 sono da 6 V. Con la batteria nominale (7,4 V) la scala 6/7,4 = 0,81
// riproduce l'effetto dei 6 V stabilizzati usati per tarare il PID.
// A 8,4 V i motori ricevono in media circa 6,8 V; a 6,6 V circa 5,3 V.
// valore di default 0.81
const float PWM_SCALE = 1.0;
// <<<

// ---------------- CALIBRAZIONE ----------------
int minVal[8];
int maxVal[8];

// >>> [MOD] funzione per il buzzer (bloccante: usare solo a robot fermo)
void beep(int ms) {
  digitalWrite(BUZZER, HIGH);
  delay(ms);
  digitalWrite(BUZZER, LOW);
}
// <<<

// >>> [MOD] funzioni di supporto
void setForward() {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
}

void updateCalibration() {
  for (int i = 0; i < 8; i++) {
    int val = analogRead(sensorPins[i]);
    if (val < minVal[i]) minVal[i] = val;
    if (val > maxVal[i]) maxVal[i] = val;
  }
}

void calibrate() {
  unsigned long start = millis();

  if (!CAL_SPIN) {
    // comportamento originale: robot fermo, sensori spostati a mano su bianco e nero
    while (millis() - start < 3000) updateCalibration();
    return;
  }

  // rotazione sul posto: destra 0,75 s, sinistra 1,5 s, destra 0,75 s (torna in posizione)
  unsigned long total = CAL_T1 + CAL_T2 + CAL_T3;       // [NUOVO]
  while (millis() - start < total) {                    // [NUOVO]
    unsigned long t = millis() - start;
    bool toRight = (t < CAL_T1) || (t >= CAL_T1 + CAL_T2);   // [NUOVO]
    if (toRight) {            // ruota SX avanti, ruota DX indietro
      digitalWrite(AIN1, LOW);  digitalWrite(AIN2, HIGH);
      digitalWrite(BIN1, HIGH); digitalWrite(BIN2, LOW);
    } else {                  // ruota SX indietro, ruota DX avanti
      digitalWrite(AIN1, HIGH); digitalWrite(AIN2, LOW);
      digitalWrite(BIN1, LOW);  digitalWrite(BIN2, HIGH);
    }
    analogWrite(PWMA, CAL_SPEED);
    analogWrite(PWMB, CAL_SPEED);
    updateCalibration();
  }

  analogWrite(PWMA, 0);
  analogWrite(PWMB, 0);
  setForward();
}
// <<<

// >>> [NUOVO] centratura sulla linea con i sensori, dopo la calibrazione
void centerOnLine() {
  unsigned long start = millis();
  while (millis() - start < 2000) {
    float pos = 0, sum = 0;
    for (int i = 0; i < 8; i++) {
      float n = (float)(analogRead(sensorPins[i]) - minVal[i]) /
                (float)(maxVal[i] - minVal[i] + 1);
      n = 1 - constrain(n, 0, 1);
      if (n < NOISE_CUT) n = 0;
      pos += n * weights[i];
      sum += n;
    }
    if (sum <= MIN_SUM) break;              // linea non vista: esce
    pos /= sum;
    if (fabs(pos) < 0.5) break;             // centrato
    if (pos > 0) {                          // linea a destra: ruota a destra
      digitalWrite(AIN1, LOW);  digitalWrite(AIN2, HIGH);
      digitalWrite(BIN1, HIGH); digitalWrite(BIN2, LOW);
    } else {                                // linea a sinistra: ruota a sinistra
      digitalWrite(AIN1, HIGH); digitalWrite(AIN2, LOW);
      digitalWrite(BIN1, LOW);  digitalWrite(BIN2, HIGH);
    }
    analogWrite(PWMA, CAL_SPEED);
    analogWrite(PWMB, CAL_SPEED);
  }
  analogWrite(PWMA, 0);
  analogWrite(PWMB, 0);
  setForward();
}
// <<<

// ---------------- SETUP ----------------
void setup() {

  // >>> [MOD] Nano R4: ADC a 10 bit come sull'AVR (valori 0-1023, soglie invariate)
#if defined(ARDUINO_ARCH_RENESAS) || defined(ARDUINO_ARCH_RENESAS_UNO)
  analogReadResolution(10);
#endif
  // <<<

  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, HIGH);

  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);

  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);

  pinMode(BUZZER, OUTPUT);                              // [MOD]
  digitalWrite(BUZZER, LOW);                            // [MOD]

  // direzione forward
  setForward();                                         // [MOD] usa la funzione

  // inizializza min/max
  for(int i=0;i<8;i++){
    minVal[i] = 1023;
    maxVal[i] = 0;
  }

  // -------- CALIBRAZIONE AUTOMATICA --------
  beep(150);                                            // [MOD] un bip: sta per iniziare la calibrazione
  delay(500);                                           // [MOD] tempo per allontanare le mani

  calibrate();                                          // [MOD] rotazione sul posto
  if (CAL_SPIN) centerOnLine();                         // [NUOVO] riallinea sulla linea

  beep(100); delay(100); beep(100);                     // [MOD] due bip: calibrazione finita
  delay(1000);                                          // [MOD] pausa prima della partenza
}

// ---------------- LOOP ----------------
void loop() {

  float position = 0;
  float sum = 0;

  // -------- LETTURA + NORMALIZZAZIONE --------
  for(int i=0;i<8;i++){

    int raw = analogRead(sensorPins[i]);

    float norm = (float)(raw - minVal[i]) /
                 (float)(maxVal[i] - minVal[i] + 1);

    norm = constrain(norm, 0, 1);

    // inverti (nero = 1)
    norm = 1 - norm;

    if (norm < NOISE_CUT) norm = 0;                     // [MOD] azzera il rumore sul bianco

    position += norm * weights[i];
    sum += norm;
  }

  float error;

  if(sum > MIN_SUM){                                    // [MOD] soglia 0.25 invece di 0.02
    position /= sum;
    error = position;
    if (lostSince != 0) {                               // [MOD] linea ritrovata
      digitalWrite(BUZZER, LOW);                        // [MOD]
      lostSince = 0;                                    // [MOD]
    }
  } else {
    // linea persa → continua a girare nella direzione precedente
    error = (lastError > 0) ? 4 : -4;
    integral = 0;                                       // [MOD] anti-windup

    // >>> [MOD] arresto di sicurezza se la linea manca troppo a lungo
    if (lostSince == 0) lostSince = millis();
    if (millis() - lostSince > LOST_TIMEOUT) {
      analogWrite(PWMA, 0);
      analogWrite(PWMB, 0);
      digitalWrite(BUZZER, (millis() / 250) % 2);       // [MOD] bip intermittente
      return;
    }
    // <<<
  }

  // -------- PID --------
  if (error * lastError < 0) integral = 0;              // [MOD] azzera l'integrale se l'errore cambia segno
  integral += error;
  integral = constrain(integral, -40, 40);

  float derivative = error - lastError;

  float correction =
      Kp*error +
      Ki*integral +
      Kd*derivative;

  // correzione più contenuta → evita inversioni
  correction = constrain(correction, -130, 130);

  lastError = error;

  // -------- VELOCITÀ DINAMICA OTTIMIZZATA --------
  int dynamicBase = baseSpeed - abs(error)*30;

  // boost nei rettilinei
  if (abs(error) < 0.3) {
      dynamicBase += 10;
  }

  dynamicBase = constrain(dynamicBase, 140, baseSpeed);

  int leftSpeed  = dynamicBase + correction;
  int rightSpeed = dynamicBase - correction;

  leftSpeed  = constrain(leftSpeed, 0, maxSpeed);
  rightSpeed = constrain(rightSpeed, 0, maxSpeed);

  analogWrite(PWMA, (int)(leftSpeed  * PWM_SCALE));     // [MOD] scala per l'alimentazione diretta
  analogWrite(PWMB, (int)(rightSpeed * PWM_SCALE));     // [MOD]

  delay(1);
}
