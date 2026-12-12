# NEXUS – Software Architecture

## 1. Overview

The NEXUS software architecture is divided into two main embedded software components and a web-based dashboard:

- Transmitter Firmware
- Receiver Firmware
- Web Dashboard

Each component has a specific responsibility within the system.

## 2. Transmitter Firmware

The transmitter firmware runs on the ESP32 transmitter board.

Its main responsibilities include:

### 2.1 Input Processing

- Reads Emergency and Help signals from the logic circuit.
- Determines the active request type.
- Applies Emergency priority when both inputs are active.
- Avoids unnecessary repeated transmissions for unchanged states.

### 2.2 GPS Data Acquisition

The firmware uses the TinyGPSPlus library to process GPS data received through UART.

It extracts latitude and longitude when valid location information is available.

If valid coordinates are unavailable, the packet uses the `NO_GPS` value.

### 2.3 Packet Generation

The transmitter creates structured packets using the NEXUS communication protocol.

Packet format:

```text
NEXUS|1|TYPE|ID|DATA
```

Where:

- `NEXUS` identifies the protocol.
- `1` represents the protocol version.
- `TYPE` identifies the request type.
- `ID` is the unique message identifier.
- `DATA` contains the request data, such as GPS coordinates.

### 2.4 Transmission and ACK Handling

The transmitter:

- Sends packets through the LoRa module.
- Waits for an acknowledgement.
- Retries transmission when an ACK is not received.
- Stops retrying after the configured maximum number of attempts.

Current configuration:

| Parameter | Value |
|---|---:|
| ACK Timeout | 1500 ms |
| Maximum Attempts | 3 |

## 3. Receiver Firmware

The receiver firmware runs on the ESP32 base station.

It handles incoming communication and request processing.

### 3.1 Packet Reception and Validation

The receiver listens for LoRa packets and validates:

- Protocol identifier.
- Protocol version.
- Message type.
- Message ID format.
- Packet field lengths.

Invalid packets are rejected.

### 3.2 Duplicate Detection

The receiver uses an LRU (Least Recently Used) cache to track recently processed message identifiers.

The cache has a capacity of four entries.

Its purpose is to:

- Identify previously processed requests.
- Prevent duplicate requests from being processed or stored again.
- Maintain a limited history of recent message IDs.

Duplicate packets can still receive an ACK so that the transmitter does not continue unnecessary retransmissions.

### 3.3 Acknowledgement Handling

After receiving a valid request, the receiver sends an ACK containing the corresponding message ID.

ACK format:

```text
NEXUS|1|ACK|ID|NONE
```

This allows the transmitter to identify which request was acknowledged.

### 3.4 Output and Storage Management

The receiver firmware also manages:

- OLED display updates.
- Emergency and Help LED indicators.
- Saving received requests to the microSD card.
- Displaying available GPS coordinates.

## 4. Web Dashboard Software

The dashboard is developed as a separate web application.

### 4.1 Backend – Python Flask

The Flask application provides the dashboard interface and API endpoints.

Current endpoints include:

| Endpoint | Purpose |
|---|---|
| `/` | Serves the dashboard page |
| `/api/requests` | Returns request information |
| `/api/status` | Returns system status |

The current backend uses demonstration data.

### 4.2 Frontend

The frontend uses:

- HTML for page structure.
- CSS for styling and layout.
- JavaScript for dynamic updates and interaction.
- Leaflet for map visualization.

The JavaScript frontend periodically requests updated information from the Flask API.

### 4.3 Event Parser

The `event_parser.py` module is designed to process structured event messages.

It supports messages using the `NEXUS_EVENT:` prefix followed by JSON data.

This parser is part of the planned integration between the receiver's serial output and the dashboard.

**Current limitation:** The parser is not yet connected to the live receiver serial stream.

## 5. Software Technologies and Libraries

| Technology / Library | Purpose |
|---|---|
| Arduino C++ | ESP32 firmware development |
| SPI | LoRa and microSD communication |
| UART | GPS communication |
| I2C | OLED communication |
| TinyGPSPlus | GPS data parsing |
| LoRa Library | LoRa communication |
| Adafruit SSD1306 | OLED display control |
| Adafruit GFX | Display graphics |
| Python | Dashboard backend |
| Flask | Web application and API |
| PySerial | Planned serial communication |
| JavaScript | Dashboard interaction |
| Leaflet | Map visualization |

## 6. Software Development Phases

The software was developed incrementally:

1. Initial communication and input logic testing.
2. Structured packet communication and ACK handling.
3. OLED display integration.
4. Base station processing and duplicate detection.
5. GPS location acquisition and transmission.
6. Web dashboard development.

## 7. Current Implementation Status

| Component | Status |
|---|---|
| Transmitter firmware | Implemented |
| Receiver firmware | Implemented |
| LoRa protocol | Implemented |
| ACK and retransmission | Implemented |
| Duplicate detection | Implemented |
| OLED integration | Implemented |
| GPS integration | Implemented |
| microSD storage | Implemented in firmware |
| Flask dashboard | Implemented with demonstration data |
| Live ESP32 serial integration | Planned |
| Complete physical end-to-end testing | Requires validation |

## 8. Future Software Improvements

Potential future improvements include:

- Connecting the dashboard to the receiver through USB serial communication.
- Standardizing receiver event messages for dashboard integration.
- Adding persistent request history to the dashboard backend.
- Improving error handling and connection monitoring.
- Performing complete end-to-end testing with physical hardware.
