Receiver.ino
#include <SPI.h>
#include <LoRa.h>
#include <string.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SD.h>

// ==========================================
// 1. HARDWARE CONFIGURATION
// ==========================================

// LED Pins
#define LED_EMG  13
#define LED_HELP 25

// LoRa Pins
#define LORA_SCK  18
#define LORA_MISO 19
#define LORA_MOSI 23
#define LORA_SS   5
#define LORA_RST  14
#define LORA_DIO0 26

// MicroSD Pin
#define SD_CS 27

// OLED Settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

bool oledReady = false;
bool sdReady = false;


// ==========================================
// 2. LRU CACHE CONFIGURATION
// ==========================================

#define CACHE_SIZE 4

char messageCache[CACHE_SIZE][5];

int cacheCount = 0;


// ==========================================
// 3. LED CONTROL
// ==========================================

void setLeds(bool emg, bool help) {

  digitalWrite(LED_EMG, emg ? HIGH : LOW);

  digitalWrite(LED_HELP, help ? HIGH : LOW);
}


// ==========================================
// 4. OLED DISPLAY FUNCTIONS
// ==========================================

void showNormalScreen() {

  if (!oledReady) return;

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(25, 5);
  display.println("NEXUS SYSTEM");

  display.drawLine(0, 18, 127, 18, SSD1306_WHITE);

  display.setTextSize(2);

  display.setCursor(10, 29);
  display.println("SYSTEM");

  display.setCursor(10, 48);
  display.println("NORMAL");

  display.display();
}


// ===== Display Request + GPS Location =====

void showRequestScreen(
  const char* title,
  const char* id,
  const char* data
) {

  if (!oledReady) return;

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // System Header
  display.setCursor(25, 0);
  display.println("NEXUS SYSTEM");

  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  // Request Type
  display.setCursor(0, 15);
  display.println(title);

  // Message ID
  display.setCursor(0, 27);
  display.print("ID: ");
  display.println(id);

  // GPS Location
  if (strcmp(data, "NO_GPS") == 0) {

    display.setCursor(0, 43);
    display.println("Location: NO GPS");

  }

  else {

    char location[64];

    strncpy(location, data, sizeof(location) - 1);

    location[sizeof(location) - 1] = '\0';

    char* longitude = strchr(location, ',');

    if (longitude != NULL) {

      *longitude = '\0';

      longitude++;

      display.setCursor(0, 41);
      display.println(location);

      display.setCursor(0, 53);
      display.println(longitude);

    }

    else {

      display.setCursor(0, 43);
      display.println("Invalid Location");

    }
  }

  display.display();
}


// ==========================================
// 5. OLED INITIALIZATION
// ==========================================

void setupDisplay() {

  Wire.begin(21, 22);

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        SCREEN_ADDRESS
      )) {

    Serial.println("[OLED] Initialization Failed");

    oledReady = false;

    return;
  }

  oledReady = true;

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(15, 20);
  display.println("NEXUS");

  display.setTextSize(1);
  display.setCursor(25, 45);
  display.println("Initializing...");

  display.display();

  Serial.println("[OLED] Display Ready");

  showNormalScreen();
}


// ==========================================
// 6. MICROSD INITIALIZATION
// ==========================================

void setupSD() {

  Serial.println("[SD] Initializing...");

  // Make sure LoRa is not selected
  digitalWrite(LORA_SS, HIGH);

  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);

  if (!SD.begin(SD_CS)) {

    Serial.println("[SD] Initialization Failed!");

    sdReady = false;

    return;
  }

  sdReady = true;

  Serial.println("[SD] Card Initialized Successfully");

  // Create or open the storage file
  if (!SD.exists("/requests.txt")) {

    File file = SD.open("/requests.txt", FILE_WRITE);

    if (file) {

      file.println("NEXUS - Request Storage");
      file.println("----------------------");

      file.close();

      Serial.println("[SD] Storage File Created");
    }

    else {

      Serial.println("[SD] File Creation Failed!");
    }
  }

  else {

    Serial.println("[SD] Storage File Already Exists");
  }
}


