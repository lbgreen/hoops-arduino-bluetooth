#include <Servo.h>
#include <SoftwareSerial.h>

// 180-degree tilt servo on D9; the shooting motor is not controlled here.
// D9의 180도 기울기 서보만 제어하며 발사 모터는 이 스케치에서 제어하지 않습니다.
// Bluetooth Low Energy: CC2541/ZS-040 UART on D10/D11 at 9600 baud.
// 저전력 블루투스: CC2541/ZS-040 UART를 D10/D11에 9600보드로 연결합니다.
const byte SERVO_PIN = 9;
// Arduino RX <- module TXD.
// Arduino RX는 모듈 TXD에서 신호를 받습니다.
const byte BT_RX_PIN = 10;
// Arduino TX -> 1k/2k voltage divider -> module RXD.
// Arduino TX는 1k/2k 전압 분배기를 거쳐 모듈 RXD에 연결됩니다.
const byte BT_TX_PIN = 11;

// Start with a conservative 1250..1750 us pulse range around 1500 us.
// 처음에는 1500us를 중심으로 보수적인 1250..1750us 펄스 범위를 사용합니다.
// The nominal 45..135 degree commands must be calibrated on the actual servo.
// 명목상 45..135도 명령은 실제 서보에 맞게 보정해야 합니다.
const int MIN_ANGLE = 45;
const int MAX_ANGLE = 135;
const int CENTER_ANGLE = 90;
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
  return 1000 + (long(angle) * 1000L + 90L) / 180L;
}

int presetAngle(char command) {
  switch (command) {
    case 'A': case 'a': return 45;
    case 'B': case 'b': return 67;
    case 'C': case 'c': return 90;
    case 'D': case 'd': return 112;
    case 'E': case 'e': return 135;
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
      port.println(F("Ready: send C or A90 first"));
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
    if (positioned) targetAngle = (long(currentUs - 1000) * 180 + 500) / 1000;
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
    port.println(F("ERR: use A45 through A135"));
    return;
  }
  if (!positioned && angle != CENTER_ANGLE) {
    port.println(F("ERR: center with C or A90 first"));
    return;
  }

  if (!positioned) {
    angleServo.attach(SERVO_PIN, 1000, 2000);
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
  // No servo signal before the first A90/C command.
  // 첫 A90/C 명령 전에는 서보 신호를 출력하지 않습니다.
  pinMode(SERVO_PIN, OUTPUT);
  Serial.begin(115200);
  bluetooth.begin(9600);
  Serial.println(F("Hoops tilt control: C first, then A-E or A45..A135"));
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
