# 🚨 Emergency Vehicle Priority System
<img width="1112" height="605" alt="Ekran görüntüsü 2026-07-12 023213" src="https://github.com/user-attachments/assets/c567ed60-1ecc-40fb-9c7e-214dda510a32" />
<img width="636" height="847" alt="Ekran görüntüsü 2026-07-12 024516" src="https://github.com/user-attachments/assets/348083b0-854a-4b23-b28f-b001c2581413" />
<img width="633" height="836" alt="Ekran görüntüsü 2026-07-12 024457" src="https://github.com/user-attachments/assets/54d1e147-0b27-437e-83de-630ca62e842e" />

An Arduino-based system that gives emergency vehicles (ambulance, police, or fire truck) automatic priority at road intersections. When a vehicle arms its emergency broadcast, connected intersections switch their traffic lights in its favor, a servo barrier opens to clear the lane, and a countdown display shows how long priority will last. A separate, standalone rover demonstrates basic ultrasonic obstacle avoidance and is not part of the networked system.

All networked devices communicate wirelessly over an **NRF24L01** 2.4 GHz radio link, using a shared fixed-pipe address and packet format.

## How it works

1. An emergency vehicle is fitted with the **vehicle transmitter** unit. The driver selects a vehicle type (ambulance / police / fire truck) and arms the broadcast — either with a physical button, a Bluetooth command, or automatically once GPS detects the vehicle moving.
2. While armed, the transmitter sends a small radio packet (position + status code) every 500 ms.
3. The **intersection controller** listens for this packet. As long as packets keep arriving, it holds a fixed priority light pattern for the emergency lane and opens its barrier; it also has its own ultrasonic sensor to detect whether the emergency lane is currently occupied. If packets stop arriving for more than 3 seconds, it assumes the link is lost and reverts to a normal two-way traffic light cycle.
4. A **barrier controller** at a second checkpoint reacts the same way: it opens its servo barrier and runs a 15-second visual countdown on two seven-segment displays while an emergency broadcast is active.
5. Cancelling the broadcast (button, Bluetooth `N`, or returning to the mode menu) sends an explicit "cancel" packet so downstream devices return to normal operation immediately, without waiting for the timeout.

## Devices

| Folder | Role | Board (assumed) |
|---|---|---|
| [`vehicle_transmitter/`](vehicle_transmitter) | Mounted in the emergency vehicle. Reads GPS position (or a manual/Bluetooth fallback), lets the driver pick a vehicle type and arm the broadcast via a physical button, drives an OLED status screen and a siren, and transmits its status over radio. | Arduino Mega 2560 |
| [`intersection_controller/`](intersection_controller) | Sits at the intersection. Runs a normal two-way traffic light cycle and switches to a fixed priority pattern plus opens a barrier when it receives an emergency broadcast. Reports status (including emergency-lane occupancy) on a 16x2 LCD. | Arduino Mega 2560 |
| [`barrier_controller/`](barrier_controller) | A second barrier checkpoint. Opens a servo barrier and runs a 15-second countdown on two TM1637 seven-segment displays while an emergency broadcast is active. | Arduino Mega 2560 |
| [`obstacle_avoidance_robot/`](obstacle_avoidance_robot) | Standalone rover: drives forward and steers around obstacles using a front-facing ultrasonic sensor. Not networked with the rest of the system. | Arduino Uno |

