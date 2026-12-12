# Hardware wiring

This pin map follows the constants in `firmware/voice_recorder/voice_recorder.ino` and the SD-card SPI configuration in `firmware/sd_card_test/sd_card_test.ino`. It describes the intended reference wiring; verify it against the physical modules before connecting power.

## Connection table

| Module | Module pin | ESP32 connection | Interface |
|---|---|---|---|
| TTP223 | VCC | 3V3 | Power |
| TTP223 | GND | GND | Ground |
| TTP223 | SIG | GPIO 27 | Digital input |
| INMP441 | VDD | 3V3 | Power |
| INMP441 | GND | GND | Ground |
| INMP441 | SCK / BCLK | GPIO 26 | I2S clock |
| INMP441 | WS / LRCLK | GPIO 25 | I2S word select |
| INMP441 | SD | GPIO 33 | I2S data |
| INMP441 | L/R | GND | Left-channel selection |
| microSD | CS | GPIO 5 | SPI chip select |
| microSD | SCK | GPIO 18 | SPI clock |
| microSD | MISO | GPIO 19 | SPI data to ESP32 |
| microSD | MOSI | GPIO 23 | SPI data from ESP32 |
| microSD | GND | GND | Ground |
| microSD | VCC | Module-specific | Power |

## Electrical notes

- All modules must share common ground.
- Power the INMP441 and TTP223 from 3.3 V.
- Check the exact microSD breakout board's input rating. Some modules accept 5 V through an onboard regulator; others require 3.3 V.
- GPIO 5 is a boot-strapping pin on classic ESP32 variants. Confirm the SD module's CS circuitry does not interfere with normal boot.
- Confirm actual board labels and jumper-wire endpoints before powering the prototype.
