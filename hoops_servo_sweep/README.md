# Servotest ohne Bluetooth

Dieser Sketch gibt an einen **MG996R-Positionsservo** an **D9** fortlaufend
die Arduino-Servo-Steuerwerte **80 bis 100** aus. Bei eurem 270°-Modell sind
das nicht automatisch 80° bis 100° tatsächlicher Drehwinkel. Der zulässige
Impulsbereich muss anhand des konkreten Modells kalibriert werden. Den Bereich
und die Geschwindigkeit könnt ihr über
`MIN_ANGLE`, `MAX_ANGLE` und `STEP_DELAY_MS` anpassen.

**Erst ohne Federmechanik/Last testen.** Servo-Signal (orange/gelb) an D9,
Servo-Plus (rot) an eine externe geregelte 5–6-V-Versorgung, Servo-Minus
(braun/schwarz) an deren GND und an Arduino-GND. Versorgt den Servo nicht über
den 5V-Pin des Arduino. Eine 9-V-Batterie darf weder direkt am Servo liegen
noch den Servo über den Arduino-5V-Pin versorgen: Im ersten Fall ist die
Spannung zu hoch, im zweiten reicht die Stromversorgung oft nicht. Verwendet
ein geregeltes 5–6-V-Netzteil mit ungefähr 2–3 A Stromreserve. Das
Bluetooth-Modul kann für diesen Test abgesteckt bleiben.

Dieser Sweep-Sketch ist aktuell **nicht auf dem Arduino**; dort läuft der
Sketch ohne Servosignal aus `../hoops_servo_off/`.

Nach dem Einschalten des Sweep-Sketches beginnt die Bewegung automatisch. Wenn der Servo trotz
dieses einfachen Sketches weiterhin unkontrolliert zuckt, trennt die
Servoversorgung und prüft insbesondere die gemeinsame Masse, die Stromstärke
der Versorgung, Steckkontakte und ob es ein 360°-Dauerdrehservo ist.
