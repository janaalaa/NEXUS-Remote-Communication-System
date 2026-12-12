الدائرة اليمين — Receiver (RX)

#include <SPI.h>
#include <LoRa.h>

// LED Pins
#define LED_EMG  13
#define LED_HELP 25

// LoRa Pins
#define LORA_SCK   18
#define LORA_MISO  19
#define LORA_MOSI  23
#define LORA_SS    5
#define LORA_RST   14
#define LORA_DIO0  26

const unsigned long LINK_TIMEOUT_MS = 4000;

unsigned long lastRxMs = 0;
bool linkUp = false;

void setLeds(bool emg, bool help) {
  digitalWrite(LED_EMG, emg ? HIGH : LOW);
  digitalWrite(LED_HELP, help ? HIGH : LOW);
}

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
  Serial.println("RX Ready");
}

void loop() {
  int packetSize = LoRa.parsePacket();

  if (packetSize > 0) {
    char cmd = 0;

    while (LoRa.available()) {
      cmd = (char)LoRa.read();
    }

    if (cmd == 'E' || cmd == 'H' || cmd == 'O') {
      lastRxMs = millis();
      linkUp = true;

      Serial.print("[RX] Received: ");
      Serial.println(cmd);

      if (cmd == 'E')
        setLeds(true, false);

      else if (cmd == 'H')
        setLeds(false, true);

      else
        setLeds(false, false);
    }
  }

  // Failsafe
  if (linkUp && millis() - lastRxMs > LINK_TIMEOUT_MS) {
    linkUp = false;
    setLeds(false, false);

    Serial.println("[RX] Link lost - LEDs off");
  }
}
