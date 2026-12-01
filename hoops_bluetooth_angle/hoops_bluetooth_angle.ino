#include <Servo.h>
#include <SoftwareSerial.h>

// TianKongRC MG996R (270-Grad-Positionsservo) an D9.
// Bluetooth Low Energy: CC2541/ZS-040, UART auf D10/D11 mit 9600 Baud.
const byte SERVO_PIN = 9;
const byte BT_RX_PIN = 10;  // Arduino RX <- Modul TXD
const byte BT_TX_PIN = 11;  // Arduino TX -> 1k/2k-Spannungsteiler -> Modul RXD

// Laut Hersteller: 500..2500 us entsprechen etwa 0..270 Grad.
// 15..255 Grad lassen Abstand zu den mechanischen Servo-Enden.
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
    if (input.invalid) port.println(F("ERR: Befehl ungueltig"));
    return;
  }

  if (input.length == 1 && input.line[0] == '?') {
    if (!positioned) {
      port.println(F("Bereit: zuerst C oder A135 senden"));
    } else {
      port.print(F("Ziel A"));
      port.print(targetAngle);
      port.print(F(", Signal "));
      port.print(currentUs);
      port.println(F(" us"));
    }
    return;
  }

  if (input.length == 1 && (input.line[0] == 's' || input.line[0] == 'S')) {
    targetUs = currentUs;  // Bewegung anhalten, Servo haelt die Position.
    if (positioned) targetAngle = (long(currentUs - 500) * 270 + 1000) / 2000;
    port.println(F("HALT: Position wird gehalten"));
    return;
  }

  int angle = input.length == 1 ? presetAngle(input.line[0]) : -1;
  if (angle < 0) {
    if (input.length < 2 || (input.line[0] != 'A' && input.line[0] != 'a')) {
      port.println(F("ERR: A-E, A<Grad>, S oder ? senden"));
      return;
    }
    angle = 0;
    for (byte i = 1; i < input.length; ++i) {
      char c = input.line[i];
      if (c < '0' || c > '9') {
        port.println(F("ERR: Gradzahl erwartet"));
        return;
      }
      angle = angle * 10 + (c - '0');
    }
  }

  if (angle < MIN_ANGLE || angle > MAX_ANGLE) {
    port.println(F("ERR: nur A15 bis A255"));
    return;
  }
  if (!positioned && angle != CENTER_ANGLE) {
    port.println(F("ERR: zuerst C oder A135 zentrieren"));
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
  port.print(F("OK: Ziel A"));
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
  pinMode(SERVO_PIN, OUTPUT);  // Kein Servosignal vor dem ersten A135.
  Serial.begin(115200);
  bluetooth.begin(9600);
  Serial.println(F("Hoops Winkelsteuerung: zuerst C, dann A-E oder A15..A255"));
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
