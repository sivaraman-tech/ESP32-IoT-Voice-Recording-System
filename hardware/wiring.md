# Hardware wiring and pin mapping

The following GPIO assignments come directly from the supplied voice-recorder sketch:

```cpp
const int SD_CS = 5;
const int TOUCH_PIN = 27;
const int MIC_SCK = 26;
const int MIC_WS = 25;
const int MIC_SD = 33;
```

## TTP223 touch sensor

| TTP223 pin | ESP32 connection |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SIG | GPIO 27 |

## INMP441 I2S microphone

| INMP441 pin | ESP32 connection |
|---|---|
| VDD | 3V3 |
| GND | GND |
| SCK / BCLK | GPIO 26 |
| WS / LRCLK | GPIO 25 |
| SD | GPIO 33 |
| L/R | GND (left channel selection in the reference setup) |

## microSD SPI module

The SD test sketch sets CS to GPIO 5 and uses the ESP32 default VSPI pins:

| microSD pin | ESP32 connection |
|---|---|
| CS | GPIO 5 |
| SCK | GPIO 18 |
| MISO | GPIO 19 |
| MOSI | GPIO 23 |
| GND | GND |
| VCC | According to the specific SD module's voltage requirements |

## Electrical and diagram warnings

- All modules must share common ground.
- Use 3.3 V for the TTP223 and INMP441 in this reference configuration.
- Do not assume every microSD breakout accepts 5 V. Inspect its regulator and logic-level circuitry.
- GPIO 5 is a strapping pin on classic ESP32 variants; check that the module's CS circuitry does not prevent normal boot.
- The diagrams are reference drawings, not confirmation of the original as-built wiring. Verify the physical board labels and wire endpoints before powering the circuit.
- The latest user-provided drawing is retained as `latest-user-wiring-reference.png`. Some visual routing/labels in that image appear inconsistent with the firmware mapping; use this text pin table and the code constants as the intended configuration, then verify on hardware.
