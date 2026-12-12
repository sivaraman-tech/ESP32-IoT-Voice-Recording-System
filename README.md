# ESP32 IoT Voice Recording System

An ESP32-based embedded/IoT project combining touch input, I2S audio capture, and microSD storage. The repository includes the supplied prototype photographs, a reference wiring diagram, an SD-card interface test, and a newly written voice-recorder sketch.

> **Implementation status:** The voice-recorder sketch is newly written and has not been validated on the physical prototype. The SD-card test sketch is preserved from the supplied project archive. Treat the wiring diagrams as references until every connection is checked on the actual board.

## Project overview

The intended workflow is:
1. A TTP223 touch sensor triggers recording.
2. An INMP441 I2S microphone supplies audio to the ESP32.
3. The ESP32 writes mono WAV audio to a microSD card over SPI.
4. A second touch stops recording; a 60-second limit is configured as a safety cap.

The earlier project description also mentioned an email notification. Email notification is **not implemented** in the currently included voice-recorder sketch.

## Reference hardware

- ESP32 DevKit / ESP32-WROOM-32 development board
- TTP223 touch sensor
- INMP441 I2S microphone
- microSD SPI module and microSD card
- Breadboard, jumper wires, USB power/programming cable

See [hardware/components.md](hardware/components.md), [hardware/wiring.md](hardware/wiring.md), and the diagrams under `hardware/`.

## Reference pin mapping

| Device | Signal | ESP32 |
|---|---|---:|
| TTP223 | SIG | GPIO 27 |
| INMP441 | SCK / BCLK | GPIO 26 |
| INMP441 | WS / LRCLK | GPIO 25 |
| INMP441 | SD | GPIO 33 |
| INMP441 | L/R | GND |
| microSD | CS | GPIO 5 |
| microSD | SCK | GPIO 18 |
| microSD | MISO | GPIO 19 |
| microSD | MOSI | GPIO 23 |

Power the TTP223 and INMP441 from 3.3 V. microSD module supply requirements vary by board; check whether the specific module includes a regulator/level shifting before choosing 5 V or 3.3 V. All modules must share ground.

## Repository layout

```text
ESP32-IoT-Voice-Recording-System/
├── README.md
├── LICENSE
├── .gitignore
├── firmware/
│   ├── voice_recorder/voice_recorder.ino
│   └── sd_card_test/sd_card_test.ino
├── hardware/
│   ├── wiring-diagram.png
│   ├── wiring-diagram.svg
│   ├── latest-user-wiring-reference.png
│   ├── wiring.md
│   └── components.md
├── docs/
│   ├── architecture.md
│   └── development-status.md
└── images/
    ├── hardware-prototype.jpg
    └── sd-card-code.jpg
```

## Firmware

### Voice recorder

Open `firmware/voice_recorder/voice_recorder.ino` in Arduino IDE. It uses the Arduino-ESP32 3.x `ESP_I2S` API, Arduino `SD` library, and `SPI`.

Expected intended behaviour: touch to start, touch again to stop, write a WAV file, automatically stop after up to 60 seconds.

**Not yet hardware-tested.** Validate compilation against the exact ESP32 board package, I2S microphone channel/slot selection, sample amplitude, SD write behaviour, WAV header finalization, and audio playback before claiming it works.

### SD-card test

`firmware/sd_card_test/sd_card_test.ino` mounts the SD card, checks card detection, reports capacity, writes `/test.txt`, then reads it back to Serial Monitor. Its configured SPI pins are CS 5, SCK 18, MISO 19, MOSI 23.

## Circuit diagrams and photographs

The reference diagrams are not proof of the exact original physical wiring. In particular, use the GPIO table and firmware pin definitions as the intended configuration, then verify each physical wire and the exact module voltage requirements.

## Project evidence

The photographs in `images/` are the surviving prototype and code evidence supplied for this repository. Some component labels and individual wire endpoints cannot be confidently identified from the photos.

## Known limitations / next steps

- Compile and run both sketches on the actual ESP32.
- Verify the physical pin-to-pin wiring and module supply voltages.
- Check I2S channel selection and audio quality.
- Verify that WAV header updates overwrite the first 44 bytes instead of appending.
- Play back the generated WAV file and check its duration and integrity.
- Add actual Serial Monitor output and a short demonstration video after testing.
- Implement email notification only if it is still a required feature; it is not present in the current firmware.

See [docs/development-status.md](docs/development-status.md) for the validation checklist.

## Original project post

[View the original LinkedIn project post](https://www.linkedin.com/posts/sivaraman-mr-649084374_iot-esp32-embeddedsystems-activity-7446094141111025664-l4VQ)

## Author

SivaRaman MR
