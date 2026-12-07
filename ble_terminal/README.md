# BLE terminal for Hoops (macOS)
# Hoops용 BLE 터미널(macOS)

The ZS-040 board with a **CC2541** uses Bluetooth Low Energy. It normally does not create a classic `/dev/cu.HC-05` serial port. This Python script scans for BLE devices and connects to the UART service.

**CC2541**이 장착된 ZS-040 기판은 저전력 블루투스를 사용합니다. 일반적으로 기존 방식의 `/dev/cu.HC-05` 시리얼 포트를 만들지 않습니다. 이 Python 스크립트는 BLE 장치를 검색하고 UART 서비스에 연결합니다.

## Setup and start
## 설치 및 실행

From the `hoops` repository root in the VS Code terminal:

VS Code 터미널에서 `hoops` 저장소의 최상위 폴더로 이동해 실행하세요.

```bash
python3 -m venv ble_terminal/.venv
ble_terminal/.venv/bin/python -m pip install -r ble_terminal/requirements.txt
ble_terminal/.venv/bin/python ble_terminal/ble_terminal.py
```

Select the Hoops module advertising service `ffe0`. Alternatively, pass a macOS BLE identifier with `--address <UUID>`. Send `C` (90°) first, then `A` (45°), `B` (67°), `D` (112°), or `E` (135°). `A<degrees>` accepts 45–135°. `s` stops movement while holding position; `?` requests status. The older sweep sketch uses `r` to start and `s` to stop. `q` quits the terminal. Stop motion before quitting. No command is sent automatically.

검색 목록에서 서비스 `ffe0`을 알리는 Hoops 모듈을 선택하세요. 또는 `--address <UUID>`로 macOS BLE 식별자를 지정할 수 있습니다. 먼저 `C`(90°)를 보내고 이후 `A`(45°), `B`(67°), `D`(112°), `E`(135°)를 보내세요. `A<degrees>`로 45~135°의 임의 각도를 지정할 수도 있습니다. `s`는 현재 위치를 유지하면서 움직임을 멈추고, `?`는 상태를 요청합니다. 이전 반복 이동 스케치에서는 `r`이 시작, `s`가 정지입니다. `q`는 터미널을 종료합니다. 종료 전에 움직임을 멈추세요. 명령은 자동으로 전송되지 않습니다.

The BLE UART service `FFE0` and characteristic `FFE1` were observed with this module, and a `?` request returned an Arduino reply. The client joins reply fragments from multiple BLE packets and hides empty notifications.

이 모듈에서 BLE UART 서비스 `FFE0`과 특성 `FFE1`이 확인되었고, `?` 요청에 아두이노 응답이 돌아왔습니다. 클라이언트는 여러 BLE 패킷으로 나뉜 응답을 합치고 빈 알림은 숨깁니다.

## Reconnection and power
## 재연결과 전원

If BLE disconnects, the client scans again after the next input and reconnects. It **does not resend the interrupted command automatically**, so the servo does not move unexpectedly. Send `?` after reconnecting. If the Arduino says “send C first,” it has restarted and must be centered again with `C`.

BLE 연결이 끊어지면 다음 입력 후 클라이언트가 다시 검색하고 연결합니다. 서보가 예상치 않게 움직이지 않도록 **중단된 명령을 자동 재전송하지 않습니다**. 재연결 후 `?`를 보내세요. 아두이노가 “send C first”라고 응답하면 다시 시작된 것이므로 `C`로 다시 중앙 정렬해야 합니다.

On first use, macOS may ask whether VS Code or Python can access Bluetooth. Allow access in **System Settings → Privacy & Security → Bluetooth**. If the module is found but does not offer characteristic `FFE1`, the script lists its channels and asks which send and receive channels to use.

처음 사용할 때 macOS가 VS Code 또는 Python의 블루투스 접근 권한을 요청할 수 있습니다. **시스템 설정 → 개인정보 보호 및 보안 → Bluetooth**에서 허용하세요. 모듈이 검색되지만 특성 `FFE1`이 없다면 스크립트가 채널 목록을 보여 주고 송신 및 수신 채널을 선택하도록 요청합니다.

After unplugging the laptop, the Uno still needs power, such as a USB power bank. The tilt servo still needs a separate regulated supply matching its rating; connect all grounds. With the current angle sketch, the tilt servo continues toward the last received target after a disconnect and holds there. An older sweep sketch continues until stopped or reset.

노트북을 분리한 뒤에도 Uno에는 USB 보조 배터리 등의 전원이 필요합니다. 기울기 서보에는 정격에 맞는 별도의 안정적인 전원이 필요하며 모든 GND를 연결해야 합니다. 현재 각도 제어 스케치에서는 연결이 끊겨도 기울기 서보가 마지막 목표 위치로 계속 이동한 뒤 그 위치를 유지합니다. 이전 반복 이동 스케치는 정지하거나 리셋할 때까지 계속 작동합니다.
