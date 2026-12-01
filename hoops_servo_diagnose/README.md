# Controlled servo test without Bluetooth
# 블루투스 없이 진행하는 서보 제어 시험

This sketch sends a short signal on **D9 only after a command**. Use it with the servo detached from the mechanism and with a **separate regulated 5–6 V supply rated for at least 2 A**. Connect Arduino GND to the servo supply ground. Power the Arduino by USB. Never connect 9 V directly to the servo.

이 스케치는 **명령을 받은 뒤에만 D9로 짧은 신호를 보냅니다**. 서보를 기구에서 분리하고 **최소 2A 용량의 별도 안정적인 5~6V 전원**을 사용하세요. Arduino GND와 서보 전원 GND를 연결하세요. Arduino는 USB로 공급하고 서보에 9V를 직접 연결하지 마세요.

Set the serial monitor to **115200 baud** and send:

시리얼 모니터를 **115200보드**로 설정하고 다음을 보내세요.

| Character<br>문자 | Pulse<br>펄스 |
| --- | --- |
| `c` | 1500 µs (approximately center)<br>1500µs(대략 중앙) |
| `-` | 1450 µs (small step in one direction)<br>1450µs(한쪽으로 작은 이동) |
| `+` | 1550 µs (small step in the other direction)<br>1550µs(반대쪽으로 작은 이동) |
| `s` | Disable the servo signal immediately<br>서보 신호 즉시 끄기 |

Each test pulse ends automatically after **200 ms**. These small changes do **not** calibrate the full 270° travel. If the servo pushes against a stop again, **disconnect its power immediately**. The earlier direct 9 V connection may have damaged it.

각 시험 펄스는 **200ms** 후 자동으로 끝납니다. 이 작은 변화만으로 전체 270° 이동 범위를 **보정할 수는 없습니다**. 서보가 다시 끝 위치를 밀면 **즉시 전원을 분리하세요**. 이전의 9V 직접 연결로 서보가 손상되었을 수 있습니다.
