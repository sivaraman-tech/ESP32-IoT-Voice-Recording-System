# Development status

## Included project material

- ESP32 prototype photograph.
- SD-card test code photograph.
- SD-card read/write test sketch.
- Newly written ESP32 voice-recorder sketch.
- Reference wiring diagrams and pin mapping documentation.

## Status by feature

| Feature | Current status |
|---|---|
| ESP32 prototype | Photograph available |
| SD card mount and text read/write | Implemented in test sketch; hardware result not independently supplied |
| TTP223 touch input | Configured in voice-recorder sketch; not hardware-tested |
| INMP441 I2S capture | Configured in voice-recorder sketch; not hardware-tested |
| WAV file creation | Implemented in sketch; generated file not supplied for inspection |
| 60-second recording cap | Configured in sketch |
| Email notification | Not implemented in supplied voice-recorder sketch |
| Complete end-to-end system | Not yet verified |

## Validation checklist

- [ ] Confirm the ESP32 board variant and Arduino-ESP32 core version.
- [ ] Verify the SD module pinout, voltage requirements, and SPI wiring.
- [ ] Run the SD-card test and capture Serial Monitor output.
- [ ] Verify TTP223 active level and touch edge behaviour.
- [ ] Verify INMP441 I2S slot/channel selection and signal level.
- [ ] Record an audio file and inspect its WAV header and file size.
- [ ] Play the WAV file on a computer and check duration and sound quality.
- [ ] Confirm the final WAV header is written at byte offset zero, not appended.
- [ ] Test repeated start/stop interactions and the 60-second limit.
- [ ] Add real test logs and a demo video after successful hardware testing.

Do not mark a feature as tested until it has been tested on the physical circuit.
