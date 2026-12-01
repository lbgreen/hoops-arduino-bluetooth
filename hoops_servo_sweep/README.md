# Servo sweep test without Bluetooth
# 블루투스 없는 서보 반복 이동 시험

This sketch repeatedly sends Arduino Servo library control values from **80 to 100** to an **MG996R positional servo on D9**. With the 270° version, these values are **not necessarily actual 80° to 100° shaft angles**. Calibrate the permitted pulse range for the specific servo. Adjust the range and speed with `MIN_ANGLE`, `MAX_ANGLE`, and `STEP_DELAY_MS`.

이 스케치는 **D9의 MG996R 위치 제어 서보**에 Arduino Servo 라이브러리의 **80~100 제어값**을 반복해서 보냅니다. 270° 모델에서는 이 값이 **실제 축 각도 80°~100°를 뜻하지 않을 수 있습니다**. 사용 중인 서보의 허용 펄스 범위를 보정하세요. `MIN_ANGLE`, `MAX_ANGLE`, `STEP_DELAY_MS`로 범위와 속도를 조정할 수 있습니다.

**First test with the spring mechanism and load disconnected.** Connect the servo signal (orange/yellow) to D9, positive (red) to a separate regulated 5–6 V supply, and negative (brown/black) to the supply ground **and** Arduino GND. Do not power the servo from the Arduino 5 V pin. A 9 V battery must not be connected directly to the servo or used to power it through Arduino 5 V: direct voltage is too high, and the board often cannot supply enough current. Use a regulated 5–6 V supply with about 2–3 A capacity. The Bluetooth module can remain disconnected.

**먼저 스프링 기구와 부하를 분리한 상태로 시험하세요.** 서보 신호선(주황/노랑)은 D9, 양극(빨강)은 별도의 안정적인 5~6V 전원, 음극(갈색/검정)은 전원 GND **및** Arduino GND에 연결하세요. Arduino 5V 핀에서 서보에 전원을 공급하지 마세요. 9V 배터리를 서보에 직접 연결하거나 Arduino 5V를 통해 서보에 공급해서는 안 됩니다. 직접 연결하면 전압이 너무 높고, 보드를 거치면 전류가 부족할 수 있습니다. 약 2~3A 용량의 안정적인 5~6V 전원을 사용하세요. 이 시험에서는 블루투스 모듈을 분리해도 됩니다.

This historical sweep sketch starts moving automatically after power-up. If the servo still twitches uncontrollably, disconnect servo power and check the shared ground, supply current, connectors, and whether the servo is a continuous-rotation 360° model.

이전의 이 반복 이동 스케치는 전원을 켜면 자동으로 움직입니다. 서보가 계속 불규칙하게 떨리면 서보 전원을 분리하고 공통 GND, 전원 전류 용량, 커넥터, 360° 연속 회전 모델 여부를 확인하세요.
