#include <Servo.h>

// Test fuer einen MG996R-Positionsservo am Arduino Uno/Nano.
// Ohne Bluetooth und nur ohne angeschlossene Federmechanik testen.
const byte SERVO_PIN = 9;
const int MIN_ANGLE = 80;
const int MAX_ANGLE = 100;
const int STEP_DELAY_MS = 30;

Servo servo;
int angle = 90;
int direction = 1;

void setup() {
  servo.write(angle);
  servo.attach(SERVO_PIN);
}

void loop() {
  servo.write(angle);
  delay(STEP_DELAY_MS);

  angle += direction;
  if (angle >= MAX_ANGLE || angle <= MIN_ANGLE) {
    direction = -direction;
  }
}
