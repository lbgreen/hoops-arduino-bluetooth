#include <Servo.h>
#include <SoftwareSerial.h>

// Arduino Uno/Nano (5 V), HC-05/HC-06 auf ZS-040, MG996R-Servo.
const byte SERVO_PIN = 9;
const byte BT_RX_PIN = 10;  // Arduino RX <- Bluetooth TXD
const byte BT_TX_PIN = 11;  // Arduino TX -> Spannungsteiler -> Bluetooth RXD

// Vor dem Einbau an die mechanischen Anschlaege eures Werfers anpassen.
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

// Eine Zeile mit einer Gradzahl (z. B. "90\n") bewegt den Servo.
void readCommands(Stream &port, CommandState &command) {
  while (port.available()) {
    char c = port.read();

    if (c == '\n' || c == '\r') {
      if (command.digits > 0 || command.invalid) {
        if (command.invalid || command.angle < MIN_ANGLE ||
            command.angle > MAX_ANGLE) {
          port.print(F("ERR: Winkel "));
          port.print(MIN_ANGLE);
          port.print(F("-"));
          port.println(MAX_ANGLE);
        } else {
          // Erst beim ersten gueltigen Befehl wird das Servosignal aktiviert.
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
  bluetooth.begin(9600);  // Ueblicher Datenmodus von HC-05/HC-06.
  Serial.println(F("Hoops bereit. Winkel als Zahl + Enter senden."));
}

void loop() {
  readCommands(bluetooth, btCommand);
  readCommands(Serial, usbCommand);  // Test auch ueber den USB-Serial-Monitor.
}
