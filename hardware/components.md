# Hardware components

| Component | Role | Evidence / status |
|---|---|---|
| ESP32 DevKit / ESP32-WROOM-32 | Main controller | Visible in supplied prototype photograph; exact board variant should be confirmed |
| TTP223 touch sensor | Recording trigger input | Shown in reference wiring diagram and described in supplied sketch |
| INMP441 I2S microphone | Audio input | Shown in reference wiring diagram and configured in supplied sketch |
| microSD SPI module and card | Audio/file storage | SD library code and module are included in project material |
| Breadboard | Temporary prototype assembly | Visible in supplied photograph |
| Jumper wires | Electrical interconnections | Visible in supplied photograph |
| USB cable | Programming and prototype power | Visible in supplied photograph |

## Power notes

- TTP223 and INMP441 are shown powered from 3.3 V in the reference pin configuration.
- microSD module supply voltage depends on the actual breakout board. Check whether it has a regulator and level shifting before applying 5 V.
- All modules must share a common ground.

Exact product part numbers and the original physical pin-to-pin wiring are not fully recoverable from the photographs alone.
