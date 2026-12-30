# Automated Climate Control System

An Arduino-based environmental monitoring prototype that reads temperature and humidity, evaluates configurable thresholds, and provides visual and audible alerts.

## Overview

The system combines sensor readings with a user-adjustable temperature threshold. An LCD displays system status, while a NeoPixel ring, buzzer, and alarm output communicate changes in environmental conditions.

## Features

- Temperature monitoring with an analog sensor.
- Humidity monitoring with five-sample smoothing.
- Adjustable temperature threshold mapped to 20–40°C.
- 16×2 I2C LCD status display.
- 24-pixel NeoPixel ring for state indication.
- Buzzer and digital alarm output.
- Normal, warning, and freezing states.
- State-change detection to avoid repeatedly triggering the buzzer.

## System flow

```text
Temperature sensor ─┐
Humidity sensor ────┼──> Arduino ──> LCD
Threshold control ──┘       ├──────> NeoPixel ring
                            ├──────> Buzzer
                            └──────> Alarm output
```

## Operating states

| State | Condition | Output |
|---|---|---|
| Normal | Temperature is below the configured threshold and humidity is at or below 70% | Normal status indication |
| Warning | Temperature exceeds the threshold or humidity is above 70% | Warning indication and alarm |
| Freezing | Temperature is below 0°C | Freezing indication and alarm |

## Hardware

- Arduino-compatible microcontroller
- Analog temperature sensor
- Analog humidity/moisture sensor
- Potentiometer
- 16×2 I2C LCD
- 24-pixel NeoPixel ring
- Buzzer and external alarm circuit

## Pin map

| Component | Arduino pin |
|---|---:|
| NeoPixel ring | D6 |
| Alarm output | D2 |
| Buzzer | D8 |
| Temperature sensor | A0 |
| Threshold potentiometer | A1 |
| Humidity sensor | A2 |

## Build and upload

1. Open `sketch_may254a_.ino` in the Arduino IDE.
2. Install the `LiquidCrystal_I2C` and `Adafruit_NeoPixel` libraries.
3. Wire the components using the pin map above.
4. Select the correct board and serial port.
5. Upload the sketch and adjust the potentiometer to set the warning threshold.

The sketch uses:

```cpp
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_NeoPixel.h>
```

## Repository contents

- `sketch_may254a_.ino` — primary Arduino sketch.
- `sketch_may254b.ino` — alternate sketch.
- `Automated Climate Control System.docx` — project documentation.
- `Automated-Climate-Control-System (1).pptx` — presentation.
- `Dazzling Jarv.png` — project visual asset.

## Project status

Completed academic prototype demonstrating embedded sensing, threshold-based control, and hardware feedback.

## Author

**Afif Faour** · [GitHub](https://github.com/AfifFaour)
