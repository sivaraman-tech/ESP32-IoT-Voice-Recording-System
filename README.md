# ESP32 IoT Voice Recording System

I built this ESP32 hardware project in **March 2026**. It was designed as a touch-activated voice recorder using an ESP32, an I2S microphone, and a microSD card.

> **Code availability:** The original complete project code is not available. The SD-card test sketch in this repository was rebuilt from a partial photograph of the original code. The separate `voice_recorder.ino` sketch is a newly written experimental reference, not the original firmware, and has not been tested on the physical hardware.

## Hardware

- ESP32 DevKit / ESP32-WROOM-32 development board
- TTP223 touch sensor
- INMP441 I2S microphone
- microSD SPI module and microSD card
- Breadboard and jumper wires

## Board wiring

![ESP32 board wiring diagram](hardware/board-wiring.svg)

The wiring diagram shows the intended firmware pin mapping. Check the actual module pinout and supply-voltage requirements before powering the circuit.

| Module | Signal | ESP32 |
|---|---|---:|
| TTP223 | VCC | 3V3 |
| TTP223 | GND | GND |
| TTP223 | SIG | GPIO 27 |
| INMP441 | VDD | 3V3 |
| INMP441 | GND | GND |
| INMP441 | SCK / BCLK | GPIO 26 |
| INMP441 | WS / LRCLK | GPIO 25 |
| INMP441 | SD | GPIO 33 |
| INMP441 | L/R | GND |
| microSD | CS | GPIO 5 |
| microSD | SCK | GPIO 18 |
| microSD | MISO | GPIO 19 |
| microSD | MOSI | GPIO 23 |
| microSD | GND | GND |
| microSD | VCC | According to module rating |

All modules must share common ground. Power the INMP441 and TTP223 from 3.3 V. Check the microSD breakout's regulator and input rating; not every module accepts 5 V.

## Firmware

### SD-card test

`firmware/sd_card_test/sd_card_test.ino` checks whether the SD card mounts, reports its size, writes `Hello from ESP32!` to `/test.txt`, checks for a write failure, and reads the file back to the Serial Monitor.

The sketch was rebuilt from the partial original code photograph. It is not the missing complete voice-recorder firmware.

### Experimental voice-recorder sketch

`firmware/voice_recorder/voice_recorder.ino` is a newly written, untested reference sketch for touch-controlled INMP441 recording to WAV on microSD. It is provided separately and should not be mistaken for the original March 2026 source code.

The original project description also mentioned an email alert when recording starts. Email notification is not implemented in the sketches currently available in this repository.

## Run the SD-card test

1. Install Arduino IDE and the **esp32 by Espressif Systems** board package.
2. Format the microSD card as FAT32.
3. Open `firmware/sd_card_test/sd_card_test.ino`.
4. Select the correct ESP32 board and serial port.
5. Upload the sketch.
6. Open Serial Monitor at **115200 baud**.

## Project photographs

### Hardware prototype

![ESP32 hardware prototype](images/hardware-prototype.jpg)

### Original partial SD-card code photograph

![Original SD-card code photograph](images/sd-card-code.jpg)

## Original project post

[View the LinkedIn project post](https://www.linkedin.com/posts/sivaraman-mr-649084374_iot-esp32-embeddedsystems-activity-7446094141111025664-l4VQ)

## Author

**SivaRaman MR**
