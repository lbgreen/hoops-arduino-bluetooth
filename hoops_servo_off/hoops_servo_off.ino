// Sicherheits-Sketch: kein Servosignal an D9, kein Bluetooth.
// Die externe Servoversorgung bei einem blockierten Servo sofort trennen.

const byte SERVO_PIN = 9;

void setup() {
  digitalWrite(SERVO_PIN, LOW);
  pinMode(SERVO_PIN, OUTPUT);
  Serial.begin(115200);
  Serial.println(F("Hoops: Servosignal an D9 deaktiviert."));
}

void loop() {
  // Absichtlich keine Bewegung.
}
