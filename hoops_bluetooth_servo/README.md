# Hoops: control an MG996R over Bluetooth Classic
# Hoops: Bluetooth Classic으로 MG996R 제어

**Historical prototype:** This sketch targets an HC-05/HC-06 Bluetooth Classic module. The current Hoops board uses a **CC2541 BLE** chip, so use the [current angle sketch](../hoops_bluetooth_angle/README.md) and the [macOS BLE terminal](../ble_terminal/README.md) for that hardware. The marking “ZS-040” alone does not identify the radio chip.

**이전 시제품:** 이 스케치는 HC-05/HC-06 Bluetooth Classic 모듈용입니다. 현재 Hoops 기판에는 **CC2541 BLE** 칩이 있으므로 해당 하드웨어에서는 [현재 각도 제어 스케치](../hoops_bluetooth_angle/README.md)와 [macOS BLE 터미널](../ble_terminal/README.md)을 사용하세요. “ZS-040” 표기만으로 무선 칩 종류를 식별할 수는 없습니다.

The sketch `hoops_bluetooth_servo.ino` is for a **5 V Arduino Uno or Nano** and an **HC-05/HC-06 on a ZS-040 carrier board**. Check the marking on the small radio module and the carrier board's input rating before wiring it.

`hoops_bluetooth_servo.ino` 스케치는 **5V Arduino Uno 또는 Nano**와 **ZS-040 기판에 장착된 HC-05/HC-06**용입니다. 배선 전에 작은 무선 모듈의 표기와 기판의 입력 전압 허용 범위를 확인하세요.

**For the 270° servo:** Values in this older sketch are Arduino Servo library control values on a 0–180 scale, **not calibrated 270° shaft angles**. Use it only after verifying the power supply and calibrating the specific servo.

**270° 서보 주의:** 이 이전 스케치의 값은 Arduino Servo 라이브러리의 0~180 제어값이며 **보정된 270° 축 각도가 아닙니다**. 전원을 확인하고 해당 서보를 보정한 뒤에만 사용하세요.

## Wiring
## 배선

| Part<br>부품 | Pin<br>핀 | Connect to<br>연결 대상 |
| --- | --- | --- |
| Bluetooth ZS-040 | VCC | Arduino **5 V**, only if the carrier accepts 3.6–6 V input<br>기판이 3.6~6V 입력을 허용하는 경우에만 Arduino **5V** |
| Bluetooth ZS-040 | GND | Arduino **GND** |
| Bluetooth ZS-040 | TXD | Arduino **D10** (SoftwareSerial RX) |
| Bluetooth ZS-040 | RXD | Arduino **D11** (SoftwareSerial TX) **through a voltage divider**<br>**전압 분배기를 거쳐** Arduino **D11** |
| MG996R | Signal, orange/yellow<br>신호, 주황/노랑 | Arduino **D9** |
| MG996R | Positive, red<br>양극, 빨강 | **+5 to +6 V from a separate regulated supply**<br>**별도의 안정적인 +5~+6V 전원** |
| MG996R | Negative, brown/black<br>음극, 갈색/검정 | External supply ground **and** Arduino GND<br>외부 전원 GND **및** Arduino GND |

Divider for Bluetooth RXD: **D11 → 1 kΩ → junction → RXD**, and **junction → 2 kΩ → GND**. This reduces the 5 V D11 signal to about 3.3 V. Bluetooth TXD connects directly to D10. Leave `STATE` and `EN/KEY` disconnected.

블루투스 RXD용 분배기: **D11 → 1kΩ → 접점 → RXD**, 그리고 **접점 → 2kΩ → GND**입니다. 이렇게 하면 D11의 5V 신호가 약 3.3V로 낮아집니다. 블루투스 TXD는 D10에 직접 연결합니다. `STATE`와 `EN/KEY`는 연결하지 마세요.

The MG996R is a **positional servo, not a stepper motor**, so it does not need a stepper driver. Its control signal comes from D9. **Do not power the servo from an Arduino 5 V or digital pin.** Use a regulated 5–6 V supply with about **2–3 A capacity** for one servo, and connect the grounds. Connect the external supply to the servo power wires, not Arduino `VIN`. **Never connect a 9 V battery directly to the servo wires**; it exceeds the MG996R's rated voltage and may damage it.

