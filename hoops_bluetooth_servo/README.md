# Hoops: MG996R per Bluetooth ansteuern

**Aktueller Aufbau:** Euer Funkchip ist ein **CC2541 (Bluetooth Low Energy)**.
Diese erste Anleitung war für HC-05/HC-06 (Bluetooth Classic) gedacht.
Verwendet für den laufenden 270°-Sweep den
[aktuellen Sketch](../hoops_servo_270_sweep/hoops_servo_270_sweep.ino) und den
[Mac-BLE-Terminalclient](../ble_terminal/README.md).

Der Sketch `hoops_bluetooth_servo.ino` ist für einen **5-V-Arduino Uno oder Nano**
und ein **HC-05/HC-06-Bluetooth-Modul auf einer ZS-040-Trägerplatine** ausgelegt.
Die Aufschrift „ZS-040“ allein identifiziert den Funkchip nicht eindeutig. Prüft
die Beschriftung auf dem kleinen aufgelöteten Modul und die Angaben auf eurer Platine.

**Hinweis für euer 270°-Modell:** Die Zahlen im Sketch sind Steuerwerte der
Arduino-Servo-Bibliothek auf einer Skala von 0–180, keine kalibrierten
270°-Winkel. Verwendet diesen Sketch erst wieder nach Klärung der
Stromversorgung und Kalibrierung des konkreten Servos.

## Anschlüsse

| Bauteil | Anschluss | Wohin |
| --- | --- | --- |
| Bluetooth ZS-040 | VCC | Arduino **5V**, nur wenn die Platine 3,6–6 V Eingangsspannung zulässt |
| Bluetooth ZS-040 | GND | Arduino **GND** |
| Bluetooth ZS-040 | TXD | Arduino **D10** (SoftwareSerial RX) |
| Bluetooth ZS-040 | RXD | Arduino **D11** (SoftwareSerial TX) **über Spannungsteiler** |
| MG996R | Signal (orange/gelb) | Arduino **D9** |
| MG996R | Plus (rot) | **+5 bis +6 V einer externen, geregelten Versorgung** |
| MG996R | Minus (braun/schwarz) | Minus der externen Versorgung **und Arduino GND** |

Spannungsteiler für Bluetooth-RXD: **D11 → 1 kΩ → Knoten → RXD** und
**Knoten → 2 kΩ → GND**. So wird das 5-V-Signal von D11 auf etwa 3,3 V
abgesenkt. TXD des Bluetooth-Moduls kann direkt zu D10. `STATE` und
`EN/KEY` bleiben frei.

Der MG996R ist ein **Positionsservo, kein Schrittmotor**. Ein Stepper-Treiber ist
daher nicht nötig. Sein Signal kommt direkt von D9. **Versorgt den Servo nicht
über den 5V-Pin des Arduino oder über einen digitalen Pin.** Nutzt für einen
Servo ein geregeltes 5–6-V-Netzteil mit etwa **2–3 A Stromreserve**; verbindet
die Massen (GND) der beiden Stromversorgungen. Die externe Spannung gehört
an die Servo-Stromleitung, nicht an `VIN` des Arduino.
**Eine 9-V-Batterie darf nicht direkt an die Servokabel angeschlossen werden.**
Das übersteigt die Nennspannung des MG996R und kann ihn beschädigen.

## Bedienung

1. Zum ersten Test den Servo **ohne Federmechanik/Last** anschließen.
2. Im Arduino-Editor das Board Uno oder Nano auswählen und den Sketch hochladen.
3. Das HC-05/HC-06 mit einem Bluetooth-Serial-Terminal koppeln; im Datenmodus
   verwendet der Sketch **9600 Baud**. Alternativ den Arduino-Serial-Monitor
   über USB mit **115200 Baud** öffnen.
4. Eine Zahl mit Zeilenende/Enter senden, z. B. `90` oder `60`. Die Antwort
   lautet `OK: 90` beziehungsweise `ERR: Winkel 30-120`.

Beim Start wird **kein Servosignal** ausgegeben; erst ein gültiger Befehl
aktiviert den Servo. Die im Sketch voreingestellten **Steuerwerte 30–120**
sind keine Gradangaben für euren 270°-Servo. Vor der Verwendung muss dessen
Impulsbereich mit der passenden Stromversorgung und ohne Federmechanik
kalibriert werden. `MIN_ANGLE` und `MAX_ANGLE` begrenzen derzeit nur die
Arduino-Steuerwerte.

Falls keine Bluetooth-Verbindung zustande kommt: Prüft, ob auf der ZS-040-Platine
wirklich ein HC-05/HC-06 sitzt und ob dessen Daten-Baudrate 9600 ist. Der
AT-Konfigurationsmodus kann eine andere Baudrate verwenden.
HC-05/HC-06 nutzen Bluetooth Classic Serial; für die Steuerung mit einem iPhone
ist normalerweise ein geeignetes BLE-Modul nötig.

## Datenblätter und Anleitungen

- [TowerPro MG996R: Spannung, Strom und Rotation](https://towerpro.com.tw/product/mg996r/)
- [Arduino: Servos mit externer Versorgung betreiben](https://docs.arduino.cc/learn/electronics/servo-motors/)
- [Arduino-Servo-Bibliothek: `write()` und `writeMicroseconds()`](https://github.com/arduino-libraries/Servo/blob/master/docs/api.md)
- [ZS-040/HC-05-Anschlussdaten eines Modul-Anbieters](https://protosupplies.com/product/hc-05-zs-040-bluetooth-module/)
