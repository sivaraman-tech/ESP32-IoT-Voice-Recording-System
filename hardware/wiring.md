# Hardware wiring reference

The tables below follow the GPIO constants and mic.setPins(...) configuration in firmware/voice_recorder/voice_recorder.ino. They document the firmware's intended pin assignment; they do not prove the original physical prototype used these exact connections.

## Connection table

| Module | Module pin | ESP32 connection | Interface |
|---|---|---:|---|
| TTP223 | VCC | 3V3 | Power |
| TTP223 | GND | GND | Ground |
| TTP223 | SIG | GPIO 27 | Digital input |
| INMP441 | VDD | 3V3 | Power |
| INMP441 | GND | GND | Ground |
| INMP441 | SCK / BCLK | GPIO 26 | I2S clock |
| INMP441 | WS / LRCLK | GPIO 25 | I2S word select |
| INMP441 | SD | GPIO 33 | I2S data |
| INMP441 | L/R | GND | Channel select (left) |
| microSD | CS | GPIO 5 | SPI chip select |
| microSD | SCK | GPIO 18 | SPI clock |
| microSD | MISO | GPIO 19 | SPI controller input |
| microSD | MOSI | GPIO 23 | SPI controller output |
| microSD | GND | GND | Ground |
| microSD | VCC | Module-specific | Power |

## Electrical notes

- All modules must share a common ground.
- Power the INMP441 from 3.3 V. Do not connect its VDD to 5 V.
- TTP223 at 3.3 V keeps its SIG output within ESP32 logic levels.
- Check the exact microSD breakout board. Some boards accept 5 V because they include a regulator/level shifting; others require 3.3 V. Follow the board markings/datasheet.
- GPIO 5 is a boot-strapping pin on classic ESP32 variants. Confirm the SD module's CS behaviour does not prevent boot.
- The latest user-provided diagram is included as latest-user-wiring-reference.jpg for project history. Some labels and wire routing in that image appear inconsistent with the firmware pin definitions and physical ESP32 board pin positions. Use the pin table and firmware constants as the intended configuration, then verify each physical wire before powering the circuit.
- The clean reference image wiring-diagram.jpg and editable vector file wiring-diagram.svg are included as complementary documentation, not as proof of actual prototype wiring.
