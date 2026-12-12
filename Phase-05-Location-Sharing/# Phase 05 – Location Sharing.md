# Phase 05 – Location Sharing

## 1. Overview

Phase 05 introduces GPS-based location sharing to the NEXUS Emergency Communication System.

The main objective is to allow the transmitter unit to obtain its geographical coordinates, attach them to emergency or help requests, and transmit them to the receiver using LoRa communication.

The receiver then processes the location data, displays it on the OLED screen, and stores it in the MicroSD card alongside the received request.

This phase extends NEXUS from a basic emergency notification system into a location-aware emergency communication system.

---

## 2. Hardware and Software Components

### Hardware Components

- ESP32 DevKit V1 – Transmitter
- ESP32 DevKit V1 – Receiver
- NEO-6M GPS Module
- SX1278 LoRa Modules (433 MHz)
- OLED Display (128x64, I2C)
- MicroSD Card Module

### Software Components

- Arduino Framework
- TinyGPSPlus Library
- LoRa Library
- Adafruit SSD1306 Library
- Adafruit GFX Library
- SD Library
- SPI and Wire Libraries

---

## 3. System Architecture

The GPS module is connected to the Transmitter ESP32.

The communication process works as follows:

1. The GPS module receives satellite navigation data.
2. The Transmitter ESP32 reads the GPS data through UART.
3. TinyGPSPlus parses the NMEA sentences.
4. The system extracts latitude and longitude.
5. The coordinates are attached to the existing NEXUS packet.
6. The packet is transmitted through LoRa.
7. The Receiver ESP32 receives and validates the packet.
8. The receiver extracts the location information.
9. The OLED displays the received coordinates.
10. The MicroSD card stores the request and its location.
11. The receiver sends an ACK to confirm successful reception.

---

## 4. GPS Configuration

The NEO-6M GPS module communicates with the Transmitter ESP32 using UART2.

### Pin Connections

| GPS Module | ESP32 Transmitter |
|---|---|
| VCC | Appropriate supply |
| GND | GND |
| TX | GPIO 16 (RX2) |
| RX | GPIO 17 (TX2) |

### GPS Software Configuration

The TinyGPSPlus library is used to decode the GPS module's NMEA data.

The transmitter continuously reads incoming GPS data and checks whether a valid location is available.

The extracted coordinates are:

- Latitude
- Longitude

The system prints the location to the Serial Monitor when a valid fix is first obtained or when the coordinates change.

---

## 5. Packet Structure Modification

The existing NEXUS communication protocol was extended to carry GPS coordinates.

### Previous Packet Format

`NEXUS|1|TYPE|0001|NONE`

### Updated Packet Format

`NEXUS|1|TYPE|0002|LAT:38.889470,LON:-77.035230`

### Packet Fields

| Field | Description |
|---|---|
| NEXUS | Protocol identifier |
| 1 | Protocol version |
| TYPE | Request type |
| 0002 | Unique message ID |
| LAT | GPS latitude |
| LON | GPS longitude |

The existing request types remain unchanged:

- NORMAL
- EMERGENCY
- HELP

### GPS Unavailable Case

If a valid GPS location is not available when a request is sent, the transmitter uses:

`NEXUS|1|EMERGENCY|0002|NO_GPS`

This allows the system to identify requests received without valid GPS coordinates.

---

## 6. Receiver Processing

The receiver was updated to handle the location data without changing the main communication protocol.

After receiving a packet, the receiver:

1. Extracts the protocol fields.
2. Validates the packet structure.
3. Checks the request type and message ID.
4. Performs duplicate detection using the LRU Cache.
5. Saves new valid requests to the MicroSD card.
6. Updates the OLED display.
7. Activates the corresponding LED.
8. Sends an ACK to the transmitter.

The existing duplicate detection and request processing mechanisms remain functional.

---

## 7. OLED Location Display

The OLED screen was modified to display the received GPS coordinates for EMERGENCY and HELP requests.

### Example Display

```text
NEXUS SYSTEM
----------------
EMERGENCY
ID: 0002
LAT:38.889470
LON:-77.035230
```

If GPS coordinates are unavailable, the screen displays:

`Location: NO GPS`

The NORMAL request continues to display the existing SYSTEM NORMAL screen.

---

## 8. MicroSD Storage Integration

The existing MicroSD logging system was extended to store GPS coordinates automatically.

The receiver saves the complete request data field, including the location information.

### Example Stored Record

```text
ID: 0002 | TYPE: EMERGENCY | DATA: LAT:38.889470,LON:-77.035230
```

If GPS is unavailable:

```text
ID: 0003 | TYPE: EMERGENCY | DATA: NO_GPS
```

This allows the system to maintain a record of emergency requests together with their available location information.

---

## 9. Testing and Verification

The following tests were performed in the simulation:

| Test | Expected Result | Status |
|---|---|---|
| GPS initialization | GPS UART starts successfully | PASS |
| GPS data parsing | Valid coordinates are extracted | PASS |
| Location packet creation | Coordinates are added to the NEXUS packet | PASS |
| LoRa transmission | Location packet reaches the receiver | PASS |
| Packet validation | Receiver accepts valid packets | PASS |
| OLED display | Latitude and longitude appear on screen | PASS |
| MicroSD logging | Request and coordinates are stored | PASS |
| ACK response | Receiver confirms packet reception | PASS |
| Duplicate detection | Duplicate requests are not processed again | PASS |
| Existing LED control | Emergency and Help LEDs work correctly | PASS |

---

## 10. Important Implementation Notes

- GPS communication uses UART2 on the transmitter.
- LoRa communication remains responsible for transmitting requests and location data.
- The ACK packet format has not changed.
- The existing LRU Cache and MicroSD logging mechanisms were preserved.
- GPS coordinates are currently demonstrated using the NEO-6M module in the simulation.
- The displayed coordinates are simulation data and do not represent a real emergency location.
- Physical GPS integration and real-world radio operation require separate hardware testing.

---

## 11. Phase Result

Phase 05 successfully integrated GPS-based location sharing into the NEXUS communication system.

The transmitter can obtain GPS coordinates and include them in emergency requests. The receiver can extract the coordinates, display them on the OLED screen, and store them on the MicroSD card.

This phase adds location awareness while preserving the existing communication reliability, request handling, duplicate detection, and acknowledgment mechanisms.

**Phase 05 – COMPLETED (Simulation).**