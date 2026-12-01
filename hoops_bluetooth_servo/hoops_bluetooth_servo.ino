#include <Servo.h>
#include <SoftwareSerial.h>

// Arduino Uno/Nano (5 V), HC-05/HC-06 on ZS-040, MG996R servo.
// Arduino Uno/Nano(5V), ZS-040의 HC-05/HC-06, MG996R 서보 구성입니다.
const byte SERVO_PIN = 9;
// Arduino RX <- Bluetooth TXD.
// Arduino RX는 블루투스 TXD에서 신호를 받습니다.
const byte BT_RX_PIN = 10;
// Arduino TX -> voltage divider -> Bluetooth RXD.
// Arduino TX는 전압 분배기를 거쳐 블루투스 RXD에 연결됩니다.
const byte BT_TX_PIN = 11;

// Adjust these limits for the launcher's mechanical stops before installation.
// 설치 전에 발사 장치의 기계적 끝 위치에 맞게 이 제한값을 조정하세요.
const byte MIN_ANGLE = 30;
const byte MAX_ANGLE = 120;

SoftwareSerial bluetooth(BT_RX_PIN, BT_TX_PIN);
Servo shooter;

struct CommandState {
  unsigned int angle = 0;
  byte digits = 0;
  bool invalid = false;
};

CommandState btCommand;
CommandState usbCommand;

// A line containing a degree value (for example, "90\n") moves the servo.
// 각도 값 한 줄(예: "90\n")을 보내면 서보가 움직입니다.
void readCommands(Stream &port, CommandState &command) {
  while (port.available()) {
    char c = port.read();

    if (c == '\n' || c == '\r') {
      if (command.digits > 0 || command.invalid) {
        if (command.invalid || command.angle < MIN_ANGLE ||
            command.angle > MAX_ANGLE) {
          port.print(F("ERR: angle "));
          port.print(MIN_ANGLE);
          port.print(F("-"));
          port.println(MAX_ANGLE);
        } else {
          // The servo signal is enabled only after the first valid command.
          // 첫 유효한 명령을 받은 뒤에만 서보 신호를 활성화합니다.
          shooter.write(command.angle);
          if (!shooter.attached()) shooter.attach(SERVO_PIN);
          port.print(F("OK: "));
          port.println(command.angle);
        }
      }
      command = CommandState{};
    } else if (c >= '0' && c <= '9' && command.digits < 3 &&
               !command.invalid) {
      command.angle = command.angle * 10 + (c - '0');
      ++command.digits;
    } else {
      command.invalid = true;
    }
  }
}

void setup() {
  Serial.begin(115200);
  // Common data-mode speed for HC-05/HC-06.
  // HC-05/HC-06의 일반적인 데이터 모드 속도입니다.
  bluetooth.begin(9600);
  Serial.println(F("Hoops ready. Send an angle number and press Enter."));
}

void loop() {
  readCommands(bluetooth, btCommand);
  // Also accept commands from the USB serial monitor.
  // USB 시리얼 모니터에서도 명령을 받습니다.
  readCommands(Serial, usbCommand);
}
