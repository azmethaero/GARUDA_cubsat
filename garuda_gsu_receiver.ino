#include <SPI.h>
#include <LoRa.h>

// Example pin map for a classic ESP32. Change to match your wiring.
#define LORA_SCK   18
#define LORA_MISO  19
#define LORA_MOSI  23
#define LORA_SS     5
#define LORA_RST   14
#define LORA_DIO0   2

void setup() {
  Serial.begin(115200);
  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  // Set this to the frequency used by your transmitter and allowed locally.
  if (!LoRa.begin(433E6)) {
    Serial.println("{"error":"LoRa init failed"}");
    while (true) delay(100);
  }
  LoRa.setSpreadingFactor(7);
  LoRa.setSignalBandwidth(125E3);
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize <= 0) return;

  String payload;
  while (LoRa.available()) {
    payload += (char)LoRa.read();
  }

  Serial.print(payload);
  Serial.print(",");
  Serial.print(LoRa.packetRssi());
  Serial.print(",");
  Serial.print(LoRa.packetSnr(), 1);
  Serial.print(",");
  Serial.println(packetSize);
}