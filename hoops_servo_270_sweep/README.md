# Wiederholter Sweep für den TianKongRC MG996R (270°)

Der Servo wird nach `r` im seriellen Monitor fortlaufend zwischen
**600 und 2400 µs** bewegt. Das liegt jeweils 100 µs innerhalb der von
[TianKongRC angegebenen 500–2500 µs](https://www.tiankongrc.com/sale-51878078-tiankongrc-mg995-mg996r-mg946-mg947-standard-servo-motor13-kg-torque.html).
Die mechanischen Anschläge sind über den Arduino nicht messbar; diese Werte
werden nur verwendet, wenn der kurze Mittelstellungstest mit korrekter
Versorgung funktioniert hat.

- Servo-Signal an Arduino D9.
- Servo separat mit geregelten 5–6 V und mindestens 2 A versorgen.
- Servo-GND und Arduino-GND verbinden; Arduino per USB versorgen.
- Den Servo zunächst ohne Werfermechanik/Feder testen.
- Über USB den seriellen Monitor mit **115200 Baud** öffnen. `r` startet,
  `s` stoppt und schaltet das Servosignal ab. `?` zeigt den Status.
- Wenn der Servo an einem Anschlag drückt oder heiß wird: externe
  Servoversorgung sofort trennen.

## Bluetooth Low Energy (CC2541 auf ZS-040-Trägerplatine)

| Modulanschluss | Arduino Uno |
| --- | --- |
| VCC | Arduino 5V, **nur wenn die ZS-040-Platine 5 V Eingang erlaubt** |
| GND | GND |
| TXD | D10 |
| RXD | D11 **über Spannungsteiler** |

Spannungsteiler: **D11 → 1 kΩ → RXD** und **RXD → 2 kΩ → GND**.
`STATE` und `EN/KEY` bleiben unbeschaltet. Die Arduino-Seite der
Bluetooth-UART läuft mit **9600 Baud**. Der Test `?` hat über den BLE-Dienst
**FFE0/FFE1** bereits die Arduino-Antwort `Bereit; r=Start` geliefert.

Nach dem Abziehen des Laptop-USB-Kabels braucht der **Arduino weiterhin eine
eigene Versorgung**, zum Beispiel eine USB-Powerbank am USB-Anschluss. Der
Servo behält seine separate geregelte 5–6-V-Versorgung. Die Masseleitungen
von Arduino und Servoversorgung müssen verbunden bleiben. Der Servo darf
nicht über den Arduino-5V-Pin versorgt werden.

Auf dem Mac wird dieses BLE-Modul **nicht als klassischer `/dev/cu.*`-Port**
genutzt. Verwendet den [BLE-Terminalclient](../ble_terminal/README.md) im
VS-Code-Terminal. Er kann `r`, `s` und `?` senden und zeigt die Antwort an.

**Neue Sketches werden mit dieser D10/D11-Verkabelung weiterhin per USB
hochgeladen.** Der Uno-Bootloader benutzt die Hardware-Seriell-Schnittstelle
und einen Reset beim Upload. Das CC2541-Modul stellt dem Mac nur BLE-GATT
bereit, nicht den USB-Seriell-Port des Uno.

Der Sketch beginnt nach Upload oder Reset **nicht automatisch** mit der
Bewegung. `MIN_PULSE_US` und `MAX_PULSE_US` sind oben im Sketch anpassbar,
nachdem die sicheren Grenzen des konkreten Servos überprüft wurden.

## VS-Code-Terminal

Das integrierte Terminal mit **Ctrl+`** (Mac) oder über **Terminal → Neues
Terminal** öffnen. Für USB-Diagnose:

```bash
arduino-cli monitor -p /dev/cu.usbmodem1301 -c baudrate=115200
```

Vor dem Hochladen neuer Sketches den USB-Monitor mit **Ctrl+C** schließen:

```bash
arduino-cli compile --fqbn arduino:avr:uno hoops_servo_270_sweep
arduino-cli upload -p /dev/cu.usbmodem1301 --fqbn arduino:avr:uno hoops_servo_270_sweep
arduino-cli monitor -p /dev/cu.usbmodem1301 -c baudrate=115200
```

Danach mit `r` + Enter starten und mit `s` + Enter stoppen.
Für die drahtlose Steuerung danach den Befehl aus der BLE-Terminal-Anleitung
verwenden.