// ==========================================
// 7. MICROSD MESSAGE STORAGE
// ==========================================

void saveRequestToSD(
  const char* type,
  const char* id,
  const char* data
) {

  if (!sdReady) {

    Serial.println("[SD] Storage Unavailable");

    return;
  }

  // Make sure LoRa is not selected
  digitalWrite(LORA_SS, HIGH);

  File file = SD.open("/requests.txt", FILE_APPEND);

  if (!file) {

    Serial.println("[SD] Failed to Open File");

    return;
  }

  // Write received request
  file.print("ID: ");
  file.print(id);

  file.print(" | TYPE: ");
  file.print(type);

  file.print(" | DATA: ");
  file.println(data);

  file.close();

  Serial.print("[SD] Request Saved: ");

  Serial.println(id);
}


// ==========================================
// 8. PACKET PARSING & VALIDATION
// ==========================================

bool parseAndValidatePacket(
  char* packet,
  char* typeOut,
  char* idOut,
  char* dataOut
) {

  char* savePtr;

  char* protocol = strtok_r(packet, "|", &savePtr);
  char* version  = strtok_r(NULL, "|", &savePtr);
  char* type     = strtok_r(NULL, "|", &savePtr);
  char* id       = strtok_r(NULL, "|", &savePtr);
  char* data     = strtok_r(NULL, "|", &savePtr);

  if (
    protocol == NULL ||
    version == NULL ||
    type == NULL ||
    id == NULL ||
    data == NULL
  ) {

    Serial.println("[RX] Invalid packet structure");

    return false;
  }

  if (
    strcmp(protocol, "NEXUS") != 0 ||
    strcmp(version, "1") != 0 ||
    strlen(id) != 4
  ) {

    Serial.println("[RX] Invalid packet");

    return false;
  }

  for (int i = 0; i < 4; i++) {

    if (id[i] < '0' || id[i] > '9') {

      Serial.println("[RX] Invalid Message ID");

      return false;
    }
  }

  if (
    strcmp(type, "EMERGENCY") != 0 &&
    strcmp(type, "HELP") != 0 &&
    strcmp(type, "NORMAL") != 0
  ) {

    Serial.println("[RX] Unsupported message type");

    return false;
  }

  if (
    strlen(type) >= 16 ||
    strlen(data) >= 64
  ) {

    Serial.println("[RX] Data too long");

    return false;
  }

  strcpy(typeOut, type);

  strcpy(idOut, id);

  strcpy(dataOut, data);

  return true;
}


// ==========================================
// 9. LRU CACHE FUNCTIONS
// ==========================================

bool checkDuplicateAndUpdateCache(const char* id) {

  int foundIndex = -1;

  for (int i = 0; i < cacheCount; i++) {

    if (strcmp(messageCache[i], id) == 0) {

      foundIndex = i;

      break;
    }
  }

  if (foundIndex != -1) {

    Serial.println("[CACHE] Duplicate Found");

    char temp[5];

    strcpy(temp, messageCache[foundIndex]);

    for (int i = foundIndex; i > 0; i--) {

      strcpy(messageCache[i], messageCache[i - 1]);
    }

    strcpy(messageCache[0], temp);

    Serial.println("[CACHE] ID moved to MRU position");

    return true;
  }

  Serial.println("[CACHE] New Message ID");

  int lastIndex;

  if (cacheCount < CACHE_SIZE) {

    lastIndex = cacheCount;

    cacheCount++;
  }

  else {

    lastIndex = CACHE_SIZE - 1;

    Serial.println("[CACHE] Least Recently Used ID Removed");
  }

  for (int i = lastIndex; i > 0; i--) {

    strcpy(messageCache[i], messageCache[i - 1]);
  }

  strcpy(messageCache[0], id);

  Serial.println("[CACHE] Current Contents:");

  for (int i = 0; i < cacheCount; i++) {

    Serial.print("Position ");
    Serial.print(i);
    Serial.print(": ");

    Serial.println(messageCache[i]);
  }

  return false;
}


