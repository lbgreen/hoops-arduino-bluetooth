#include <Servo.h>
#include <SoftwareSerial.h>

// TianKongRC MG996R, 270-degree positional version.
// TianKongRC MG996R의 270도 위치 제어 모델입니다.
// Test only with a free servo and regulated 5-6 V power.
// 서보를 기구에서 분리하고 안정적인 5~6V 전원으로만 시험하세요.
const byte SERVO_PIN = 9;
// Arduino RX <- Bluetooth TXD.
// Arduino RX는 블루투스 TXD에서 신호를 받습니다.
const byte BT_RX_PIN = 10;
// Arduino TX -> voltage divider -> Bluetooth RXD.
// Arduino TX는 전압 분배기를 거쳐 블루투스 RXD에 연결됩니다.
const byte BT_TX_PIN = 11;
// Keep 100 us away from the manufacturer's 500 us endpoint.
// 제조사의 500us 끝값에서 100us 여유를 둡니다.
const int MIN_PULSE_US = 600;
// Keep 100 us away from the manufacturer's 2500 us endpoint.
// 제조사의 2500us 끝값에서 100us 여유를 둡니다.
const int MAX_PULSE_US = 2400;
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
  reply.println(F("STOP: servo signal off"));
}

void startServo(Stream &reply) {
  if (running) {
    reply.println(F("Sweep already running"));
    return;
  }
  pulseUs = 1500;
  direction = 1;
  servo.attach(SERVO_PIN, 500, 2500);
  servo.writeMicroseconds(pulseUs);
  lastStep = millis();
  running = true;
  reply.println(F("START: sweeping from 600 to 2400 us"));
}

void readCommands(Stream &port) {
  while (port.available()) {
    char command = port.read();
    if (command == 'r' || command == 'R') startServo(port);
    else if (command == 's' || command == 'S') stopServo(port);
    else if (command == '?') {
      port.println(running ? F("Sweep running; s=Stop") : F("Ready; r=Start"));
    }
  }
}

void setup() {
  digitalWrite(SERVO_PIN, LOW);
  // Do not output a servo signal at startup.
  // 시작할 때는 서보 신호를 출력하지 않습니다.
  pinMode(SERVO_PIN, OUTPUT);
  Serial.begin(115200);
  bluetooth.begin(9600);
  Serial.println(F("Hoops sweep ready: r=Start, s=Stop, ?=Status"));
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
