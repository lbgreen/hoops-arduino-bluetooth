# BLE-Terminal fuer das Hoops-Projekt (Mac)

Das ZS-040-Modul mit **CC2541** verwendet Bluetooth Low Energy. Es erzeugt
normalerweise keinen klassischen `/dev/cu.HC-05`-Port. Dieses Python-Skript
scannt nach BLE-Geraeten und verbindet sich mit dem passenden UART-Dienst.

Im VS-Code-Terminal im `hoops`-Ordner:

```bash
ble_terminal/.venv/bin/python ble_terminal/ble_terminal.py
```

In der Scan-Liste das Hoops-Modul mit dem Dienst `ffe0` wählen. Für einen
bereits bekannten macOS-BLE-Identifier kann alternativ `--address <UUID>`
angegeben werden. Mit dem aktuellen Winkelsketch erst `C` (135°), danach
`A` (45°), `B` (90°), `D` (180°) oder `E` (225°) senden. Alternativ bleibt
`A<Gradzahl>` verfügbar. `s` hält eine laufende Bewegung an und `?` zeigt
den Status. Bei einem früheren Sweep-Sketch waren `r` und `s` Start/Stop.
`q` beendet das
Terminal; vor dem Beenden mit `s` stoppen. Es werden **keine Befehle
automatisch** gesendet.

Der BLE-Dienst `FFE0` und seine UART-Charakteristik `FFE1` wurden auf diesem
Mac gefunden. Eine `?`-Abfrage kam erfolgreich vom Arduino zurück. Der
Client setzt Antworten aus mehreren BLE-Paketen zusammen und blendet leere
Benachrichtigungen aus.

Wenn die BLE-Verbindung abbricht, bleibt der Client nach der nächsten
Eingabe aktiv, sucht das Modul erneut und verbindet sich wieder. Der
unterbrochene Befehl wird **nicht automatisch erneut gesendet**, damit der
Servo nicht unerwartet fährt. Nach dem Verbinden `?` eingeben; wenn der
Arduino `zuerst C` meldet, hat er neu gestartet und muss erneut mit `C`
zentriert werden.

Falls die lokale virtuelle Python-Umgebung noch nicht existiert:

```bash
python3.12 -m venv ble_terminal/.venv
ble_terminal/.venv/bin/python -m pip install -r ble_terminal/requirements.txt
```

Beim ersten Start kann macOS nach Bluetooth-Zugriff fuer VS Code oder Python
fragen. Diesen Zugriff erlaubt man in **Systemeinstellungen → Datenschutz &
Sicherheit → Bluetooth**. Falls das Modul zwar gefunden wird, aber keine
UART-Charakteristik `FFE1` anbietet, zeigt das Skript seine Dienste an und
fragt nach dem passenden Schreib- und Empfangskanal.

Der Arduino braucht nach dem Abziehen des Laptop-Kabels weiterhin Strom,
zum Beispiel von einer USB-Powerbank. Der Servo benoetigt weiter seine
separate geregelte 5–6-V-Versorgung; alle GND-Leitungen verbinden.
Beim aktuellen Winkelsketch fährt der Servo nach einem Verbindungsabbruch zum
zuletzt empfangenen Ziel weiter und hält dort seine Position. Ein früherer
Sweep-Sketch läuft bis zum Stoppen oder Zurücksetzen weiter.
