# Hoops: Arduino and Bluetooth
# Hoops: 아두이노와 블루투스

Arduino sketches and a macOS BLE terminal for testing the Hoops launcher. The current sketch controls only the **180° tilt servo on D9**. The separate 360° shooting motor is not controlled until its type, pin, and stop method are confirmed. Commands set a nominal servo angle; the launch angle must be measured and calibrated after installation.

Hoops 발사 장치를 시험하기 위한 아두이노 스케치와 macOS BLE 터미널입니다. 현재 스케치는 **D9의 180° 기울기 서보만** 제어합니다. 별도의 360° 발사 모터는 종류, 핀, 정지 방법이 확인될 때까지 제어하지 않습니다. 명령은 명목상 서보 각도를 설정하며 실제 발사 각도는 설치 후 측정하고 보정해야 합니다.

## Current project state
## 현재 프로젝트 상태

- [Uno tilt control](hoops_bluetooth_angle/README.md): Send `C` first to center at 90°. Then `A` through `E` select 45°, 67°, 90°, 112°, and 135°. `A<degrees>` accepts 45–135°, `S` stops motion, and `?` shows status.
  [Uno 기울기 제어](hoops_bluetooth_angle/README.md): 먼저 `C`를 보내 90°로 중앙 정렬합니다. 이후 `A`부터 `E`까지 45°, 67°, 90°, 112°, 135°를 선택합니다. `A<degrees>`는 45~135°를 허용하고, `S`는 움직임을 멈추며, `?`는 상태를 표시합니다.
- [macOS BLE terminal and graphical control](ble_terminal/README.md): Connects to the CC2541 module through service FFE0 and characteristic FFE1.
  [macOS BLE 터미널 및 그래픽 제어](ble_terminal/README.md): 서비스 FFE0과 특성 FFE1을 통해 CC2541 모듈에 연결합니다.
- [Android app for Hoops and EV3](android_app/README.md): Drives the EV3 with W/A/S/D buttons and controls the tilt sketch through HC-05/HC-06, both from one phone at the same time.
  [Hoops·EV3 안드로이드 앱](android_app/README.md): 폰 하나로 EV3를 W/A/S/D 버튼으로 주행하고 HC-05/HC-06으로 기울기 스케치를 동시에 조종합니다.
- [EV3 PC remote](ev3_pc_remote/README.md): Drives a LEGO EV3 robot from Windows over Bluetooth with W/A/S/D and a number-key speed limit.
  [EV3 PC 조종기](ev3_pc_remote/README.md): Windows에서 블루투스로 LEGO EV3 로봇을 W/A/S/D로 조종하고 숫자키로 최고 속도를 제한합니다.
- Other sketch folders contain earlier diagnostics and sweep experiments.
  다른 스케치 폴더에는 이전 진단 코드와 반복 이동 시험 코드가 들어 있습니다.

The BLE connection is still a prototype. Disconnects have been observed during servo movement. If `?` responds with “send C first” after reconnecting, the Uno has restarted. The cause has not been confirmed; check the power supply, shared ground, and wiring. On connection loss, the sketch continues toward the last received target and holds that position.

BLE 연결은 아직 시제품 단계입니다. 서보가 움직이는 동안 연결이 끊어진 사례가 있습니다. 재연결 후 `?`의 응답이 “send C first”라면 Uno가 다시 시작된 것입니다. 원인은 아직 확인되지 않았으므로 전원, 공통 GND, 배선을 점검하세요. 연결이 끊겨도 스케치는 마지막으로 받은 목표 위치까지 이동한 뒤 그 위치를 유지합니다.

## Wiring
## 배선

![BLE wiring with a 1 kΩ / 2 kΩ voltage divider](docs/ble_wiring.svg)

[Open the wiring diagram at full size](docs/ble_wiring.svg).
[배선도를 크게 보기](docs/ble_wiring.svg).

| Connection<br>연결 | Pin or supply<br>핀 또는 전원 |
| --- | --- |
| 180° tilt servo signal<br>180° 기울기 서보 신호 | Uno D9 |
| Tilt servo power<br>기울기 서보 전원 | Separate regulated supply matching the servo rating; size it for the motor load<br>서보 정격에 맞는 별도의 안정적인 전원; 모터 부하에 맞는 전류 용량 |
| Tilt servo ground<br>기울기 서보 GND | Connect to Uno GND<br>Uno GND에 연결 |
| CC2541 TXD | Uno D10 |
| CC2541 RXD | Uno D11 through 1 kΩ; also connect RXD to GND through 2 kΩ<br>Uno D11에서 1kΩ을 거쳐 연결하고 RXD에서 GND로 2kΩ 연결 |
| CC2541 VCC/GND | Uno 5 V/GND, only if the ZS-040 carrier board accepts a 5 V input<br>ZS-040 기판이 5V 입력을 허용하는 경우에만 Uno 5V/GND에 연결 |

Do not power either motor from the Uno 5 V pin or connect a 9 V battery directly to a servo. After unplugging the laptop, the Uno still needs power, such as a USB power bank. Upload sketches to the Uno by USB; this BLE module does not replace USB uploading.

Uno의 5V 핀으로 어느 모터에도 전원을 공급하거나 9V 배터리를 서보에 직접 연결하지 마세요. 노트북을 분리한 뒤에도 Uno에는 USB 보조 배터리 같은 전원이 필요합니다. 스케치는 USB로 Uno에 업로드해야 하며, 이 BLE 모듈은 USB 업로드를 대신하지 않습니다.

## Start the BLE terminal
## BLE 터미널 시작

From the repository root:

저장소의 최상위 폴더에서 실행하세요.

```bash
python3 -m venv ble_terminal/.venv
ble_terminal/.venv/bin/python -m pip install -r ble_terminal/requirements.txt
ble_terminal/.venv/bin/python ble_terminal/ble_terminal.py
```

Select the Hoops module advertising `ffe0`. Send `C` first, then `A` through `E`. The linked guides explain all commands and Arduino uploading.

검색 목록에서 `ffe0`을 알리는 Hoops 모듈을 선택하세요. 먼저 `C`를 보내고 이후 `A`부터 `E`까지 사용하세요. 모든 명령과 아두이노 업로드 방법은 위의 연결된 안내문에 있습니다.
