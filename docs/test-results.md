# Test results

## Current evidence

No hardware test logs, validated recordings, or serial-monitor captures were supplied with the project files. Therefore, no end-to-end test is marked as passed in this document.

## Test record

| Test | Expected result | Result | Evidence |
|---|---|---|---|
| ESP32 boots and Serial Monitor starts | Serial output at 115200 baud | Not tested | Pending |
| SD card initializes | SD card mounts successfully | Not tested | Pending |
| SD-card text write/read | /test.txt can be written and read | Not tested here | Pending |
| Touch input | GPIO 27 touch transition detected | Not tested | Pending |
| INMP441 capture | Valid I2S samples are received | Not tested | Pending |
| WAV recording | WAV file plays and duration matches data size | Not tested | Pending |
| Touch stop and 60-second limit | Recording terminates as intended | Not tested | Pending |

Update this table only after performing each test on the physical circuit. Attach logs or test media where appropriate, but do not commit private recordings.
