# Hoops: Winkel des 270°-Servos per BLE einstellen

Der MG996R an **D9** wird hier als **Neigungsservo** angesteuert. Das ist ein
eigener Test fuer die Schussbahn: Er spannt keine Zahnstange und hat keinen
automatischen Schussbefehl. Die Eingabe bezeichnet zunächst den **Winkel der
Servowelle**, nicht den tatsächlichen Abschusswinkel. Der Zusammenhang zur
Neigung des Werfers muss nach dem Anbau gemessen und kalibriert werden.

## Befehle

| Eingabe + Enter | Wirkung |
| --- | --- |
| `C` | Servo zunächst ungefähr mittig auf 135° stellen; als erster Befehl erforderlich |
| `A` | 45° Servowinkel |
| `B` | 90° Servowinkel |
| `D` | 180° Servowinkel |
| `E` | 225° Servowinkel |
| `A90` | Alternativ einen freien Gradwert senden |
| `A15` bis `A255` | Zugelassener Bereich mit Abstand zu den Servo-Enden |
| `S` | Laufende Bewegung stoppen, aktuelle Position weiter halten |
| `?` | Aktuellen Zielwert und Signalwert anzeigen |

Der Sketch sendet beim Einschalten **noch kein Servosignal**. Der erste
Bewegungsbefehl muss `C` (oder `A135`) sein. Danach wird das Ziel in kleinen Schritten
angefahren. `S` unterbricht die Bewegung, schaltet aber **nicht** die
Servo-Stromversorgung ab. Wenn die Mechanik klemmt: externe Versorgung
trennen.

## Anschluesse

| Bauteil | Arduino Uno / Versorgung |
| --- | --- |
| MG996R Signal | D9 |
| MG996R Rot | Externe geregelte 5–6 V, ausreichende Stromreserve |
| MG996R Braun/Schwarz | GND der Servoversorgung **und** Arduino-GND |
| CC2541/ZS-040 TXD | D10 |
| CC2541/ZS-040 RXD | D11 ueber Spannungsteiler |
| CC2541/ZS-040 VCC/GND | Arduino 5V/GND, falls die Traegerplatine 5 V Eingang erlaubt |

Spannungsteiler: **D11 → 1 kΩ → RXD**, dazu **RXD → 2 kΩ → GND**.
Der Uno braucht auch nach dem Abziehen des Laptops Strom, zum Beispiel
ueber eine USB-Powerbank. Die 9-V-Batterie darf nicht direkt am Servo liegen.

## Mac-Terminal ueber BLE

Im VS-Code-Terminal im `hoops`-Ordner:

```bash
ble_terminal/.venv/bin/python ble_terminal/ble_terminal.py
```

Der BLE-Client sendet die Buchstaben mit Zeilenende an den Arduino und fasst
zerstückelte BLE-Antworten zu Zeilen zusammen. Leere Benachrichtigungen
werden nicht mehr als `Arduino:` angezeigt.
In der Scan-Liste das Hoops-Modul mit dem Dienst `ffe0` auswählen.
`arduino-cli monitor` ueber USB bleibt bei angeschlossenem Kabel mit
**115200 Baud** moeglich. Der CC2541-UART ist auf **9600 Baud** eingestellt.

Die Winkelabbildung im Code geht von [TianKongRCs 500–2500 µs fuer
0–270°](https://www.tiankongrc.com/sale-51878078-tiankongrc-mg995-mg996r-mg946-mg947-standard-servo-motor13-kg-torque.html)
aus. Die Grenzen 15–255° lassen Abstand zu den mechanischen Servo-Enden.
Die sichere **Werferneigung** ist nach der Montage separat zu bestimmen.
