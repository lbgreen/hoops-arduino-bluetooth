#include <Servo.h>

// Controlled test for a detached 270-degree positional servo.
// 기구에서 분리한 270도 위치 제어 서보의 제어된 시험입니다.
// Power the Arduino by USB and the servo separately with regulated 5-6 V / at least 2 A.
// Arduino는 USB로, 서보는 별도의 안정적인 5~6V/최소 2A 전원으로 공급하세요.
// Connect both grounds. Bluetooth is not used in this test.
// 두 장치의 GND를 연결하세요. 이 시험에서는 블루투스를 사용하지 않습니다.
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
  Serial.println(F(" us for 200 ms"));
}

void setup() {
  // No movement at power-up.
  // 전원을 켤 때는 움직이지 않습니다.
  stopSignal();
  Serial.begin(115200);
  Serial.println(F("Hoops servo test ready. c=1500, -=1450, +=1550, s=Stop"));
}

void loop() {
  if (pulseActive && millis() - pulseStart >= PULSE_TIME_MS) {
    stopSignal();
    Serial.println(F("Signal off"));
  }

  while (Serial.available()) {
    char command = Serial.read();
    if (command == 'c' || command == 'C') testPulse(1500);
    else if (command == '-') testPulse(1450);
    else if (command == '+') testPulse(1550);
    else if (command == 's' || command == 'S') {
      stopSignal();
      Serial.println(F("Signal off"));
    }
  }
}
