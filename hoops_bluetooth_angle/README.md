# Hoops: Set the 270° servo angle over BLE
# Hoops: BLE로 270° 서보 각도 설정

This sketch controls the MG996R on **D9** as a tilt servo. It is a separate test of the launch trajectory: it does not cock the rack or trigger a shot. Commands specify the **servo shaft angle**, not the calibrated launch angle. Measure the relationship after installing the mechanism.

이 스케치는 **D9**의 MG996R을 기울기 조절 서보로 제어합니다. 발사 궤적을 확인하기 위한 별도 시험이며 랙을 당기거나 발사하지 않습니다. 명령은 보정된 발사 각도가 아니라 **서보 축 각도**를 지정합니다. 기구를 설치한 뒤 두 각도의 관계를 측정하세요.

## Commands
## 명령

| Input + Enter<br>입력 후 Enter | Action<br>동작 |
| --- | --- |
| `C` | Center near 135°; required as the first movement command<br>약 135°로 중앙 정렬하며 첫 이동 명령으로 필요 |
| `A` | 45° servo angle<br>서보 각도 45° |
| `B` | 90° servo angle<br>서보 각도 90° |
| `D` | 180° servo angle<br>서보 각도 180° |
| `E` | 225° servo angle<br>서보 각도 225° |
| `A90` | Example of a custom angle<br>임의 각도 입력 예시 |
| `A15` through `A255` | Allowed range with clearance from the servo endpoints<br>서보 끝 위치에 여유를 둔 허용 범위 |
| `S` | Stop movement and hold the current position<br>움직임을 멈추고 현재 위치 유지 |
| `?` | Show the target angle and current pulse width<br>목표 각도와 현재 펄스 폭 표시 |

The sketch sends **no servo signal at startup**. First send `C` or `A135`; later targets are reached in small steps. `S` stops movement but **does not disconnect servo power**. If the mechanism binds, disconnect the external servo supply.

스케치는 시작할 때 **서보 신호를 출력하지 않습니다**. 먼저 `C` 또는 `A135`를 보내세요. 이후 목표 위치까지 작은 단계로 이동합니다. `S`는 움직임을 멈추지만 **서보 전원을 차단하지는 않습니다**. 기구가 걸리면 외부 서보 전원을 분리하세요.

## Wiring
## 배선

[See the BLE wiring diagram](../docs/ble_wiring.svg).
[BLE 배선도 보기](../docs/ble_wiring.svg).

| Part<br>부품 | Arduino Uno or supply<br>Arduino Uno 또는 전원 |
| --- | --- |
| MG996R signal<br>MG996R 신호 | D9 |
| MG996R red wire<br>MG996R 빨간 선 | Separate regulated 5–6 V supply with sufficient current<br>전류 용량이 충분한 별도 안정적인 5~6V 전원 |
| MG996R brown/black wire<br>MG996R 갈색/검은색 선 | Servo supply GND **and** Uno GND<br>서보 전원 GND **및** Uno GND |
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

The angle mapping assumes [TianKongRC's 500–2500 µs range for 0–270°](https://www.tiankongrc.com/sale-51878078-tiankongrc-mg995-mg996r-mg946-mg947-standard-servo-motor13-kg-torque.html). The 15–255° limits leave clearance from the mechanical servo endpoints. Determine the safe **launcher tilt** separately after assembly.

각도 변환은 [TianKongRC의 0~270°에 대한 500~2500µs 범위](https://www.tiankongrc.com/sale-51878078-tiankongrc-mg995-mg996r-mg946-mg947-standard-servo-motor13-kg-torque.html)를 가정합니다. 15~255° 제한은 서보의 기계적 끝 위치에 여유를 둡니다. 조립 후 안전한 **발사 장치 기울기** 범위를 별도로 확인하세요.
