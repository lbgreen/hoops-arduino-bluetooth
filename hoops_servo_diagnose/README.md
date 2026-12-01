# Kontrollierter Servotest ohne Bluetooth

Dieser Sketch sendet **nur auf Befehl** ein kurzes Signal an D9. Er ist für den
frei liegenden Servo und eine **separate, geregelte 5–6-V-Versorgung mit
mindestens 2 A** gedacht. Arduino-GND und Minus der Servoversorgung verbinden.
Den Arduino per USB versorgen. Keine 9 V an den Servo anschließen.

Im seriellen Monitor **115200 Baud** wählen und senden:

| Zeichen | Signal |
| --- | --- |
| `c` | 1500 µs (ungefähr Mitte) |
| `-` | 1450 µs (kleiner Schritt in eine Richtung) |
| `+` | 1550 µs (kleiner Schritt in die andere Richtung) |
| `s` | Servosignal sofort abschalten |

Jeder Testimpuls endet automatisch nach **200 ms**. Diese Werte sind bewusst
klein und noch keine Kalibrierung des 270°-Drehbereichs. Wenn der Servo wieder
gegen einen Anschlag drückt, die **Servoversorgung sofort trennen**. Durch die
frühere direkte 9-V-Versorgung kann er beschädigt worden sein.
