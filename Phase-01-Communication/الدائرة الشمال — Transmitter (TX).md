الدائرة الشمال — Transmitter (TX)
#include <SPI.h>
#include <LoRa.h>

// ===== دبابيس دائرة اللوجيك =====
#define PIN_EMG  32
#define PIN_HELP 33

// ===== دبابيس LoRa =====
#define LORA_SCK  18
#define LORA_MISO 19
#define LORA_MOSI 23
#define LORA_SS   5
#define LORA_RST  14
#define LORA_DIO0 26

const unsigned long HEARTBEAT_MS = 1000;

char lastState = 'X';
unsigned long lastSendMs = 0;

// قراءة الحالة من دائرة اللوجيك
char readState() {
  if (digitalRead(PIN_EMG) == HIGH)  return 'E';
  if (digitalRead(PIN_HELP) == HIGH) return 'H';
  return 'O';
}

// إرسال الحالة
void sendState(char cmd, int repeats) {
  for (int i = 0; i < repeats; i++) {
    LoRa.beginPacket();
    LoRa.write(cmd);
    LoRa.endPacket();

    if (i < repeats - 1) delay(40);
  }

  Serial.print("[TX] Sent: ");
  Serial.println(cmd);
}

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
  Serial.println("TX Ready");
}

void loop() {
  char state = readState();

  if (state != lastState) {
    delay(30);

    if (readState() == state) {
      sendState(state, 2);
      lastState = state;
      lastSendMs = millis();
    }

  } else if (millis() - lastSendMs >= HEARTBEAT_MS) {
    sendState(lastState, 1);
    lastSendMs = millis();
  }
}