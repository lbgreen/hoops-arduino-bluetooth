# Android app for Hoops and EV3
# Hoops·EV3 안드로이드 앱

`HoopsControl.apk` controls two robots from one Android phone at the same time over Bluetooth Classic:

- **LEGO EV3** (stock firmware, no program on the brick): hold W/A/S/D buttons to drive, with a top-speed slider. Same direct commands as [`ev3_pc_remote`](../ev3_pc_remote/README.md).
- **Hoops**: the unchanged [tilt sketch](../hoops_bluetooth_angle/README.md) through an **HC-05 or HC-06** module.

Chrome's Web Bluetooth supports BLE only, so these Bluetooth Classic devices need a native app. The app only sends commands; it cannot change the Arduino code. Not yet tested on a phone.

`HoopsControl.apk`는 안드로이드 폰 하나로 두 로봇을 일반 블루투스로 동시에 조종합니다.

- **LEGO EV3**(기본 펌웨어, EV3 쪽 프로그램 없음): W/A/S/D 버튼을 누르고 있는 동안 주행하며, 최고 속도를 슬라이더로 제한합니다. [`ev3_pc_remote`](../ev3_pc_remote/README.md)와 같은 직접 명령을 씁니다.
- **Hoops**: 수정하지 않은 [기울기 스케치](../hoops_bluetooth_angle/README.md)를 **HC-05 또는 HC-06** 모듈로 조종합니다.

크롬의 웹 블루투스는 BLE만 지원하므로 일반 블루투스 기기에는 전용 앱이 필요합니다. 앱은 명령만 보내며 아두이노 코드를 바꿀 수 없습니다. 아직 실제 폰에서 시험하지 않았습니다.

Step-by-step guide for the competition (Korean): [USER_GUIDE_ko.md](USER_GUIDE_ko.md)

대회용 단계별 사용 설명서: [USER_GUIDE_ko.md](USER_GUIDE_ko.md)

## Wiring for Hoops
## Hoops 배선

| HC-05 / HC-06 | Uno |
| --- | --- |
| VCC / GND | 5 V / GND |
| TXD | D10 |
| RXD | D11 through 1 kΩ; also RXD to GND through 2 kΩ<br>D11에서 1kΩ을 거쳐 연결하고 RXD에서 GND로 2kΩ 연결 |

Keep the module on D10/D11. On D0/D1 an HC module can be used to upload sketches wirelessly. The sketch talks to the module at 9600 baud, the default data rate of both modules.

모듈은 D10/D11에 연결하세요. D0/D1에 연결하면 HC 모듈로 스케치를 무선 업로드할 수 있게 됩니다. 스케치는 두 모듈의 기본 데이터 속도인 9600보드로 통신합니다.

## Install and pair
## 설치와 페어링

1. Copy `HoopsControl.apk` to the phone and open it. Allow installing from this source when asked. Version 2.0 installs over 1.0.
   `HoopsControl.apk`를 폰으로 옮겨 열고, 물어보면 이 출처의 설치를 허용합니다. 2.0은 1.0 위에 업데이트로 설치됩니다.
2. On the EV3: Settings → Bluetooth → check **Visibility** and **Bluetooth**, uncheck **iPhone/iPad/iPod**. Disconnect any PC.
   EV3: 설정 → Bluetooth → **Visibility**, **Bluetooth** 체크, **iPhone/iPad/iPod** 체크 해제. PC 연결은 끊습니다.
3. Pair the EV3 and the HC module in the phone's Bluetooth settings. EV3 passkey `1234` (confirm on the brick); HC PIN `1234` (`0000` on some HC-05).
   폰 블루투스 설정에서 EV3와 HC 모듈을 페어링합니다. EV3는 `1234`(EV3에서 확인), HC는 `1234`(일부 HC-05는 `0000`).
4. In the app, press **EV3 연결** and **Hoops (HC-05/06) 연결** and pick each device. Allow the Nearby devices permission the first time.
   앱에서 **EV3 연결**과 **Hoops (HC-05/06) 연결**을 눌러 각각 고릅니다. 처음 한 번은 근처 기기 권한을 허용합니다.

## EV3 driving
## EV3 주행

| Control<br>화면 | Action<br>동작 |
| --- | --- |
| ▲ W / ▼ S | Forward / back while held<br>누르는 동안 전진 / 후진 |
| ◀ A / ▶ D | Spin left / right; with W or S, turn while driving<br>제자리 회전, W나 S와 같이 누르면 달리면서 회전 |
| 최고 속도 slider | Top speed 10–100 % (default 40 %), speed-controlled<br>최고 속도 10~100%(기본 40%), 속도 제어 |
| 왼쪽 / 오른쪽 모터 | Motor ports, default A (left) and D (right)<br>모터 포트, 기본 왼쪽 A, 오른쪽 D |
| 앞뒤 반대 | Reverse both wheels if W drives backward<br>W를 눌렀는데 뒤로 가면 체크 |
| 삑 | Beep to check the link<br>연결 확인용 소리 |

Releasing the buttons or leaving the app stops the motors. If the Bluetooth link drops while driving, the EV3 keeps its last speed, so stop it by hand.

버튼에서 손을 떼거나 앱 화면을 벗어나면 모터가 멈춥니다. 주행 중 블루투스 연결이 끊기면 EV3는 마지막 속도로 계속 돌므로 손으로 멈추세요.

## Hoops tilt
## Hoops 기울기

On connect the app sends only `?`; no motor moves. Press **C 가운데 (90°)** first.

연결되면 `?`만 보내며 모터는 움직이지 않습니다. 먼저 **C 가운데 (90°)**를 누르세요.

| Control<br>화면 | Command<br>명령 |
| --- | --- |
| C | `C` (90°) |
| A / B / D / E | 45° / 67° / 112° / 135° |
| Slider, sent on release<br>슬라이더, 손을 떼면 전송 | `A45` – `A135` |
| −5° −1° +1° +5° | `A<degrees>` from the current target<br>현재 목표에서 조금씩 |
| S | `S` stop and hold<br>정지 후 위치 유지 |
| ? | `?` status<br>상태 |

Replies from both devices appear in the log at the bottom.

두 기기의 응답은 화면 아래 기록에 표시됩니다.

## Build
## 빌드

`build.sh` builds the APK without Gradle using Android build-tools 34, the platform 34 `android.jar`, D8 from `r8.jar` 8.13 or later (D8 8.2 in build-tools 34 fails on this code) and a JDK. It creates a local `debug.keystore` the first time. That key is not in the repository, so an APK built elsewhere has a different signature: uninstall the old app before installing it.

`build.sh`는 Gradle 없이 Android build-tools 34, platform 34의 `android.jar`, `r8.jar` 8.13 이상의 D8(build-tools 34에 든 D8 8.2는 이 코드에서 실패함), JDK로 APK를 만듭니다. 처음 실행하면 로컬 `debug.keystore`를 만듭니다. 이 키는 저장소에 없으므로 다른 곳에서 빌드한 APK는 서명이 달라 기존 앱을 지운 뒤 설치해야 합니다.
