# Phase 01 - Communication Test

## Components
- 2 ESP32 DevKit V1
- 2 LoRa SX1278 Modules
- 1 Red LED (Emergency)
- 1 Yellow LED (Help)

## Test Results
- [x] LoRa Initialization
- [x] Emergency Transmission (E)
- [x] Help Transmission (H)
- [x] Normal State (O)
- [x] LED Mapping
- [x] Link Loss Test

## Status
Simulation Test: PASSED

### OLED Integration: PASSED

- OLED Initialization: PASSED
- NEXUS Startup Screen: PASSED
- System Normal Display: PASSED
- Emergency Request Display: PASSED
- Help Request Display: PASSED
- Request ID Display: PASSED
- OLED and LoRa Integration: PASSED

Display: SSD1306 OLED
Resolution: 128x64
Communication: I2C
I2C Address: 0x3C