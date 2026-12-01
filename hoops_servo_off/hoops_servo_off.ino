// Safety sketch: no servo signal on D9 and no Bluetooth.
// 안전용 스케치: D9에서 서보 신호를 출력하지 않고 블루투스를 사용하지 않습니다.
// Disconnect external servo power immediately if the servo stalls.
// 서보가 멈춰 버리면 외부 서보 전원을 즉시 분리하세요.

const byte SERVO_PIN = 9;

void setup() {
  digitalWrite(SERVO_PIN, LOW);
  pinMode(SERVO_PIN, OUTPUT);
  Serial.begin(115200);
  Serial.println(F("Hoops: servo signal on D9 disabled."));
}

void loop() {
  // Intentionally no movement.
  // 의도적으로 움직이지 않습니다.
}
