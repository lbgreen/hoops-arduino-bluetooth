# Android app for HC-05 / HC-06
# HC-05 / HC-06용 안드로이드 앱

`HoopsControl.apk` controls the unchanged [tilt sketch](../hoops_bluetooth_angle/README.md) from an Android phone through an **HC-05 or HC-06** Bluetooth Classic module. Chrome's Web Bluetooth supports BLE only, so these modules need a native app. The app only sends the sketch's commands; it cannot change the Arduino code. Not yet tested on a phone.

`HoopsControl.apk`는 수정하지 않은 [기울기 스케치](../hoops_bluetooth_angle/README.md)를 안드로이드 폰에서 **HC-05 또는 HC-06** 일반 블루투스 모듈로 조종합니다. 크롬의 웹 블루투스는 BLE만 지원하므로 이 모듈에는 전용 앱이 필요합니다. 앱은 스케치의 명령만 보내며 아두이노 코드를 바꿀 수 없습니다. 아직 실제 폰에서 시험하지 않았습니다.

## Wiring
## 배선

| HC-05 / HC-06 | Uno |
| --- | --- |
| VCC / GND | 5 V / GND |
| TXD | D10 |
| RXD | D11 through 1 kΩ; also RXD to GND through 2 kΩ<br>D11에서 1kΩ을 거쳐 연결하고 RXD에서 GND로 2kΩ 연결 |

Keep the module on D10/D11. On D0/D1 an HC module can be used to upload sketches wirelessly. The sketch talks to the module at 9600 baud, the default data rate of both modules.

모듈은 D10/D11에 연결하세요. D0/D1에 연결하면 HC 모듈로 스케치를 무선 업로드할 수 있게 됩니다. 스케치는 두 모듈의 기본 데이터 속도인 9600보드로 통신합니다.

## Install and use
## 설치 및 사용

1. Copy `HoopsControl.apk` to the phone and open it. Allow installing from this source when asked.
   `HoopsControl.apk`를 폰으로 옮겨 열고, 물어보면 이 출처의 설치를 허용합니다.
2. Pair the module in the phone's Bluetooth settings. The PIN is usually `1234` (`0000` on some HC-05).
   폰 블루투스 설정에서 모듈을 페어링합니다. PIN은 보통 `1234`이고 일부 HC-05는 `0000`입니다.
3. In the app, press **기기 선택 / 연결** and choose the module. Allow the Nearby devices permission the first time. On connect the app sends only `?`; no motor moves.
   앱에서 **기기 선택 / 연결**을 누르고 모듈을 고릅니다. 처음 한 번은 근처 기기 권한을 허용합니다. 연결되면 `?`만 보내며 모터는 움직이지 않습니다.
4. Press **C 가운데 (90°)** first, then use the presets, slider or step buttons.
   먼저 **C 가운데 (90°)**를 누른 뒤 미리 정한 각도, 슬라이더, 단계 버튼을 사용합니다.

| Control<br>화면 | Command<br>명령 |
| --- | --- |
| C | `C` (90°) |
| A / B / D / E | 45° / 67° / 112° / 135° |
| Slider, sent on release<br>슬라이더, 손을 떼면 전송 | `A45` – `A135` |
| −5° −1° +1° +5° | `A<degrees>` from the current target<br>현재 목표에서 조금씩 |
| S | `S` stop and hold<br>정지 후 위치 유지 |
| ? | `?` status<br>상태 |

Replies from the Arduino appear at the bottom of the screen.

아두이노 응답은 화면 아래에 표시됩니다.

## Build
## 빌드

`build.sh` builds the APK without Gradle using Android build-tools 34, the platform 34 `android.jar`, D8 from `r8.jar` 8.13 or later (D8 8.2 in build-tools 34 fails on this code) and a JDK. It creates a local `debug.keystore` the first time. That key is not in the repository, so an APK built elsewhere has a different signature: uninstall the old app before installing it.

`build.sh`는 Gradle 없이 Android build-tools 34, platform 34의 `android.jar`, `r8.jar` 8.13 이상의 D8(build-tools 34에 든 D8 8.2는 이 코드에서 실패함), JDK로 APK를 만듭니다. 처음 실행하면 로컬 `debug.keystore`를 만듭니다. 이 키는 저장소에 없으므로 다른 곳에서 빌드한 APK는 서명이 달라 기존 앱을 지운 뒤 설치해야 합니다.
