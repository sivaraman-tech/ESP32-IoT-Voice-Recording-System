# ESP32 IoT Voice Recording System

An ESP32-based voice-recorder prototype using a TTP223 touch sensor, INMP441 I2S microphone, and microSD storage. This repository combines the original prototype evidence, SD-card test sketch, reference circuit drawings, and newly written voice-recorder firmware.

> **Project status:** The voice-recorder sketch is newly written and has not been validated on the physical prototype. GPIO assignments document the firmware configuration; physical wiring and end-to-end recording still require verification.

## Intended firmware features

- Touch once to start recording and touch again to stop.
- Capture mono audio from an INMP441 I2S microphone.
- Target sample rate: 16 kHz; output: 16-bit mono WAV.
- Store sequential files (rec001.wav, rec002.wav, ...) on microSD.
- Automatically stop after a 60-second data limit.

These are code intentions, not verified test results. Email notification was mentioned in the original project description but is not implemented in the supplied firmware.

## Hardware

- ESP32 DevKit / ESP32-WROOM-32 (confirm exact board variant)
- TTP223 touch sensor
- INMP441 I2S microphone
- microSD SPI module and card
- Breadboard, jumper wires, USB cable

### Circuit wiring

![ESP32 wiring diagram](hardware/wiring-diagram.jpg)

The latest user-provided drawing is also kept for reference:

![Latest user-provided wiring reference](hardware/latest-user-wiring-reference.webp)

**Important:** The user-provided drawing contains ambiguous/misplaced physical pin labels and routing. It is retained as project evidence, not as a verified as-built schematic. Follow the firmware pin table in hardware/wiring.md and validate actual wires and module voltages before powering the circuit.

## Firmware

| Sketch | Purpose | Status |
|---|---|---|
| firmware/voice_recorder/voice_recorder.ino | Touch-controlled I2S audio capture to WAV on microSD | Newly supplied; untested |
| firmware/sd_card_test/sd_card_test.ino | SD-card initialization and text-file read/write test | Preserved from the supplied project archive |

### Requirements

- Arduino IDE
- esp32 by Espressif Systems Arduino board package 3.x, as specified in the voice-recorder sketch comment
- ESP32 board selected with the correct serial port
- microSD card formatted with a filesystem supported by the ESP32 SD library

### Upload steps

1. Check the physical connections against hardware/wiring.md.
2. Open firmware/voice_recorder/voice_recorder.ino.
3. Install/select the required Espressif ESP32 board package and board.
4. Upload the sketch.
5. Open Serial Monitor at 115200 baud.
6. If initialization succeeds, the sketch prints Ready. Touch to record.
7. Test a short recording, remove the card safely, and verify the WAV file plays before treating the feature as complete.

## Repository structure

~~~text
ESP32-IoT-Voice-Recording-System/
├── README.md
├── LICENSE
├── .gitignore
├── firmware/
│   ├── voice_recorder/voice_recorder.ino
│   └── sd_card_test/sd_card_test.ino
├── hardware/
│   ├── wiring-diagram.jpg
│   ├── wiring-diagram.svg
│   ├── latest-user-wiring-reference.webp
│   ├── wiring.md
│   └── components.md
├── docs/
│   ├── architecture.md
│   ├── development-status.md
│   ├── requirements.md
│   ├── test-results.md
│   └── roadmap.md
└── images/
    ├── hardware-prototype.webp
    └── sd-card-code.webp
~~~

## Original project evidence

### Hardware prototype

![ESP32 hardware prototype](images/hardware-prototype.webp)

### SD-card code photograph

![SD-card code photograph](images/sd-card-code.webp)

## Technical notes

- SD-card SPI: CS 5, SCK 18, MISO 19, MOSI 23.
- INMP441 I2S: BCLK/SCK 26, WS/LRCLK 25, data-in 33.
- TTP223 signal: GPIO 27.
- INMP441 VDD: 3.3 V; all modules share ground.
- microSD module VCC is board-specific. Check the actual breakout module's input rating.
- Review WAV header rewriting and I2S API behaviour on the installed ESP32 core before relying on generated recordings.

See docs/development-status.md, docs/test-results.md, and docs/roadmap.md for validation work.

## Original project post

[View the LinkedIn project post](https://www.linkedin.com/posts/sivaraman-mr-649084374_iot-esp32-embeddedsystems-activity-7446094141111025664-l4VQ)

## Author

**SivaRaman MR**
