# System architecture

## Intended functional architecture

```mermaid
flowchart LR
    TOUCH[TTP223 touch sensor] -->|GPIO 27 trigger| ESP[ESP32 DevKit]
    MIC[INMP441 I2S microphone] -->|I2S: BCLK, WS, SD| ESP
    ESP -->|SPI: CS, SCK, MISO, MOSI| SD[microSD card]
```

The diagram describes the intended project-level data flow. It is not a substitute for checking the actual physical wiring.

## Implemented in the supplied voice-recorder sketch

- Touch input on GPIO 27 starts a recording session.
- INMP441 is configured using the ESP32 I2S interface.
- Audio samples are converted to 16-bit mono PCM.
- Audio data is written to a WAV file on the microSD card.
- A second touch is intended to stop recording; a 60-second size/time limit is configured.

## Not implemented in the current sketch

The earlier project description mentioned an email notification. The supplied voice-recorder sketch does not contain Wi-Fi or email notification code.
