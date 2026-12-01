# Hoops: Arduino und Bluetooth

Arduino-Code und Mac-BLE-Terminal für den Servo-Test am Hoops-Werfer. Der aktuelle
Sketch steuert einen TianKongRC MG996R mit 270° Stellweg an D9. Die Befehle
stellen den Winkel der **Servowelle** ein; der Winkel der Schussbahn muss nach
dem Einbau noch gemessen und kalibriert werden.

## Aktueller Stand

- [Winkelsteuerung für den Uno](hoops_bluetooth_angle/README.md): `C` zentriert
  zuerst auf 135°, danach wählen `A` bis `E` die Positionen 45°, 90°, 135°,
  180° und 225°. `A<Gradzahl>` erlaubt 15–255°, `S` hält die Bewegung an und
  `?` zeigt den Status.
- [BLE-Terminal für macOS](ble_terminal/README.md): verbindet den Mac mit dem
  CC2541-Modul über den Dienst FFE0 und die Charakteristik FFE1.
- Die übrigen Sketch-Ordner enthalten frühere Diagnose- und Sweep-Versuche.

Die BLE-Verbindung ist noch ein Prototyp: Bei Servobewegungen wurde ein
Verbindungsabbruch beobachtet. Wenn `?` danach „zuerst C“ meldet, ist der Uno
neu gestartet. Die Ursache ist noch nicht abschließend geklärt; Versorgung,
gemeinsame Masse und Leitungen sollten geprüft werden. Bei Verbindungsverlust
fährt der Sketch zum zuletzt empfangenen Ziel weiter und hält dort die Position.

## Anschluss

| Verbindung | Anschluss |
| --- | --- |
| Servo-Signal | Uno D9 |
| Servo-Versorgung | Separate geregelte 5–6 V mit mindestens 2 A Stromreserve |
| Servo-GND | Mit Uno-GND verbinden |
| CC2541 TXD | Uno D10 |
| CC2541 RXD | Uno D11 über 1 kΩ; vom RXD zusätzlich 2 kΩ nach GND |
| CC2541 VCC/GND | Uno 5 V/GND, sofern die ZS-040-Trägerplatine 5 V Eingang erlaubt |

Den Servo nicht aus dem 5-V-Pin des Uno und nicht direkt aus einer
9-V-Batterie versorgen. Nach dem Abziehen des Laptops braucht der Uno weiterhin
Strom, zum Beispiel über eine USB-Powerbank. Die Sketches werden per USB auf
den Uno geladen; dieses BLE-Modul ersetzt den USB-Upload nicht.

## Starten

Im Repository-Ordner:

```bash
python3 -m venv ble_terminal/.venv
ble_terminal/.venv/bin/python -m pip install -r ble_terminal/requirements.txt
ble_terminal/.venv/bin/python ble_terminal/ble_terminal.py
```

Im Scan das Hoops-Modul mit `ffe0` auswählen. Zuerst `C` senden, dann `A` bis
`E`. Die vollständige Bedienung und Hinweise zum Arduino-Upload stehen in den
verlinkten Anleitungen.
