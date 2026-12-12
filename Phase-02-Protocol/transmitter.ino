#include <SPI.h>
#include <LoRa.h>
#include <string.h>

// ===== Logic Circuit Pins =====
#define PIN_EMG  32
#define PIN_HELP 33

// ===== LoRa Pins =====
#define LORA_SCK  18
#define LORA_MISO 19
#define LORA_MOSI 23
#define LORA_SS   5
#define LORA_RST  14
#define LORA_DIO0 26

// ===== ACK Settings =====
const unsigned long ACK_TIMEOUT_MS = 1500;
const int MAX_ATTEMPTS = 3;

char lastState = 'X';
unsigned int messageID = 1;

// ===== Read Logic State =====
char readState() {

  if (digitalRead(PIN_EMG) == HIGH) return 'E';
  if (digitalRead(PIN_HELP) == HIGH) return 'H';

  return 'O';
}

// ===== Convert State to Message Type =====
const char* getMessageType(char state) {

  if (state == 'E') return "EMERGENCY";
  if (state == 'H') return "HELP";

  return "NORMAL";
}

// ===== Wait for Matching ACK =====
bool waitForACK(const char* expectedID) {

  unsigned long startTime = millis();

  while (millis() - startTime < ACK_TIMEOUT_MS) {

    int packetSize = LoRa.parsePacket();

    if (packetSize > 0) {

      char response[80];
      int index = 0;

      while (LoRa.available() && index < sizeof(response) - 1) {
        response[index++] = (char)LoRa.read();
      }

      response[index] = '\0';

      Serial.print("[TX] Received: ");
      Serial.println(response);

      char expectedACK[80];

      snprintf(expectedACK, sizeof(expectedACK),
               "NEXUS|1|ACK|%s|NONE", expectedID);

      if (strcmp(response, expectedACK) == 0) {

        Serial.println("[TX] ACK Confirmed!");
        return true;
      }
    }
  }

  return false;
}

// ===== Send Request with ACK =====
bool sendState(char state) {

  char packet[80];
  char id[5];

  snprintf(id, sizeof(id), "%04u", messageID);

  snprintf(packet, sizeof(packet),
           "NEXUS|1|%s|%s|NONE",
           getMessageType(state), id);

  for (int attempt = 1; attempt <= MAX_ATTEMPTS; attempt++) {

    Serial.print("[TX] Attempt ");
    Serial.print(attempt);
    Serial.print("/");
    Serial.println(MAX_ATTEMPTS);

    LoRa.beginPacket();
    LoRa.print(packet);
    LoRa.endPacket();

    Serial.print("[TX] Sent: ");
    Serial.println(packet);

    if (waitForACK(id)) {

      Serial.println("[TX] Request Delivered Successfully");

      messageID++;

      if (messageID > 9999) {
        messageID = 1;
      }

      return true;
    }

    Serial.println("[TX] ACK Timeout");

    if (attempt < MAX_ATTEMPTS) {
      delay(100);
    }
  }

  Serial.println("[TX] Delivery Failed - No ACK");

  messageID++;

  if (messageID > 9999) {
    messageID = 1;
  }

  return false;
}

// ===== Setup =====
void setup() {

  Serial.begin(115200);

  pinMode(PIN_EMG, INPUT_PULLDOWN);
  pinMode(PIN_HELP, INPUT_PULLDOWN);

  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  while (!LoRa.begin(433E6)) {

    Serial.println("Retrying LoRa init...");
    delay(1000);
  }

  LoRa.setSyncWord(0xF3);

  Serial.println("TX ACK Protocol Ready");
}

// ===== Main Loop =====
void loop() {

  char currentState = readState();

  if (currentState != lastState) {

    delay(30);

    if (readState() == currentState) {

      sendState(currentState);

      lastState = currentState;
    }
  }
}