// ==========================================
// 10. ACK TRANSMISSION
// ==========================================

void sendACK(const char* id) {

  char packet[80];

  snprintf(
    packet,
    sizeof(packet),
    "NEXUS|1|ACK|%s|NONE",
    id
  );

  LoRa.beginPacket();

  LoRa.print(packet);

  LoRa.endPacket();

  Serial.print("[RX] ACK Sent: ");

  Serial.println(packet);
}


// ==========================================
// 11. MESSAGE HANDLER
// ==========================================

void processPacket(char* packet) {

  char type[16];

  char id[5];

  char data[64];

  // Step 1: Parse and Validate
  bool valid = parseAndValidatePacket(
    packet,
    type,
    id,
    data
  );

  if (!valid) {

    Serial.println("[RX] Message Rejected");

    return;
  }

  Serial.println("\n[RX] Valid Packet");

  Serial.print("Type: ");
  Serial.println(type);

  Serial.print("ID: ");
  Serial.println(id);

  Serial.print("Data: ");
  Serial.println(data);


  // Step 2: Duplicate Detection
  bool isDuplicate = checkDuplicateAndUpdateCache(id);

  if (isDuplicate) {

    Serial.println("[RX] Duplicate Request - Not Processed");

    sendACK(id);

    return;
  }


  // Step 3: Save New Request to MicroSD
  saveRequestToSD(type, id, data);


  // Step 4: Process Emergency
  if (strcmp(type, "EMERGENCY") == 0) {

    setLeds(true, false);

    Serial.println("[RX] EMERGENCY ACTIVATED");

    showRequestScreen("EMERGENCY", id, data);
  }


  // Step 5: Process Help
  else if (strcmp(type, "HELP") == 0) {

    setLeds(false, true);

    Serial.println("[RX] HELP REQUESTED");

    showRequestScreen("HELP", id, data);
  }


  // Step 6: Process Normal
  else if (strcmp(type, "NORMAL") == 0) {

    setLeds(false, false);

    Serial.println("[RX] System Normal");

    showNormalScreen();
  }


  // Step 7: Send ACK
  sendACK(id);
}


// ==========================================
// 12. SETUP
// ==========================================

void setup() {

  Serial.begin(115200);

  // Configure LEDs
  pinMode(LED_EMG, OUTPUT);

  pinMode(LED_HELP, OUTPUT);

  setLeds(false, false);


  // Initialize SPI
  SPI.begin(
    LORA_SCK,
    LORA_MISO,
    LORA_MOSI,
    LORA_SS
  );


  // Configure LoRa
  LoRa.setPins(
    LORA_SS,
    LORA_RST,
    LORA_DIO0
  );


  // Initialize LoRa FIRST
  while (!LoRa.begin(433E6)) {

    Serial.println("Retrying RX LoRa init...");

    delay(1000);
  }

  LoRa.setSyncWord(0xF3);

  Serial.println("[LoRa] Receiver Ready");


  // Initialize MicroSD
  setupSD();


  // Initialize OLED
  setupDisplay();


  Serial.println("RX Phase 05 - GPS Location Display Ready");

  Serial.print("[CACHE] Capacity: ");

  Serial.println(CACHE_SIZE);
}


// ==========================================
// 13. MAIN LOOP
// ==========================================

void loop() {

  int packetSize = LoRa.parsePacket();

  if (packetSize > 0) {

    char packet[80];

    int index = 0;

    while (
      LoRa.available() &&
      index < sizeof(packet) - 1
    ) {

      packet[index++] = (char)LoRa.read();
    }

    packet[index] = '\0';

    Serial.print("[RX] Raw Packet: ");

    Serial.println(packet);

    processPacket(packet);
  }
}