# NEXUS – Emergency Communication System

An ESP32-based emergency communication system designed to transmit emergency and assistance requests using LoRa wireless communication, share GPS location data, and display received requests through a local base station and web dashboard.

## 1. Project Overview

NEXUS is designed to provide an alternative communication method for situations where conventional communication infrastructure may be unavailable or unreliable.

The system allows a user to send emergency or help requests from a transmitter device to a receiver (base station) using LoRa technology.

The receiver processes incoming requests, identifies their type, retrieves location information, stores request records, and displays the received information through an OLED screen and a web-based dashboard.

## 2. Key Features

- **LoRa Communication:** Wireless communication between ESP32 transmitter and receiver.
- **Emergency Requests:** Transmission of emergency notifications.
- **Help Requests:** Sending assistance requests.
- **GPS Location Sharing:** Integration with the NEO-6M GPS module.
- **ACK Mechanism:** Receiver acknowledgment for successfully received messages.
- **Automatic Retransmission:** Retry mechanism when an expected acknowledgment is not received.
- **Duplicate Detection:** LRU Cache to prevent repeated processing of messages.
- **OLED Display:** Local display of received requests and system status.
- **MicroSD Storage:** Logging of received requests.
- **Web Dashboard:** Monitoring requests and viewing their locations on an interactive map.

## 3. System Architecture

NEXUS consists of two main hardware units and a monitoring interface.

### A. Transmitter (TX)

The transmitter is responsible for:
- Reading the user's request state.
- Collecting GPS coordinates.
- Creating structured NEXUS packets.
- Sending packets through LoRa.
- Waiting for acknowledgments.
- Retrying transmission when necessary.

### B. Receiver / Base Station (RX)

The receiver is responsible for:
- Receiving LoRa packets.
- Validating and parsing incoming messages.
- Detecting duplicate messages.
- Processing emergency and help requests.
- Displaying information on the OLED.
- Logging requests to the microSD card.
- Sending acknowledgment packets to the transmitter.

### C. Web Dashboard

The dashboard provides a monitoring interface using:
- Python and Flask for the backend.
- HTML and CSS for the interface.
- JavaScript for dynamic updates.
- Leaflet.js for interactive maps.

The dashboard is designed to display request information, system status, and GPS locations.

## 4. Hardware Components

| Component | Purpose |
|---|---|
| ESP32 DevKit V1 × 2 | Transmitter and receiver controllers |
| LoRa SX1278 Ra-02 × 2 | Wireless communication |
| NEO-6M GPS | Location acquisition |
| 0.96-inch OLED Display | Local request visualization |
| MicroSD Card Module | Request logging |
| LEDs | Visual status indication |
| Logic Gates | Hardware request-priority logic |

## 5. Software and Technologies

| Technology | Usage |
|---|---|
| C++ / Arduino | ESP32 firmware |
| LoRa Library | Wireless communication |
| TinyGPSPlus | GPS data processing |
| Adafruit SSD1306 | OLED display integration |
| Python | Dashboard backend and event processing |
| Flask | Web application |
| PySerial | Serial communication with ESP32 |
| HTML / CSS / JavaScript | Dashboard frontend |
| Leaflet.js | Interactive location map |
| Wokwi | Hardware simulation |
| Git / GitHub | Version control and documentation |

## 6. Communication Protocol

NEXUS uses a structured packet format:

```text
NEXUS|VERSION|TYPE|MESSAGE_ID|DATA
```

Example:

```text
NEXUS|1|EMERGENCY|0001|LAT:30.044420,LON:31.235712
```

Supported message types:

- `EMERGENCY`
- `HELP`
- `NORMAL`
- `ACK`

The protocol includes message identification, acknowledgment handling, retransmission, and duplicate detection.

For further details, see the communication protocol documentation.

## 7. Development Phases

The project is organized into six development phases:

| Phase | Description |
|---|---|
| Phase 01 – Communication | Establishing LoRa communication between ESP32 devices |
| Phase 02 – Protocol | Implementing structured packets and message handling |
| Phase 03 – OLED | Integrating the OLED display |
| Phase 04 – Base Station Processing | Implementing packet processing, ACK, retry, duplicate detection, and storage |
| Phase 05 – Location Sharing | Integrating GPS coordinates into transmitted messages |
| Phase 06 – Dashboard | Developing the Flask-based monitoring dashboard and interactive map |

## 8. Current Development Status

The software development has progressed through all six phases.

The system has been developed and tested through simulation, including communication, protocol handling, GPS integration, request processing, and dashboard functionality.

Physical hardware integration and end-to-end testing are the next steps.

The dashboard currently uses test request data; live serial integration with the physical receiver is planned.

## 9. Running the Dashboard

Navigate to the dashboard directory:

```bash
cd Phase-06-Dashboard
```

Create a virtual environment:

```bash
python -m venv venv
```

Activate it on Windows:

```powershell
.\venv\Scripts\Activate.ps1
```

Install the required packages:

```bash
pip install -r requirements.txt
```

Run the application:

```bash
python app.py
```

Open the dashboard in your browser:

```text
http://127.0.0.1:5000
```

## 10. Repository Structure

```text
NEXUS/
│
├── README.md
├── .gitignore
│
├── Components/
├── docs/
├── Logic-Design/
├── Team/
│
├── Phase-01-Communication/
├── Phase-02-Protocol/
├── Phase-03-OLED/
├── Phase-04-Base-Station-Processing/
├── Phase-05-Location-Sharing/
│
└── Phase-06-Dashboard/
    ├── app.py
    ├── event_parser.py
    ├── requirements.txt
    ├── templates/
    └── static/
```

## 11. Project Goal

The main goal of NEXUS is to explore how embedded systems, wireless communication, GPS technology, and software monitoring can work together to provide a practical emergency communication solution.

---

**Project Name:** NEXUS
**Project Type:** Embedded Systems & Software Integration
**Communication Technology:** LoRa
**Controllers:** ESP32
