# Smart Shopping Cart

A prototype cart that follows a Bluetooth beacon. An ESP32-C3 estimates how far away the beacon is from its signal strength, and an Arduino Uno drives the motors.

> 智能购物车原型：ESP32-C3 通过蓝牙信号强度判断与蓝牙信标的距离，Arduino Uno 控制电机。目前两部分已分别测试通过，下一步是把它们连起来。

**Status:** in progress. Distance sensing and motor control each work on the bench. They are not yet connected into a following cart.

## How it works

```mermaid
flowchart LR
  B[BLE beacon] -.->|signal strength| E
  subgraph E[ESP32-C3]
    direction TB
    S[Scan, keep strongest<br/>matching beacon] --> F[Smooth the reading] --> Z[Zone: too close /<br/>good / too far]
  end
  E -->|"UART: F B L R S"| A[Arduino Uno]
  A --> D[L293D driver] --> M[2 TT motors]
```

Turning the zones into motor commands is the next step. For now the ESP32 sends a fixed test sequence.

## What works so far

| Part | Firmware | Result |
| --- | --- | --- |
| Beacon scan | [`ble_scanner`](firmware/ble_scanner/ble_scanner.ino) | Finds the strongest device advertising the target service UUID in each 3-second scan |
| Distance zones | [`ble_rssi_filter`](firmware/ble_rssi_filter/ble_rssi_filter.ino) | Smooths the signal and sorts it into three distance zones |
| Motor driver | [`Motor_test`](firmware/Motor_test/Motor_test.ino) | Drives two motors through an L293D |
| Command link | [`esp32_command_sender_tx0`](firmware/esp32_command_sender_tx0/esp32_command_sender_tx0.ino), [`arduino_motor_receiver`](firmware/arduino_motor_receiver/arduino_motor_receiver.ino) | ESP32 sends movement commands and the Arduino carries them out |

## What testing showed

- **Raw signal strength is too noisy to steer by.** It swung from −39 to −76 dBm within one test. An exponential filter (α = 0.2) turned a 25 dB jump into about 4 dB.
- **Zones are more honest than distances.** Bodies, orientation and reflections all shift the signal, so the cart uses three zones instead of a distance in centimetres.
- **The motors hummed but would not turn** until the Arduino, driver and battery shared a common ground.
- **The serial link picked up stray characters.** The receiver now ignores anything that is not one of the five commands.

Setup, serial output and next steps for each test are in the [test log](docs/Test_LOG.md).

## Try it

Open a sketch from [`firmware/`](firmware) in the Arduino IDE and upload it to the matching board.

| Sketch | Board | Serial Monitor |
| --- | --- | --- |
| `ble_scanner`, `ble_rssi_filter` | ESP32-C3 | 115200 baud |
| `esp32_command_sender_tx0` | ESP32-C3 | — (TX0 carries the commands, 9600 baud) |
| `arduino_motor_receiver`, `Motor_test` | Arduino Uno | 9600 baud |

The two Arduino sketches use different pins for the second motor, so check the pin list at the top of each before wiring. For the command link, connect ESP32 TX0 to Arduino D2 and join the grounds. The beacon's service UUID is set by `targetUUID` at the top of each BLE sketch.

## Next steps

- [ ] Send motor commands from the distance zones
- [ ] Add a wiring diagram and prototype photos
- [ ] Explore item detection and cart status sensors

## Author

Richard Lianyi Chen · [MIT License](LICENSE)
