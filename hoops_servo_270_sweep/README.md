# Repeating sweep for the TianKongRC MG996R (270°)
# TianKongRC MG996R(270°) 반복 이동 시험

After `r` is sent, the servo repeatedly moves between **600 and 2400 µs**. These values are 100 µs inside [TianKongRC's stated 500–2500 µs range](https://www.tiankongrc.com/sale-51878078-tiankongrc-mg995-mg996r-mg946-mg947-standard-servo-motor13-kg-torque.html). The Arduino cannot detect mechanical stops. Use these values only after the short center-position test succeeds with the correct power supply.

`r`을 보내면 서보가 **600~2400µs** 범위를 반복해서 이동합니다. 이 값은 [TianKongRC가 제시한 500~2500µs 범위](https://www.tiankongrc.com/sale-51878078-tiankongrc-mg995-mg996r-mg946-mg947-standard-servo-motor13-kg-torque.html)의 양 끝에서 100µs씩 여유를 둔 것입니다. 아두이노는 기계적 끝 위치를 감지할 수 없습니다. 올바른 전원으로 짧은 중앙 위치 시험에 성공한 뒤에만 이 값을 사용하세요.

- Connect the servo signal to Arduino D9.
  서보 신호선을 Arduino D9에 연결하세요.
- Supply the servo separately with regulated 5–6 V and at least 2 A.
  서보에는 별도의 안정적인 5~6V, 최소 2A 전원을 공급하세요.
- Connect servo GND to Arduino GND and power the Arduino by USB.
  서보 GND와 Arduino GND를 연결하고 Arduino에는 USB로 전원을 공급하세요.
- First test with the servo detached from the launcher and spring.
  먼저 서보를 발사 장치와 스프링에서 분리한 상태로 시험하세요.
- Open the USB serial monitor at **115200 baud**. `r` starts, `s` stops and disables the servo signal, and `?` shows status.
  USB 시리얼 모니터를 **115200보드**로 여세요. `r`은 시작, `s`는 정지 및 서보 신호 끄기, `?`는 상태 표시입니다.
- If the servo presses against a stop or becomes hot, disconnect the external servo power immediately.
  서보가 끝 위치를 계속 밀거나 뜨거워지면 외부 서보 전원을 즉시 분리하세요.

## Bluetooth Low Energy: CC2541 on a ZS-040 carrier
## 저전력 블루투스: ZS-040 기판의 CC2541

| Module pin<br>모듈 핀 | Arduino Uno |
| --- | --- |
| VCC | Arduino 5 V **only if the ZS-040 board accepts 5 V input**<br>ZS-040 기판이 5V 입력을 허용하는 경우에만 Arduino 5V에 연결 |
| GND | GND |
| TXD | D10 |
| RXD | D11 **through a voltage divider**<br>**전압 분배기를 거쳐** D11에 연결 |

Voltage divider: **D11 → 1 kΩ → RXD** and **RXD → 2 kΩ → GND**. Leave `STATE` and `EN/KEY` disconnected. The Arduino side of the Bluetooth UART runs at **9600 baud**. A `?` test through BLE service/characteristic **FFE0/FFE1** returned the Arduino reply `Ready; r=Start`.

전압 분배기: **D11 → 1kΩ → RXD** 및 **RXD → 2kΩ → GND**입니다. `STATE`와 `EN/KEY`는 연결하지 마세요. 블루투스 UART의 Arduino 쪽은 **9600보드**로 동작합니다. BLE 서비스/특성 **FFE0/FFE1**을 통한 `?` 시험에서 Arduino가 `Ready; r=Start`라고 응답했습니다.

After unplugging the laptop USB cable, the **Arduino still needs power**, for example from a USB power bank. Keep the servo on its separate regulated 5–6 V supply and connect both grounds. Do not power the servo from the Arduino 5 V pin.

노트북 USB 케이블을 분리한 뒤에도 **Arduino에는 전원이 필요합니다**. 예를 들어 USB 보조 배터리를 사용할 수 있습니다. 서보는 별도의 안정적인 5~6V 전원에 연결하고 두 GND를 공통으로 연결하세요. Arduino의 5V 핀으로 서보에 전원을 공급하지 마세요.

On macOS, this BLE module is **not used as a classic `/dev/cu.*` port**. Use the [BLE terminal client](../ble_terminal/README.md) from the VS Code terminal to send `r`, `s`, and `?` and display replies.

macOS에서 이 BLE 모듈은 **일반적인 `/dev/cu.*` 포트로 사용되지 않습니다**. VS Code 터미널에서 [BLE 터미널 클라이언트](../ble_terminal/README.md)를 사용해 `r`, `s`, `?`를 보내고 응답을 확인하세요.

**Upload new sketches by USB even with the D10/D11 BLE wiring.** The Uno bootloader uses the hardware serial interface and a reset during upload. The CC2541 exposes BLE GATT to the Mac, not the Uno USB serial port.

**D10/D11에 BLE를 연결한 상태에서도 새 스케치는 USB로 업로드하세요.** Uno 부트로더는 업로드 중 하드웨어 시리얼 인터페이스와 리셋을 사용합니다. CC2541은 Mac에 BLE GATT를 제공할 뿐 Uno의 USB 시리얼 포트를 제공하지 않습니다.

The sketch **does not start moving automatically** after an upload or reset. Adjust `MIN_PULSE_US` and `MAX_PULSE_US` at the top of the sketch only after checking the safe limits of your specific servo.

이 스케치는 업로드하거나 리셋한 뒤 **자동으로 움직이지 않습니다**. 사용 중인 서보의 안전한 범위를 확인한 뒤에만 스케치 상단의 `MIN_PULSE_US`와 `MAX_PULSE_US`를 조정하세요.

## VS Code terminal
## VS Code 터미널

Open the integrated terminal with **Ctrl+`** or **Terminal → New Terminal**. For USB diagnostics, replace `<PORT>` with the Arduino port shown by `arduino-cli board list`.

**Ctrl+`** 또는 **Terminal → New Terminal**로 통합 터미널을 여세요. USB 진단 시 `<PORT>`를 `arduino-cli board list`에 표시된 Arduino 포트로 바꾸세요.

```bash
arduino-cli board list
arduino-cli monitor -p <PORT> -c baudrate=115200
```

Close the USB monitor with **Ctrl+C** before uploading a new sketch:

새 스케치를 업로드하기 전에 **Ctrl+C**로 USB 모니터를 닫으세요.

```bash
arduino-cli compile --fqbn arduino:avr:uno hoops_servo_270_sweep
arduino-cli upload -p <PORT> --fqbn arduino:avr:uno hoops_servo_270_sweep
arduino-cli monitor -p <PORT> -c baudrate=115200
```

Then send `r` + Enter to start and `s` + Enter to stop. For wireless control, use the command in the BLE terminal guide.

이후 `r` + Enter로 시작하고 `s` + Enter로 멈추세요. 무선 제어에는 BLE 터미널 안내문의 명령을 사용하세요.
