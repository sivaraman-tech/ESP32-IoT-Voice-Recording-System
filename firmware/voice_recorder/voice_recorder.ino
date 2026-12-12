// ESP32 voice recorder for the reference wiring.
// Newly written (not the original project code). Untested on hardware.
// Touch once to start recording, touch again to stop.
// Needs "esp32 by Espressif Systems" board package 3.x.

#include <ESP_I2S.h>
#include <SD.h>
#include <SPI.h>

const int SD_CS = 5;       // SD also uses SCK 18, MISO 19, MOSI 23
const int TOUCH_PIN = 27;  // TTP223 SIG
const int MIC_SCK = 26;
const int MIC_WS = 25;
const int MIC_SD = 33;

const uint32_t SAMPLE_RATE = 16000;
const uint32_t MAX_BYTES = SAMPLE_RATE * 2 * 60;  // stop after 60 seconds
const int GAIN_SHIFT = 14;  // lower = louder, higher = quieter

I2SClass mic;
int32_t raw[512];
int16_t pcm[512];

// True only once for each new touch
bool touched() {
  static bool last = false;
  bool now = digitalRead(TOUCH_PIN) == HIGH;
  bool newTouch = now && !last;
  last = now;
  return newTouch;
}

void put32(uint8_t *p, uint32_t v) {
  for (int i = 0; i < 4; i++) p[i] = v >> (8 * i);
}

// 16-bit mono WAV header
void writeHeader(File &f, uint32_t dataBytes) {
  uint8_t h[44] = {'R','I','F','F', 0,0,0,0, 'W','A','V','E',
                   'f','m','t',' ', 16,0,0,0, 1,0, 1,0,
                   0,0,0,0, 0,0,0,0, 2,0, 16,0,
                   'd','a','t','a', 0,0,0,0};
  put32(h + 4, dataBytes + 36);
  put32(h + 24, SAMPLE_RATE);
  put32(h + 28, SAMPLE_RATE * 2);
  put32(h + 40, dataBytes);
  f.seek(0);
  f.write(h, sizeof(h));
}

void record() {
  char name[20];
  int n = 1;
  do {
    snprintf(name, sizeof(name), "/rec%03d.wav", n++);
  } while (SD.exists(name));

  File f = SD.open(name, FILE_WRITE);
  if (!f) {
    Serial.println("Could not create file");
    return;
  }
  writeHeader(f, 0);
  Serial.printf("Recording %s ... touch to stop\n", name);

  uint32_t total = 0;
  while (total < MAX_BYTES && !touched()) {
    size_t got = mic.readBytes((char *)raw, sizeof(raw));
    size_t count = got / sizeof(int32_t);
    for (size_t i = 0; i < count; i++) {
      pcm[i] = constrain(raw[i] >> GAIN_SHIFT, -32768, 32767);
    }
    size_t bytes = count * sizeof(int16_t);
    if (f.write((uint8_t *)pcm, bytes) != bytes) {
      Serial.println("SD write failed");
      break;
    }
    total += bytes;
  }

  writeHeader(f, total);  // fill in the final size
  f.close();
  Serial.printf("Saved %s (%.1f s)\n", name, total / (SAMPLE_RATE * 2.0));
}

void setup() {
  Serial.begin(115200);
  pinMode(TOUCH_PIN, INPUT);

  if (!SD.begin(SD_CS)) {
    Serial.println("SD card failed");
    while (true) delay(1000);
  }

  mic.setPins(MIC_SCK, MIC_WS, -1, MIC_SD);
  if (!mic.begin(I2S_MODE_STD, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_32BIT,
                 I2S_SLOT_MODE_MONO, I2S_STD_SLOT_LEFT)) {
    Serial.println("Microphone failed");
    while (true) delay(1000);
  }

  Serial.println("Ready. Touch to record.");
}

void loop() {
  if (touched()) record();
  delay(20);
}