Each folder is an independent [PlatformIO](https://platformio.org/) project with its own `platformio.ini` and dependencies, so devices can be built and flashed one at a time.

## Getting started

Requires [PlatformIO](https://platformio.org/install) (CLI or the VS Code extension).

```bash
cd <device_folder>          # e.g. vehicle_transmitter
pio run                     # build
pio run -t upload           # build and flash
pio device monitor          # view serial output (9600 baud)
```

If your hardware differs from the assumed board (see the table above), update the `board` entry in that project's `platformio.ini` before building. Library dependencies are declared in `platformio.ini` and are fetched automatically by PlatformIO on first build.

## Hardware overview

### Vehicle transmitter (`vehicle_transmitter/`)
- **MCU:** Arduino Mega 2560 (uses `Serial1`/`Serial2`/`Serial3` for peripherals)
- **NRF24L01:** CE → D49, CSN → D53 (SPI on hardware pins)
- **Siren/buzzer:** D11
- **Mode button:** D5 (active LOW, internal pull-up)
- **GPS module:** `Serial3` (RX3/TX3), parsed with TinyGPS++
- **Bluetooth (HC-06):** `Serial2` (RX2/TX2), used for manual override/backup control
- **OLED display:** I²C, driven with U8g2

### Intersection controller (`intersection_controller/`)
- **NRF24L01:** CE → D49, CSN → D53
- **Traffic lights, approach 1 (K1):** Red D2, Yellow D3, Green D9
- **Traffic lights, approach 2 (K2):** Red D4, Yellow D6, Green D10
- **Barrier servo:** D11 (0° open / 90° closed)
- **HC-SR04 lane sensor:** Trig D7, Echo D8 (occupancy threshold 20 cm)
- **16x2 I²C LCD** for status output
- Normal-cycle timings: 5 s green, 2 s yellow, 1 s transition (configurable in `config.h`)

### Barrier controller (`barrier_controller/`)
- **NRF24L01:** CE → D49, CSN → D53
- **Barrier servo:** D11 (0° open / 90° closed)
- **TM1637 countdown displays:** K1 → CLK D12 / DIO D13, K2 → CLK D14 / DIO D15
- 15-second countdown, restarted for as long as the emergency broadcast stays active

### Obstacle avoidance robot (`obstacle_avoidance_robot/`)
- **MCU:** Arduino Uno
- **Motor driver (L298N-style):** ENA D5, IN1 D7, IN2 D8, IN3 D9, IN4 D10, ENB D6
- **HC-SR04 ultrasonic sensor:** Trig D3, Echo D4
- Stops/turns when an obstacle is closer than 30 cm; not connected to the radio network

## Radio protocol

All radio-connected devices share the same fixed pipe address (`"00001"`) and the same packed struct as the payload:

```cpp
struct __attribute__((packed)) RadioPacket {
  float latitude;
  float longitude;
  char  status;
};
```

| `status` | Meaning |
|---|---|
| `'A'` | Ambulance active |
| `'P'` | Police active |
| `'I'` | Fire truck active |
| `'X'` | Cancel / return to normal |

Radio settings on every node: `RF24_250KBPS`, `RF24_PA_LOW`, auto-ack disabled, payload size fixed to `sizeof(RadioPacket)`. The struct is intentionally duplicated (not shared via a library) across each project so every device can be built and flashed independently — keep it in sync across all four `radio_packet.h` files if you change it.

The transmitter fires a packet every 500 ms while armed and does **not** wait for an acknowledgement (fire-and-forget). Receivers treat a missing packet stream (no update for `EMERGENCY_TIMEOUT_MS`, 3 s) as a lost link and fall back to normal mode automatically, so a vehicle driving out of range fails safe.

## Vehicle transmitter controls

- **Physical button** (4-step cycle): 1st press selects ambulance, 2nd selects police, 3rd arms the broadcast, 4th cancels and returns to idle.
- **Bluetooth (`Serial2`) commands** (manual override/backup):
  - `A` / `P` / `I` — select ambulance / police / fire truck
  - `M` — arm the broadcast
  - `S` — force the emergency state
  - `N` — cancel and return to idle (sends a cancel packet immediately)
  - `R` — return to the GPS/manual mode selection menu (also sends a cancel packet first)
- **Autonomous trigger:** in GPS mode, if the vehicle's GPS speed exceeds 2 km/h while idle, the broadcast is armed automatically. In manual mode (no GPS fix), a fixed fallback position (`MANUAL_MODE_LATITUDE` / `MANUAL_MODE_LONGITUDE`) is transmitted instead.

## Project structure

```
.
├── vehicle_transmitter/       # In-vehicle unit: GPS/BT input, OLED + siren, radio TX
├── intersection_controller/   # Traffic lights + barrier + LCD, radio RX
├── barrier_controller/        # Second barrier checkpoint + countdown displays, radio RX
└── obstacle_avoidance_robot/  # Standalone ultrasonic obstacle-avoidance rover
```

Each device folder follows the standard PlatformIO layout (`src/`, `include/`, `platformio.ini`), with logic split into small, single-purpose modules (radio communication, display, sensors, motor/servo control, etc.) rather than one large sketch.

## Tech stack

- **Framework:** Arduino (via PlatformIO)
- **Radio:** [RF24](https://github.com/nRF24/RF24) library over NRF24L01+
- **Displays:** U8g2 (OLED), LiquidCrystal_I2C (16x2 LCD), TM1637Display (7-segment)
- **GPS parsing:** TinyGPS++
- **Actuation:** Servo library (barriers), L298N-style motor driver (rover)

## License

MIT — see [LICENSE](LICENSE).
