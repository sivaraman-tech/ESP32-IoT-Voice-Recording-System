// ESP32 SD card test: detect card, show size, write a file, read it back.
#include "FS.h"
#include "SD.h"
#include "SPI.h"

#define SD_CS 5   // Chip Select. Change this if your wiring differs.

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Default ESP32 SPI pins: SCK 18, MISO 19, MOSI 23
  if (!SD.begin(SD_CS)) {
    Serial.println("❌ Card Mount Failed");
    return;
  }

  if (SD.cardType() == CARD_NONE) {
    Serial.println("❌ No SD card attached");
    return;
  }
  Serial.println("✅ SD card initialized");

  // Card size
  uint64_t cardSize = SD.cardSize() / (1024 * 1024);
  Serial.print("Card Size: ");
  Serial.print(cardSize);
  Serial.println(" MB");

  // Create file
  File file = SD.open("/test.txt", FILE_WRITE);

  if (!file) {
    Serial.println("❌ Failed to open file for writing");
    return;
  }

  if (file.println("Hello from ESP32!") == 0) {
    Serial.println("❌ Write failed");
    file.close();
    return;
  }
  file.close();
  Serial.println("✅ File written");

  // Read file
  file = SD.open("/test.txt");

  if (!file) {
    Serial.println("❌ Failed to open file for reading");
    return;
  }

  Serial.println("📄 File content:");
  while (file.available()) {
    Serial.write(file.read());
  }
  file.close();
}

void loop() {
  // Nothing to repeat: the test runs once in setup()
}
