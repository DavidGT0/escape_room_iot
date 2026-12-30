# Escape Room IoT

An escape room built on two ESP8266 boards. Players solve four physical puzzles in sequence. Each solved puzzle reveals one more digit of a 4-digit code, and entering the full code on a phone unlocks the door.

| Puzzle controller | Lock controller |
|:---:|:---:|
| <img src="images/puzzle-controller.webp" alt="Puzzle controller board wired to the temperature, light and distance sensors, a fan, four buttons and four LEDs" width="400"> | <img src="images/lock-controller.webp" alt="Lock controller board wired to a 4-digit display, a relay and an electric door lock" width="400"> |

## How it works

```mermaid
flowchart LR
    S[Sensors, buttons and LEDs] --> P[Puzzle controller<br/>ESP8266, Wi-Fi client]
    P -- "GET /puzzleSolved" --> L[Lock controller<br/>ESP8266, access point + web server]
    L --> D[4-digit display]
    L --> K[Door lock]
    U[Player's phone] -- "enters the code" --> L
```

- **Lock controller**: creates the `EscapeRoom` Wi-Fi network, serves the code entry page, shows the digits found so far and drives the door lock.
- **Puzzle controller**: joins that network, runs the puzzles as a state machine and notifies the lock controller each time one is solved.

The boards communicate directly, so no router or internet connection is needed.

## The puzzles

| # | Puzzle | Hardware | Solved when |
|---|--------|----------|-------------|
| 1 | Light | Light sensor, read through an analog multiplexer | The reading stays below 70% of its startup level for 2 seconds |
| 2 | Temperature | DHT22 and a fan, which turns on when puzzle 1 is solved | The temperature stays at least 2 °C below the level at the start of the puzzle for 2 seconds |
| 3 | Memory (Simon) | 4 LEDs and 4 buttons | An 8-step random sequence is repeated correctly. A mistake starts a new sequence |
| 4 | Distance | Ultrasonic sensor | An object is held 18–22 cm from the sensor for 2 seconds |

## Hardware

The build in the photos is based on [KITS4.ME](https://www.kits4.me) boards and modules. Equivalent modules can be used instead.

**Both controllers**

- D1 mini style ESP8266 board (one per controller). Other ESP8266 boards with `D0`–`D8` pin labels, such as NodeMCU, should also work
- KITS4.ME IoT base board (one per controller), which breaks out the pins to labeled connectors

**Lock controller**

- 4-digit 7-segment display module driven by 74HC595 shift registers
- 5 V single-channel relay module (SRD-05VDC-SL-C)
- Electric solenoid door lock and a power supply that matches its rating

**Puzzle controller**

- Light sensor (LDR) module
- 8-channel analog multiplexer board
- DHT temperature sensor module. The code is set to DHT22; for a DHT11, change `DHTTYPE` in `main.ino`
- DC motor with a fan blade and a dual-channel motor driver module
- HC-SR04 ultrasonic distance sensor
- LED board with 4 LEDs (red, green, blue, yellow) and resistors
- Button board with 4 push buttons in matching colors

> ESP8266 pins use 3.3 V logic and cannot power a lock or a fan directly. If the ultrasonic sensor runs on 5 V, step its echo signal down to 3.3 V.

### Lock controller pins

| Pin | Connected to |
|-----|--------------|
| D5 | Display clock (CLK) |
| D6 | Display latch |
| D7 | Display data |
| D4 | Door lock relay input (HIGH = unlocked) |

### Puzzle controller pins

Several pins are assigned to more than one component:

| Pin | Puzzles 1, 2 and 4 | Puzzle 3 (Simon) |
|-----|--------------------|------------------|
| D1 | Ultrasonic trigger | Yellow LED |
| D2 | Ultrasonic echo | Blue button |
| D3 | – | Green LED |
| D4 | DHT22 data | Blue LED |
| D5 | Multiplexer S0 | Red button |
| D6 | Multiplexer S1 | Yellow button |
| D7 | Multiplexer S2 | Green button |
| D8 | Fan motor driver input | Red LED |
| A0 | Multiplexer output (light sensor on channel 0) | – |

Buttons connect the pin to GND when pressed.

> **Shared pins:** all pin modes are set once at startup, and the setup for puzzles 3 and 4 runs last. This leaves D5–D7 as inputs with pull-ups and D2 as an input without one. Take this into account when wiring all the puzzles together, or set the pin modes again at the start of each puzzle.

## Getting started

### 1. Install the dependencies

1. In the Arduino IDE, open **File → Preferences** and add this URL to the additional boards manager URLs:
   ```
   https://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```
2. Install **esp8266** from the Boards Manager.
3. Install these from the Library Manager:

| Library | Version | Used by |
|---------|---------|---------|
| DIYables_4Digit7Segment_74HC595 | **1.0.3** (2.0.0 does not compile with this code) | Lock controller |
| DHT sensor library (Adafruit) | 1.4.7 | Puzzle controller |
| Adafruit Unified Sensor | 1.1.15 | Puzzle controller |

### 2. Upload the lock controller

The Arduino IDE requires a sketch's folder and main file to share a name. Rename the folder `Lock_Controller.ino` to `ProjectSimAYearB`, then open `ProjectSimAYearB.ino` inside it, select your board and port, and upload. Keep `wifi.ino` in the same folder.

### 3. Upload the puzzle controller

Open `main/main.ino`, select your board and port, and upload.

### 4. Play

1. Power on the lock controller first. The puzzle controller waits for its Wi-Fi network before starting.
2. Power on the puzzle controller under the room's normal lighting, because it measures the light level at startup.
3. Solve the puzzles. The display reveals one more digit after each one.
4. Connect a phone to the `EscapeRoom` network and open `http://192.168.4.1`.
5. Enter the code. The door unlocks for 5 seconds.

To start a new game, restart both boards. Progress messages are available in the Serial Monitor at 115200 baud.

## Configuration

| Setting | Location | Default |
|---------|----------|---------|
| Door code | `secretCode` in `ProjectSimAYearB.ino` | `1234` |
| Unlock duration | `UNLOCK_DELAY` in `ProjectSimAYearB.ino` | 5000 ms |
| Wi-Fi name and password | `networkName` / `networkPass` in `wifi.ino`, and `ssid` / `password` in `main.ino` | `EscapeRoom`, no password |
| Light, temperature and distance thresholds | `loop()` in `main.ino` | See [The puzzles](#the-puzzles) |
| Simon speed | `timeGame` in `simon.h` | 800 ms per step |

The Wi-Fi details must match on both boards. Choose a 4-digit code that does not start with 0, because the display shows the digits as a number.

## HTTP endpoints

| Endpoint | Purpose |
|----------|---------|
| `GET /` | Code entry page (in Hebrew) |
| `GET /open?code=1234` | Checks the code and unlocks the door if it is correct |
| `GET /puzzleSolved` | Reveals the next digit |

The network is open by default and the endpoints have no authentication, so this project is meant for games and learning, not for securing a real door.

## Project structure

```
escape_room_iot/
├── images/                     # Project photos
├── Lock_Controller.ino/        # Lock controller sketch folder (rename before opening)
│   ├── ProjectSimAYearB.ino    # Display and lock logic
│   └── wifi.ino                # Access point and web server
└── main/                       # Puzzle controller sketch
    ├── main.ino                # State machine, puzzles 1 and 2
    ├── simon.h                 # Puzzle 3
    └── distance.h              # Puzzle 4 sensor reading
```
