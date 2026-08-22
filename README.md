# Automated Climate Control System 🌡️

An Arduino-based environmental monitoring and alarm prototype that measures temperature and humidity, compares readings with configurable thresholds, and provides visual and audible feedback when conditions enter a warning state.

## ✨ Features

- Real-time temperature monitoring using an analog temperature sensor
- Humidity monitoring with five-sample smoothing
- Adjustable temperature threshold mapped to a 20–40°C range
- 16×2 I2C LCD status display
- 24-pixel NeoPixel ring for system-state indication
- Buzzer and digital alarm output for warning conditions
- Separate normal, warning, and freezing states
- Custom LCD status icons
- State-change detection to avoid repeatedly triggering the buzzer

## 🧠 System Logic

```text
Temperature sensor ──┐
Humidity sensor ─────┼──> Arduino ──> LCD
Threshold control ───┘        ├──> NeoPixel ring
                              ├──> Buzzer
                              └──> Alarm output
```

| State | Condition | Feedback |
|---|---|---|
| Normal | Temperature below configured threshold and humidity ≤ 70% | Normal/green indication |
| Warning | Temperature above threshold or humidity > 70% | Warning indication + buzzer + alarm |
| Freezing | Temperature < 0°C | Freezing indication + buzzer + alarm |

## 🛠️ Hardware

- Arduino-compatible microcontroller
- Analog temperature sensor
- Analog humidity/moisture sensor
- Potentiometer for temperature-threshold adjustment
- 16×2 I2C LCD
- 24-pixel NeoPixel ring
- Buzzer
- Digital alarm output / external alarm circuit

## 🔌 Pin Configuration

| Component | Pin |
|---|---:|
| NeoPixel ring | D6 |
| Alarm output | D2 |
| Buzzer | D8 |
| Temperature sensor | A0 |
| Threshold potentiometer | A1 |
| Humidity sensor | A2 |

## 📚 Arduino Libraries

The main sketch uses:

```cpp
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_NeoPixel.h>
```

Install `LiquidCrystal_I2C` and `Adafruit_NeoPixel` through the Arduino IDE's library manager.

## 🚀 Getting Started

1. Open `sketch_may254a_.ino` in the Arduino IDE.
2. Install the required libraries.
3. Connect the components according to the pin table.
4. Select the correct Arduino board and serial port.
5. Upload the sketch.
6. Adjust the potentiometer to configure the temperature warning threshold.

## 📁 Repository Contents

- `sketch_may254a_.ino` — primary Arduino implementation.
- `sketch_may254b.ino` — additional sketch variant.
- `Automated Climate Control System.docx` — project documentation.
- `Automated-Climate-Control-System (1).pptx` — project presentation.
- `Dazzling Jarv.png` — project visual/asset.

## 📌 Project Status

Completed academic/prototype project demonstrating embedded sensing, threshold-based control, hardware feedback, and state-machine-style logic.

## 👤 Author

**Afif Faour** — https://github.com/AfifFaour
