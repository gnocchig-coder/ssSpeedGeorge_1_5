// TEST SENSORI - misura del contrasto bianco / linea
// Nessun motore: si puo' usare con il robot in mano o appoggiato.
// Monitor seriale a 115200 baud.

const int sensorPins[8] = {A0, A1, A2, A3, A4, A5, A6, A7};
int minV[8];
int maxV[8];
unsigned long lastSummary = 0;

void resetMinMax() {
  for (int i = 0; i < 8; i++) {
    minV[i] = 1023;
    maxV[i] = 0;
  }
}

void setup() {
  Serial.begin(115200);
  resetMinMax();
  lastSummary = millis();
  Serial.println("Valori grezzi S1..S8 (ogni 100 ms).");
  Serial.println("Ogni 5 s: riepilogo MIN, MAX e DIFF (MAX-MIN) di ogni sensore.");
}

void loop() {
  for (int i = 0; i < 8; i++) {
    int v = analogRead(sensorPins[i]);
    if (v < minV[i]) minV[i] = v;
    if (v > maxV[i]) maxV[i] = v;
    Serial.print(v);
    Serial.print('\t');
  }
  Serial.println();

  if (millis() - lastSummary > 5000) {
    Serial.println("--- RIEPILOGO ULTIMI 5 s ---");
    Serial.print("MIN :\t");
    for (int i = 0; i < 8; i++) { Serial.print(minV[i]); Serial.print('\t'); }
    Serial.println();
    Serial.print("MAX :\t");
    for (int i = 0; i < 8; i++) { Serial.print(maxV[i]); Serial.print('\t'); }
    Serial.println();
    Serial.print("DIFF:\t");
    for (int i = 0; i < 8; i++) { Serial.print(maxV[i] - minV[i]); Serial.print('\t'); }
    Serial.println();
    Serial.println("----------------------------");
    resetMinMax();
    lastSummary = millis();
  }
  delay(100);
}
