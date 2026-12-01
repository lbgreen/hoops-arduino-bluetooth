#include <Servo.h>
#include <SoftwareSerial.h>

// TianKongRC MG996R, 270-Grad-Positionsvariante.
// Nur mit geregelten 5-6 V und freiem Servo testen.
const byte SERVO_PIN = 9;
const byte BT_RX_PIN = 10;  // Arduino RX <- Bluetooth TXD
const byte BT_TX_PIN = 11;  // Arduino TX -> Spannungsteiler -> Bluetooth RXD
const int MIN_PULSE_US = 600;   // 100 us Abstand zum Hersteller-Endwert 500 us
const int MAX_PULSE_US = 2400;  // 100 us Abstand zum Hersteller-Endwert 2500 us
const int STEP_US = 10;
const unsigned long STEP_INTERVAL_MS = 25;

Servo servo;
SoftwareSerial bluetooth(BT_RX_PIN, BT_TX_PIN);
bool running = false;
int pulseUs = 1500;
int direction = 1;
unsigned long lastStep = 0;

void stopServo(Stream &reply) {
  if (servo.attached()) servo.detach();
  digitalWrite(SERVO_PIN, LOW);
  pinMode(SERVO_PIN, OUTPUT);
  running = false;
  reply.println(F("STOP: Servosignal aus"));
}

void startServo(Stream &reply) {
  if (running) {
    reply.println(F("Sweep laeuft bereits"));
    return;
  }
  pulseUs = 1500;
  direction = 1;
  servo.attach(SERVO_PIN, 500, 2500);
  servo.writeMicroseconds(pulseUs);
  lastStep = millis();
  running = true;
  reply.println(F("START: Sweep zwischen 600 und 2400 us"));
}

void readCommands(Stream &port) {
  while (port.available()) {
    char command = port.read();
    if (command == 'r' || command == 'R') startServo(port);
    else if (command == 's' || command == 'S') stopServo(port);
    else if (command == '?') {
      port.println(running ? F("Sweep laeuft; s=Stop") : F("Bereit; r=Start"));
    }
  }
}

void setup() {
  digitalWrite(SERVO_PIN, LOW);
  pinMode(SERVO_PIN, OUTPUT);  // Beim Start kein Servosignal.
  Serial.begin(115200);
  bluetooth.begin(9600);
  Serial.println(F("Hoops Sweep bereit: r=Start, s=Stop, ?=Status"));
}

void loop() {
  readCommands(bluetooth);
  readCommands(Serial);

  if (running && millis() - lastStep >= STEP_INTERVAL_MS) {
    lastStep = millis();
    pulseUs += direction * STEP_US;
    if (pulseUs >= MAX_PULSE_US) {
      pulseUs = MAX_PULSE_US;
      direction = -1;
    } else if (pulseUs <= MIN_PULSE_US) {
      pulseUs = MIN_PULSE_US;
      direction = 1;
    }
    servo.writeMicroseconds(pulseUs);
  }
}
