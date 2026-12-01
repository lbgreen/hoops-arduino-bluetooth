#include <Servo.h>

// Kontrollierter Test fuer einen freiliegenden 270-Grad-Positionsservo.
// Arduino per USB, Servo separat mit geregelten 5-6 V / mindestens 2 A.
// Beide GND verbinden. Kein Bluetooth fuer diesen Test.
const byte SERVO_PIN = 9;
const unsigned long PULSE_TIME_MS = 200;

Servo servo;
bool pulseActive = false;
unsigned long pulseStart = 0;

void stopSignal() {
  if (servo.attached()) servo.detach();
  digitalWrite(SERVO_PIN, LOW);
  pinMode(SERVO_PIN, OUTPUT);
  pulseActive = false;
}

void testPulse(unsigned int microseconds) {
  stopSignal();
  servo.writeMicroseconds(microseconds);
  servo.attach(SERVO_PIN);
  pulseStart = millis();
  pulseActive = true;
  Serial.print(F("Signal: "));
  Serial.print(microseconds);
  Serial.println(F(" us fuer 200 ms"));
}

void setup() {
  stopSignal();  // Beim Einschalten noch keine Bewegung.
  Serial.begin(115200);
  Serial.println(F("Hoops Servo-Test bereit. c=1500, -=1450, +=1550, s=Stop"));
}

void loop() {
  if (pulseActive && millis() - pulseStart >= PULSE_TIME_MS) {
    stopSignal();
    Serial.println(F("Signal aus"));
  }

  while (Serial.available()) {
    char command = Serial.read();
    if (command == 'c' || command == 'C') testPulse(1500);
    else if (command == '-') testPulse(1450);
    else if (command == '+') testPulse(1550);
    else if (command == 's' || command == 'S') {
      stopSignal();
      Serial.println(F("Signal aus"));
    }
  }
}
