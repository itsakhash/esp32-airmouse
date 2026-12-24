# esp32-airmouse

A USB air mouse built from an ESP32-S3 (N16R8) and an MPU-6050. Turn the board to
move the cursor; the BOOT button is the left click. Step one toward on-device
gesture recognition.

## Wiring

| MPU-6050 (GY-521) | ESP32-S3 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO8 |
| SCL | GPIO9 |

Hold the sensor flat, component side up, with its printed Y arrow pointing away
from you.

## Build and flash

Needs PlatformIO and a board with two USB ports.

1. Plug the port labeled COM or UART into the PC (flashing and serial output).
2. `pio run -t upload`
3. `pio device monitor`, then keep the board still until it prints `Ready.`
4. Plug the port labeled USB into the PC. This is the mouse.

## Tests

The motion and button logic has no hardware dependencies and runs on the PC
(needs `g++` on the PATH):

    pio test -e native

## Tuning

In `src/main.cpp`, `Pointer pointer(15.0f, 2.0f)` sets speed (counts per degree)
and deadzone (degrees per second).

## Status

- [x] USB air mouse
- [ ] Record labeled gesture data
- [ ] Train a classifier in PyTorch
- [ ] Run it on the ESP32-S3
