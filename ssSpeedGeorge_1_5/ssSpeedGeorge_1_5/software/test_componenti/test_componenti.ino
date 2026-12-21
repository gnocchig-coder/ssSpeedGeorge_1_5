// TEST COMPONENTI - line follower
// Prima di caricarlo: sollevare il robot (ruote in aria)!
#define STBY 4
#define AIN1 7
#define AIN2 8
#define PWMA 5
#define BIN1 9
#define BIN2 10
#define PWMB 6
#define BUZZER 13

const int sensorPins[8] = {A0,A1,A2,A3,A4,A5,A6,A7};

void beep(int ms) {
  digitalWrite(BUZZER, HIGH);
  delay(ms);
  digitalWrite(BUZZER, LOW);
}

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER, OUTPUT);
  pinMode(STBY, OUTPUT);  digitalWrite(STBY, HIGH);
  pinMode(AIN1, OUTPUT);  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);  pinMode(BIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);  pinMode(PWMB, OUTPUT);

  Serial.println("1) Buzzer: due bip");
  beep(300); delay(300); beep(300);
  delay(1000);

  Serial.println("2) Motore SINISTRO avanti");
  digitalWrite(AIN1, LOW); digitalWrite(AIN2, HIGH);
  analogWrite(PWMA, 100); delay(1500); analogWrite(PWMA, 0);
  delay(500);

  Serial.println("3) Motore DESTRO avanti");
  digitalWrite(BIN1, LOW); digitalWrite(BIN2, HIGH);
  analogWrite(PWMB, 100); delay(1500); analogWrite(PWMB, 0);

  Serial.println("4) Sensori: passa il nastro nero sotto la barra");
}

void loop() {
  for (int i = 0; i < 8; i++) {
    Serial.print(analogRead(sensorPins[i]));
    Serial.print('\t');
  }
  Serial.println();
  delay(200);
}
