#include <Servo.h>

// Test for an MG996R positional servo on an Arduino Uno/Nano.
// Arduino Uno/Nano에 연결한 MG996R 위치 제어 서보의 시험입니다.
// Test without Bluetooth and with the spring mechanism disconnected.
// 블루투스 없이, 스프링 기구를 분리한 상태에서 시험하세요.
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