MG996R은 **스테퍼 모터가 아니라 위치 제어 서보**이므로 스테퍼 드라이버가 필요하지 않습니다. 제어 신호는 D9에서 받습니다. **Arduino의 5V 핀이나 디지털 핀에서 서보에 전원을 공급하지 마세요.** 서보 하나에는 약 **2~3A 용량**의 안정적인 5~6V 전원을 사용하고 GND를 공통으로 연결하세요. 외부 전원은 Arduino `VIN`이 아니라 서보 전원선에 연결합니다. **9V 배터리를 서보 선에 직접 연결하지 마세요.** MG996R의 정격 전압을 넘어 손상될 수 있습니다.

## Use
## 사용 방법

1. For the first test, disconnect the servo from the spring mechanism and load.
   첫 시험에서는 서보를 스프링 기구와 부하에서 분리하세요.
2. Select Uno or Nano in the Arduino editor and upload the sketch.
   Arduino 편집기에서 Uno 또는 Nano를 선택하고 스케치를 업로드하세요.
3. Pair the HC-05/HC-06 with a Bluetooth serial terminal. The sketch uses **9600 baud** in data mode. Or open the USB serial monitor at **115200 baud**.
   HC-05/HC-06을 블루투스 시리얼 터미널과 페어링하세요. 스케치는 데이터 모드에서 **9600보드**를 사용합니다. 또는 USB 시리얼 모니터를 **115200보드**로 여세요.
4. Send a number followed by Enter, such as `90` or `60`. Replies include `OK: 90` or `ERR: angle 30-120`.
   `90` 또는 `60`처럼 숫자를 입력하고 Enter를 누르세요. `OK: 90` 또는 `ERR: angle 30-120` 같은 응답이 나옵니다.

No servo signal is sent at startup; the first valid command enables it. The preset **30–120 control values** are not actual degree measurements for the 270° servo. Calibrate its pulse range with proper power and with the spring disconnected. `MIN_ANGLE` and `MAX_ANGLE` currently limit only the Arduino control values.

시작할 때 서보 신호는 출력되지 않으며 첫 유효한 명령이 서보 신호를 켭니다. 미리 설정된 **30~120 제어값**은 270° 서보의 실제 각도 측정값이 아닙니다. 올바른 전원을 사용하고 스프링을 분리한 상태에서 펄스 범위를 보정하세요. 현재 `MIN_ANGLE`과 `MAX_ANGLE`은 Arduino 제어값만 제한합니다.

If Bluetooth pairing fails, check that the ZS-040 actually carries an HC-05/HC-06 and that its data baud rate is 9600. AT configuration mode may use a different baud rate. HC-05/HC-06 use Bluetooth Classic Serial; an iPhone normally needs a compatible BLE module instead.

블루투스 페어링에 실패하면 ZS-040에 실제로 HC-05/HC-06이 장착되어 있는지, 데이터 모드 속도가 9600보드인지 확인하세요. AT 설정 모드에서는 다른 속도를 사용할 수 있습니다. HC-05/HC-06은 Bluetooth Classic Serial을 사용하므로 iPhone에는 일반적으로 호환되는 BLE 모듈이 필요합니다.

## Datasheets and guides
## 데이터시트와 안내 자료

- [TowerPro MG996R: voltage, current, and rotation](https://towerpro.com.tw/product/mg996r/)
  [TowerPro MG996R: 전압, 전류, 회전](https://towerpro.com.tw/product/mg996r/)
- [Arduino: powering servos externally](https://docs.arduino.cc/learn/electronics/servo-motors/)
  [Arduino: 서보에 외부 전원 공급하기](https://docs.arduino.cc/learn/electronics/servo-motors/)
- [Arduino Servo library: `write()` and `writeMicroseconds()`](https://github.com/arduino-libraries/Servo/blob/master/docs/api.md)
  [Arduino Servo 라이브러리: `write()`와 `writeMicroseconds()`](https://github.com/arduino-libraries/Servo/blob/master/docs/api.md)
- [ZS-040/HC-05 wiring details from a module vendor](https://protosupplies.com/product/hc-05-zs-040-bluetooth-module/)
  [모듈 판매자의 ZS-040/HC-05 배선 정보](https://protosupplies.com/product/hc-05-zs-040-bluetooth-module/)
