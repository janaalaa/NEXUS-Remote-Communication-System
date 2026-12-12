Transmitter.ino

#include <SPI.h>
#include <LoRa.h>
#include <string.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include <TinyGPSPlus.h>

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

// ===== GPS Settings =====
#define GPS_RX 16
#define GPS_TX 17

HardwareSerial GPS(2);
TinyGPSPlus gps;

// ===== ACK Settings =====
const unsigned long ACK_TIMEOUT_MS = 1500;
const int MAX_ATTEMPTS = 3;

char lastState = 'X';
unsigned int messageID = 1;

// ===== GPS Display Tracking =====
double lastLat = 0;
double lastLng = 0;
bool firstLocation = true;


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


// ===== Increase Message ID =====
void updateMessageID() {

  messageID++;

  if (messageID > 9999) {
    messageID = 1;
  }
}


// ===== Read GPS Data =====
void readGPS() {

  while (GPS.available()) {
    gps.encode(GPS.read());
  }
}


// ===== Print GPS Only When Location Changes =====
void printGPSLocation() {

  if (!gps.location.isValid()) {
    return;
  }

  double currentLat = gps.location.lat();
  double currentLng = gps.location.lng();

  if (firstLocation ||
      currentLat != lastLat ||
      currentLng != lastLng) {

    Serial.print("[GPS] Latitude: ");
    Serial.println(currentLat, 6);

    Serial.print("[GPS] Longitude: ");
    Serial.println(currentLng, 6);

    lastLat = currentLat;
    lastLng = currentLng;

    firstLocation = false;
  }
}


// ===== Wait for Matching ACK =====
bool waitForACK(const char* expectedID) {

  unsigned long startTime = millis();

  while (millis() - startTime < ACK_TIMEOUT_MS) {

    readGPS();
    printGPSLocation();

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

      snprintf(
        expectedACK,
        sizeof(expectedACK),
        "NEXUS|1|ACK|%s|NONE",
        expectedID
      );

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

  char packet[128];
  char id[5];

  snprintf(id, sizeof(id), "%04u", messageID);

  // Read latest GPS data
  readGPS();

  char locationData[64];

  if (gps.location.isValid()) {

    snprintf(
      locationData,
      sizeof(locationData),
      "LAT:%.6f,LON:%.6f",
      gps.location.lat(),
      gps.location.lng()
    );

  } else {

    strcpy(locationData, "NO_GPS");
  }

  snprintf(
    packet,
    sizeof(packet),
    "NEXUS|1|%s|%s|%s",
    getMessageType(state),
    id,
    locationData
  );

  Serial.print("[GPS] Location Data: ");
  Serial.println(locationData);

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

      updateMessageID();

      return true;
    }

    Serial.println("[TX] ACK Timeout");

    if (attempt < MAX_ATTEMPTS) {
      delay(100);
    }
  }

  Serial.println("[TX] Delivery Failed - No ACK");

  updateMessageID();

  return false;
}


// ===== Setup =====
void setup() {

  Serial.begin(115200);

  GPS.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);

  Serial.println("[GPS] UART2 Initialized");

  pinMode(PIN_EMG, INPUT_PULLDOWN);
  pinMode(PIN_HELP, INPUT_PULLDOWN);

  SPI.begin(
    LORA_SCK,
    LORA_MISO,
    LORA_MOSI,
    LORA_SS
  );

  LoRa.setPins(
    LORA_SS,
    LORA_RST,
    LORA_DIO0
  );

  while (!LoRa.begin(433E6)) {

    Serial.println("Retrying LoRa init...");

    delay(1000);
  }

  LoRa.setSyncWord(0xF3);

  Serial.println("TX GPS + ACK Protocol Ready");
}


// ===== Main Loop =====
void loop() {

  readGPS();

  printGPSLocation();

  char currentState = readState();

  if (currentState != lastState) {

    delay(30);

    if (readState() == currentState) {

      sendState(currentState);

      lastState = currentState;
    }
  }
}