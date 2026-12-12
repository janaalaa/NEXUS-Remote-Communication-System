# Phase 05 - Location Sharing

## Overview
This phase extends the NEXUS communication system by adding GPS location data to transmitted requests.

The transmitter sends the request type, message ID, and GPS coordinates through LoRa. The receiver validates incoming packets, detects duplicates, stores new requests, and displays the request information and location on the OLED.

## Features
- GPS location acquisition using TinyGPSPlus.
- Sending latitude and longitude with Emergency and Help requests.
- LoRa communication with ACK confirmation and retry mechanism.
- Packet validation.
- LRU Cache for duplicate detection (capacity: 4 messages).
- OLED display for request type, ID, and GPS location.
- MicroSD storage for received requests.
- Emergency and Help LED indicators.

## Hardware
- ESP32 DevKit V1 (Transmitter and Receiver).
- LoRa SX1278 433MHz modules.
- NEO-6M GPS module.
- 0.96" OLED Display (128x64, I2C).
- MicroSD Card Module.
- Emergency and Help LEDs.

## Project Files
- `Transmitter.ino` – GPS data acquisition and transmission.
- `Receiver.ino` – Packet validation, duplicate detection, OLED display, and MicroSD storage.
- `# Phase 05 – Location Sharing.md` – Phase documentation.
- `Screenshots/` – Simulation screenshots.