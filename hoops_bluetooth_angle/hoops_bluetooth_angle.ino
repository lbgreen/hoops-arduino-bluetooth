#include <Servo.h>
#include <SoftwareSerial.h>

// TianKongRC MG996R (270-degree positional servo) on D9.
// TianKongRC MG996R(270도 위치 제어 서보)를 D9에 연결합니다.
// Bluetooth Low Energy: CC2541/ZS-040 UART on D10/D11 at 9600 baud.
// 저전력 블루투스: CC2541/ZS-040 UART를 D10/D11에 9600보드로 연결합니다.
const byte SERVO_PIN = 9;
// Arduino RX <- module TXD.
// Arduino RX는 모듈 TXD에서 신호를 받습니다.
const byte BT_RX_PIN = 10;
// Arduino TX -> 1k/2k voltage divider -> module RXD.
// Arduino TX는 1k/2k 전압 분배기를 거쳐 모듈 RXD에 연결됩니다.
const byte BT_TX_PIN = 11;

// Per the manufacturer, 500..2500 us corresponds to about 0..270 degrees.
// 제조사에 따르면 500..2500us는 약 0..270도에 해당합니다.
// The 15..255 degree range leaves room before the servo's mechanical stops.
// 15..255도 범위는 서보의 기계적 끝 위치에 여유를 둡니다.
const int MIN_ANGLE = 15;
const int MAX_ANGLE = 255;
const int CENTER_ANGLE = 135;
const int STEP_US = 5;
const unsigned long STEP_INTERVAL_MS = 20;

Servo angleServo;
SoftwareSerial bluetooth(BT_RX_PIN, BT_TX_PIN);

struct InputState {
  char line[8] = {};
  byte length = 0;
  bool invalid = false;
};

InputState usbInput;
InputState btInput;
bool positioned = false;
int currentUs = 1500;
int targetUs = 1500;
int targetAngle = CENTER_ANGLE;
unsigned long lastStep = 0;

int angleToPulse(int angle) {
  return 500 + (long(angle) * 2000L + 135L) / 270L;
}

int presetAngle(char command) {
  switch (command) {
    case 'A': case 'a': return 45;
    case 'B': case 'b': return 90;
    case 'C': case 'c': return 135;
    case 'D': case 'd': return 180;
    case 'E': case 'e': return 225;
    default: return -1;
  }
}

void handleCommand(Stream &port, const InputState &input) {
  if (input.invalid || input.length == 0) {
    if (input.invalid) port.println(F("ERR: invalid command"));
    return;
  }

  if (input.length == 1 && input.line[0] == '?') {
    if (!positioned) {
      port.println(F("Ready: send C or A135 first"));
    } else {
      port.print(F("Target A"));
      port.print(targetAngle);
      port.print(F(", pulse "));
      port.print(currentUs);
      port.println(F(" us"));
    }
    return;
  }

  if (input.length == 1 && (input.line[0] == 's' || input.line[0] == 'S')) {
    // Stop moving; keep the servo holding its position.
    // 움직임을 멈추고 서보가 현재 위치를 유지하게 합니다.
    targetUs = currentUs;
    if (positioned) targetAngle = (long(currentUs - 500) * 270 + 1000) / 2000;
    port.println(F("STOP: position held"));
    return;
  }

  int angle = input.length == 1 ? presetAngle(input.line[0]) : -1;
  if (angle < 0) {
    if (input.length < 2 || (input.line[0] != 'A' && input.line[0] != 'a')) {
      port.println(F("ERR: send A-E, A<degrees>, S, or ?"));
      return;
    }
    angle = 0;
    for (byte i = 1; i < input.length; ++i) {
      char c = input.line[i];
      if (c < '0' || c > '9') {
        port.println(F("ERR: expected degrees"));
        return;
      }
      angle = angle * 10 + (c - '0');
    }
  }

  if (angle < MIN_ANGLE || angle > MAX_ANGLE) {
    port.println(F("ERR: use A15 through A255"));
    return;
  }
  if (!positioned && angle != CENTER_ANGLE) {
    port.println(F("ERR: center with C or A135 first"));
    return;
  }

  if (!positioned) {
    angleServo.attach(SERVO_PIN, 500, 2500);
    angleServo.writeMicroseconds(1500);
    positioned = true;
  }
  targetAngle = angle;
  targetUs = angleToPulse(angle);
  lastStep = millis();
  port.print(F("OK: target A"));
  port.println(angle);
}

void readCommands(Stream &port, InputState &input) {
  while (port.available()) {
    char c = port.read();
    if (c == '\n' || c == '\r') {
      handleCommand(port, input);
      input = InputState{};
    } else if (input.length < sizeof(input.line) - 1 && !input.invalid) {
      input.line[input.length++] = c;
    } else {
      input.invalid = true;
    }
  }
}

void setup() {
  digitalWrite(SERVO_PIN, LOW);
  // No servo signal before the first A135/C command.
  // 첫 A135/C 명령 전에는 서보 신호를 출력하지 않습니다.
  pinMode(SERVO_PIN, OUTPUT);
  Serial.begin(115200);
  bluetooth.begin(9600);
  Serial.println(F("Hoops angle control: C first, then A-E or A15..A255"));
}

void loop() {
  readCommands(bluetooth, btInput);
  readCommands(Serial, usbInput);

  if (positioned && currentUs != targetUs &&
      millis() - lastStep >= STEP_INTERVAL_MS) {
    lastStep = millis();
    if (currentUs < targetUs) {
      currentUs = min(currentUs + STEP_US, targetUs);
    } else {
      currentUs = max(currentUs - STEP_US, targetUs);
    }
    angleServo.writeMicroseconds(currentUs);
  }
}
