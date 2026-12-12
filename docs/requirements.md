# Development requirements

## Hardware
- ESP32 DevKit using an ESP32-WROOM-32-class module (confirm exact board variant).
- TTP223 touch sensor.
- INMP441 I2S microphone.
- microSD SPI breakout and microSD card.
- Breadboard, jumper wires, and USB cable.

## Software
- Arduino IDE.
- Espressif Arduino-ESP32 board package 3.x for the supplied voice-recorder sketch, which uses ESP_I2S.h.
- Arduino SD and SPI libraries supplied by the ESP32 Arduino core.
- Serial Monitor at 115200 baud.

## Electrical checks
- INMP441 VDD and TTP223 VCC are shown at 3.3 V in the reference wiring.
- Determine microSD breakout voltage from its actual module design; do not assume every board accepts 5 V.
- Ensure shared ground and verify every physical connection before applying power.
