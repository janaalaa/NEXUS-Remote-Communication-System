#include <SPI.h>
#include <LoRa.h>
#include <string.h>

// ===== LED Pins =====
#define LED_EMG  13
#define LED_HELP 25

// ===== LoRa Pins =====
#define LORA_SCK  18
#define LORA_MISO 19
#define LORA_MOSI 23
#define LORA_SS   5
#define LORA_RST  14
#define LORA_DIO0 26

// ===== Duplicate Detection =====
char lastMessageID[16] = "";

// ===== Control LEDs =====
void setLeds(bool emg, bool help) {
  digitalWrite(LED_EMG, emg ? HIGH : LOW);
  digitalWrite(LED_HELP, help ? HIGH : LOW);
}

// ===== Send ACK =====
void sendACK(const char* id) {

  char packet[80];

  snprintf(packet, sizeof(packet),
           "NEXUS|1|ACK|%s|NONE", id);

  LoRa.beginPacket();
  LoRa.print(packet);
  LoRa.endPacket();

  Serial.print("[RX] ACK Sent: ");
  Serial.println(packet);
}

// ===== Process Message =====
void processPacket(char* packet) {

  char* savePtr;

  char* protocol = strtok_r(packet, "|", &savePtr);
  char* version  = strtok_r(NULL, "|", &savePtr);
  char* type     = strtok_r(NULL, "|", &savePtr);
  char* id       = strtok_r(NULL, "|", &savePtr);
  char* data     = strtok_r(NULL, "|", &savePtr);

  if (protocol == NULL || version == NULL ||
      type == NULL || id == NULL || data == NULL) {

    Serial.println("[RX] Invalid packet structure");
    return;
  }

  if (strcmp(protocol, "NEXUS") != 0 ||
      strcmp(version, "1") != 0 ||
      strlen(id) != 4) {

    Serial.println("[RX] Invalid packet");
    return;
  }

  // Accept only actual requests
  if (strcmp(type, "EMERGENCY") != 0 &&
      strcmp(type, "HELP") != 0 &&
      strcmp(type, "NORMAL") != 0) {

    Serial.println("[RX] Unsupported message type");
    return;
  }

  Serial.println("\n[RX] Valid Packet");

  Serial.print("Type: ");
  Serial.println(type);

  Serial.print("ID: ");
  Serial.println(id);

  // ===== Duplicate Detection =====
  if (strcmp(id, lastMessageID) == 0) {

    Serial.println("[RX] Duplicate Request - Not Processed");

    // Send ACK again because the previous ACK may have been lost
    sendACK(id);

    return;
  }

  // Save ID
  strncpy(lastMessageID, id, sizeof(lastMessageID) - 1);
  lastMessageID[sizeof(lastMessageID) - 1] = '\0';

  // ===== Process Request =====
  if (strcmp(type, "EMERGENCY") == 0) {

    setLeds(true, false);
    Serial.println("[RX] EMERGENCY ACTIVATED");
  }

  else if (strcmp(type, "HELP") == 0) {

    setLeds(false, true);
    Serial.println("[RX] HELP REQUESTED");
  }

  else if (strcmp(type, "NORMAL") == 0) {

    setLeds(false, false);
    Serial.println("[RX] System Normal");
  }

  // Send ACK after processing
  sendACK(id);
}

// ===== Setup =====
void setup() {

  Serial.begin(115200);

  pinMode(LED_EMG, OUTPUT);
  pinMode(LED_HELP, OUTPUT);

  setLeds(false, false);

  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  while (!LoRa.begin(433E6)) {

    Serial.println("Retrying RX LoRa init...");
    delay(1000);
  }

  LoRa.setSyncWord(0xF3);

  Serial.println("RX ACK Protocol Ready");
}

// ===== Main Loop =====
void loop() {

  int packetSize = LoRa.parsePacket();

  if (packetSize > 0) {

    char packet[80];
    int index = 0;

    while (LoRa.available() && index < sizeof(packet) - 1) {

      packet[index++] = (char)LoRa.read();
    }

    packet[index] = '\0';

    Serial.print("[RX] Raw Packet: ");
    Serial.println(packet);

    processPacket(packet);
  }
}