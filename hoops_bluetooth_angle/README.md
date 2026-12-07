# Hoops: Set the 180° tilt servo over BLE
# Hoops: BLE로 180° 기울기 서보 설정

This sketch controls only the **180° tilt servo on D9**. It does not drive the separate 360° shooting motor, cock the rack, or trigger a shot. Commands specify a **nominal servo shaft angle**, not the calibrated launch angle. Measure the relationship after installing the mechanism.

이 스케치는 **D9의 180° 기울기 서보만** 제어합니다. 별도의 360° 발사 모터를 구동하거나 랙을 당기거나 발사하지 않습니다. 명령은 보정된 발사 각도가 아니라 **명목상 서보 축 각도**를 지정합니다. 기구를 설치한 뒤 두 각도의 관계를 측정하세요.

## Commands
## 명령

| Input + Enter<br>입력 후 Enter | Action<br>동작 |
| --- | --- |
| `C` | Center near 90°; required as the first movement command<br>약 90°로 중앙 정렬하며 첫 이동 명령으로 필요 |
| `A` | 45° servo angle<br>서보 각도 45° |
| `B` | 67° nominal servo angle<br>명목상 서보 각도 67° |
| `D` | 112° nominal servo angle<br>명목상 서보 각도 112° |
| `E` | 135° nominal servo angle<br>명목상 서보 각도 135° |
| `A100` | Example of a custom angle<br>임의 각도 입력 예시 |
| `A45` through `A135` | Initial limited test range; calibrate for the actual servo and mechanism<br>실제 서보와 기구에 맞게 보정해야 하는 초기 제한 시험 범위 |
| `S` | Stop movement and hold the current position<br>움직임을 멈추고 현재 위치 유지 |
| `?` | Show the target angle and current pulse width<br>목표 각도와 현재 펄스 폭 표시 |

The sketch sends **no servo signal at startup**. First send `C` or `A90`; later targets are reached in small steps. `S` stops movement but **does not disconnect servo power**. If the mechanism binds, disconnect the external servo supply.

스케치는 시작할 때 **서보 신호를 출력하지 않습니다**. 먼저 `C` 또는 `A90`을 보내세요. 이후 목표 위치까지 작은 단계로 이동합니다. `S`는 움직임을 멈추지만 **서보 전원을 차단하지는 않습니다**. 기구가 걸리면 외부 서보 전원을 분리하세요.

## Wiring
## 배선

[See the BLE wiring diagram](../docs/ble_wiring.svg).
[BLE 배선도 보기](../docs/ble_wiring.svg).

| Part<br>부품 | Arduino Uno or supply<br>Arduino Uno 또는 전원 |
| --- | --- |
| 180° tilt servo signal<br>180° 기울기 서보 신호 | D9 |
| Tilt servo positive wire<br>기울기 서보 양극 선 | Separate regulated supply matching the servo rating<br>서보 정격에 맞는 별도의 안정적인 전원 |
| Tilt servo ground wire<br>기울기 서보 GND 선 | Servo supply GND **and** Uno GND<br>서보 전원 GND **및** Uno GND |
| CC2541/ZS-040 TXD | D10 |
| CC2541/ZS-040 RXD | D11 through a voltage divider<br>전압 분배기를 거쳐 D11에 연결 |
| CC2541/ZS-040 VCC/GND | Uno 5 V/GND only if the carrier board accepts 5 V input<br>기판이 5V 입력을 허용하는 경우에만 Uno 5V/GND에 연결 |

Voltage divider: **D11 → 1 kΩ → RXD**, plus **RXD → 2 kΩ → GND**. The Uno needs power after disconnecting the laptop, for example a USB power bank. Do not connect a 9 V battery directly to the servo.

전압 분배기: **D11 → 1kΩ → RXD**, 그리고 **RXD → 2kΩ → GND**입니다. 노트북을 분리한 뒤에도 Uno에는 USB 보조 배터리 등의 전원이 필요합니다. 9V 배터리를 서보에 직접 연결하지 마세요.

## macOS BLE terminal
## macOS BLE 터미널

From the `hoops` repository root in the VS Code terminal:

VS Code 터미널에서 `hoops` 저장소의 최상위 폴더로 이동해 실행하세요.

```bash
ble_terminal/.venv/bin/python ble_terminal/ble_terminal.py
```

Select the Hoops module advertising service `ffe0`. The client sends commands with a newline, joins BLE reply fragments, and hides empty notifications. A USB serial monitor can also be used at **115200 baud**; the CC2541 UART runs at **9600 baud**.

검색 목록에서 서비스 `ffe0`을 알리는 Hoops 모듈을 선택하세요. 클라이언트는 명령 끝에 줄바꿈을 붙여 보내고, 나뉜 BLE 응답을 합치며, 빈 알림은 숨깁니다. USB 시리얼 모니터도 **115200보드**로 사용할 수 있고, CC2541 UART는 **9600보드**로 동작합니다.

The sketch uses 1500 µs for center and limits test commands to 1250–1750 µs, corresponding to nominal 45–135° commands on a standard 1000–2000 µs / 0–180° mapping. [Arduino's Servo library documents this common pulse convention](https://github.com/arduino-libraries/Servo/blob/master/docs/api.md). The actual servo and installed mechanism may have different limits. Determine the safe **launcher tilt** before expanding the range.

스케치는 1500µs를 중앙값으로 사용하고 시험 명령을 1250~1750µs로 제한합니다. 이는 일반적인 1000~2000µs / 0~180° 변환에서 명목상 45~135°에 해당합니다. [Arduino Servo 라이브러리는 이 일반적인 펄스 규칙을 설명합니다](https://github.com/arduino-libraries/Servo/blob/master/docs/api.md). 실제 서보와 설치된 기구의 한계는 다를 수 있습니다. 범위를 넓히기 전에 안전한 **발사 장치 기울기**를 확인하세요.
