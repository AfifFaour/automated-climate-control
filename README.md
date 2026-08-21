# Automated Climate Control System 🌡️

An Arduino-based environmental monitoring and alarm prototype that continuously measures temperature and humidity, compares readings against configurable thresholds, and provides visual and audible feedback when conditions become unsafe or uncomfortable.

## ✨ Features

- Real-time temperature monitoring through an analog temperature sensor.
- Humidity monitoring with five-sample smoothing to reduce sensor noise.
- Adjustable temperature threshold mapped to a 20–40°C range using a potentiometer.
- 16×2 I2C LCD output for temperature and humidity readings.
- 24-pixel NeoPixel ring for system-state indication.
- Buzzer alerts when the system enters a warning state.
- Digital alarm output for integration with another alarm/actuator circuit.
- Distinct indicators for normal, high-temperature/high-humidity, and freezing conditions.
- Custom LCD icons for system status, temperature, humidity, and freezing conditions.

## 🧠 System Logic

The controller reads three analog inputs:

```text
Temperature sensor ──┐
Humidity sensor ─────┼──> Arduino ──> LCD
Threshold potentiometer┘        ├──> NeoPixel ring
                                ├──> Buzzer
                                └──> Alarm output
```

The main control states are:

| State | Condition | Feedback |
|---|---|---|
| Normal | Temperature is below the configured threshold and humidity ≤ 70% | Green NeoPixel ring |
| Warning | Temperature exceeds the threshold or humidity > 70% | Red NeoPixel ring + buzzer + alarm output |
| Freezing | Temperature < 0°C | Cyan NeoPixel ring + buzzer + alarm output |

The humidity reading is averaged over five samples before being mapped to a 0–100% range. State-change detection prevents the buzzer from repeatedly triggering on every loop iteration.

## 🛠️ Hardware / Libraries

### Hardware represented by the code

- Arduino-compatible microcontroller
- Analog temperature sensor
- Analog humidity/moisture sensor
- Potentiometer for threshold adjustment
- 16×2 I2C LCD
- 24-pixel NeoPixel ring
- Buzzer
- Digital alarm output / external alarm circuit

### Arduino libraries

```cpp
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_NeoPixel.h>
```

## 🔌 Pin Configuration

| Component | Pin |
|---|---:|
| NeoPixel ring | D6 |
| Alarm output | D2 |
| Buzzer | D8 |
| Temperature sensor | A0 |
| Threshold potentiometer | A1 |
| Humidity sensor | A2 |

## 🚀 Getting Started

1. Open `sketch_may254a_.ino` in the Arduino IDE.
2. Install the `LiquidCrystal_I2C` and `Adafruit_NeoPixel` libraries.
3. Connect the sensors and output devices according to the pin table.
4. Select the correct Arduino board and serial port.
5. Upload the sketch.
6. Adjust the potentiometer to change the temperature warning threshold.

On startup, the LCD displays `System Ready` before entering the monitoring loop.

## 📁 Repository Contents

- `sketch_may254a_.ino` — primary Arduino implementation.
- `sketch_may254b.ino` — additional sketch variant.
- `Automated Climate Control System.docx` — project documentation.
- `Automated-Climate-Control-System (1).pptx` — project presentation.
- `Dazzling Jarv.png` — project visual/asset.

## 📌 Project Status

Academic/prototype project demonstrating embedded sensing, threshold-based control, hardware feedback, and simple state-machine logic.

## 👤 Author

**Afif Faour** — https://github.com/AfifFaour
