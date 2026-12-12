<div align="center">

# ⚡ N E X U S

### Emergency Communication System

**When conventional communication is unavailable, NEXUS keeps the connection alive.**

An ESP32-based emergency communication prototype powered by LoRa, GPS, and intelligent request processing.

<br>

![Platform](https://img.shields.io/badge/Platform-ESP32-orange?style=for-the-badge&logo=espressif)
![Communication](https://img.shields.io/badge/Communication-LoRa-blue?style=for-the-badge)
![Language](https://img.shields.io/badge/Firmware-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus)
![Dashboard](https://img.shields.io/badge/Dashboard-Flask-black?style=for-the-badge&logo=flask)
![Status](https://img.shields.io/badge/Development-Prototype-success?style=for-the-badge)

<br>

**ESP32 × LoRa × GPS × OLED × Web Dashboard**

</div>

---

## 🌌 What is NEXUS?

Imagine an emergency situation where internet access or conventional communication networks are unavailable.

How can someone send an emergency request and share their location?

**NEXUS explores one possible solution.**

NEXUS is an embedded communication system designed to transmit emergency and assistance requests between a remote transmitter and a receiving base station using LoRa wireless technology.

The system combines hardware logic, wireless communication, GPS location sharing, request processing, local storage, and a web-based monitoring interface.

> Our goal: Build a communication prototype that connects embedded hardware with real-time emergency monitoring.

---

## 🚀 What Makes NEXUS Special?

<table>
<tr>
<td width="50%" valign="top">

### 📡 Long-Range Communication
Wireless communication between two ESP32 devices using LoRa SX1278 modules.

### 🚨 Emergency Priority
Emergency requests take priority over regular Help requests.

### 📍 GPS Location Sharing
Location coordinates are included in transmitted requests whenever valid GPS data is available.

### 🔁 Reliable Delivery
ACK responses and automatic retransmission help handle communication failures.

</td>
<td width="50%" valign="top">

### 🛡️ Duplicate Detection
An LRU Cache prevents recently processed messages from being processed repeatedly.

### 🖥️ OLED Monitoring
The base station displays incoming request information locally.

### 💾 Local Storage
Received request records are saved to a microSD card.

### 🗺️ Web Dashboard
A Flask-based interface provides request monitoring and interactive map visualization.

</td>
</tr>
</table>

---

## 🏗️ System Architecture

NEXUS consists of three main parts:

- **Transmitter:** Collects requests and sends them wirelessly.
- **Receiver / Base Station:** Processes incoming requests and manages local outputs.
- **Web Dashboard:** Provides a visual monitoring interface.

### How Does It Work?

```mermaid
flowchart TD
    A["👤 User Input"] --> B["⚙️ Logic Circuit"]
    B --> C["ESP32 Transmitter"]
    G["📍 GPS Module"] --> C
    C --> D["📡 LoRa SX1278"]
    D --> E["📡 LoRa SX1278"]
    E --> F["ESP32 Receiver"]
    F --> H["🔍 Packet Validation"]
    H --> I["🛡️ Duplicate Detection"]
    I --> J["📋 Request Processing"]
    J --> K["🖥️ OLED Display"]
    J --> L["🚦 Status LEDs"]
    J --> M["💾 microSD Storage"]
    F -. "ACK Response" .-> C
    N["🌐 Web Dashboard"] -. "Monitoring Interface" .-> O["📊 Request Visualization"]
```

**Important:** The dashboard is currently a separate application using demonstration data. Live serial integration with the physical receiver is planned.

---

## 📡 Communication Workflow

Every request follows a structured communication process.

| Step | Operation | Description |
|:---:|---|---|
| 01 | Input | User activates Emergency or Help |
| 02 | Priority | Logic circuit determines the request |
| 03 | GPS | Transmitter obtains available coordinates |
| 04 | Packet | ESP32 creates a NEXUS message |
| 05 | Transmission | LoRa sends the packet |
| 06 | Validation | Receiver checks the incoming message |
| 07 | Processing | Duplicate detection and request handling |
| 08 | ACK | Receiver acknowledges the request |
| 09 | Output | OLED, LEDs, and microSD are updated |

### Message Priority

| Request | Priority | Meaning |
|---|:---:|---|
| 🔴 EMERGENCY | HIGH | Critical emergency request |
| 🟡 HELP | NORMAL | Assistance request |
| 🟢 NORMAL | IDLE | No active request |

---

## 🔐 NEXUS Communication Protocol

The system uses a structured packet format:

```text
NEXUS|VERSION|TYPE|MESSAGE_ID|DATA
```

### Example Request

```text
NEXUS|1|EMERGENCY|0001|LAT:30.044420,LON:31.235712
```

### Example Acknowledgement

```text
NEXUS|1|ACK|0001|NONE
```

### Protocol Features

- Structured message format.
- Four-digit message identifiers.
- ACK-based delivery confirmation.
- Automatic retransmission.
- Duplicate message detection.
- GPS data transmission.

<details>
<summary><b>⚙️ Current Communication Configuration</b></summary>

| Parameter | Configuration |
|---|---|
| Wireless Module | LoRa SX1278 |
| Frequency | 433 MHz module |
| Protocol Identifier | NEXUS |
| Protocol Version | 1 |
| ACK Timeout | 1500 ms |
| Maximum Attempts | 3 |
| Duplicate Cache | LRU |
| Cache Capacity | 4 entries |

</details>

---

## 🧩 Hardware Components

The NEXUS prototype combines embedded controllers, wireless modules, and electronic components.

| Component | Quantity | Function |
|---|:---:|---|
| ESP32 DevKit V1 | 2 | Transmitter and receiver controllers |
| LoRa SX1278 Ra-02 | 2 | Wireless communication |
| NEO-6M GPS | 1 | Location acquisition |
| 0.96-inch OLED | 1 | Local display |
| microSD Module | 1 | Request logging |
| LEDs | 2 | Request status indication |
| 74HC04 | 1 | NOT logic |
| 74HC08 | 1 | AND logic |

<details>
<summary><b>🔌 Explore Hardware Responsibilities</b></summary>

**Transmitter Unit**
- ESP32
- LoRa module
- GPS module
- Emergency / Help logic inputs

**Receiver Unit**
- ESP32
- LoRa module
- OLED display
- microSD module
- Emergency and Help LEDs

</details>

---

## 💻 Technology Stack

<div align="center">

| Category | Technologies |
|---|---|
| Embedded Development | C++ / Arduino |
| Microcontroller | ESP32 |
| Wireless Communication | LoRa SX1278 |
| GPS Processing | TinyGPSPlus |
| Display | Adafruit SSD1306, Adafruit GFX |
| Hardware Simulation | Wokwi |
| Backend | Python, Flask |
| Frontend | HTML, CSS, JavaScript |
| Maps | Leaflet.js |
| Planned Serial Integration | PySerial |
| Version Control | Git, GitHub |

</div>

---

## 🛠️ Development Journey

NEXUS was developed incrementally through six phases.

```mermaid
flowchart LR
    P1["01<br/>Communication"] --> P2["02<br/>Protocol"]
    P2 --> P3["03<br/>OLED"]
    P3 --> P4["04<br/>Base Station"]
    P4 --> P5["05<br/>GPS Location"]
    P5 --> P6["06<br/>Dashboard"]

    style P6 fill:#14532d,color:#fff,stroke:#22c55e
```

### Development Phases

<details open>
<summary><b>Phase 01 — Communication Test</b></summary>

Initial communication and logic testing between ESP32 devices.

**Focus:** Establishing the foundation of the system.

</details>

<details>
<summary><b>Phase 02 — Communication Protocol</b></summary>

Implementation of structured packets, message types, identifiers, ACK responses, and retransmission.

**Focus:** Organized and reliable message exchange.

</details>

<details>
<summary><b>Phase 03 — OLED Integration</b></summary>

Integration of the OLED display to visualize system status and received requests.

**Focus:** Local monitoring.

</details>

<details>
<summary><b>Phase 04 — Base Station Processing</b></summary>

Implementation of receiver-side request processing and LRU-based duplicate detection.

**Focus:** Efficient request handling.

</details>

<details>
<summary><b>Phase 05 — Location Sharing</b></summary>

GPS integration, location data transmission, and request storage using microSD.

**Focus:** Adding geographical context to emergency requests.

</details>

<details>
<summary><b>Phase 06 — Web Dashboard</b></summary>

Development of a Flask-based dashboard with request statistics, activity monitoring, and interactive map visualization.

**Focus:** A visual monitoring experience.

**Current limitation:** The dashboard currently uses demonstration data and is not yet connected to the live receiver serial stream.

</details>

---

## 🗺️ Dashboard Preview

The NEXUS dashboard is designed to provide a centralized monitoring interface.

Its current interface includes:

- System status.
- Request statistics.
- Live Requests interface.
- Emergency Center.
- Interactive map.
- Recent activity.

**Implementation:** Flask backend + HTML/CSS/JavaScript frontend + Leaflet maps.

> Live ESP32 data integration is planned as a future development step.

---

## ▶️ Run the Dashboard

Want to explore the dashboard locally?

### 1. Clone the Repository

```bash
git clone https://github.com/janaalaa/NEXUS-Remote-Communication-System.git
```

### 2. Navigate to the Dashboard

```bash
cd NEXUS-Remote-Communication-System/Phase-06-Dashboard
```

### 3. Create a Virtual Environment

```bash
python -m venv venv
```

### 4. Activate It

**Windows PowerShell:**

```powershell
.\venv\Scripts\Activate.ps1
```

### 5. Install Dependencies

```bash
pip install -r requirements.txt
```

### 6. Start the Application

```bash
python app.py
```

### 7. Open the Dashboard

```text
http://127.0.0.1:5000
```

---

## 📂 Repository Structure

```text
NEXUS/
│
├── README.md
├── .gitignore
│
├── Components/
│   └── Bill-of-Materials.md
│
├── docs/
│   ├── Project-Overview.md
│   ├── System-Architecture.md
│   ├── Hardware-Architecture.md
│   ├── Software-Architecture.md
│   └── Communication-Protocol.md
│
├── Logic-Design/
│   └── Circuit-01-Message-Encoding/
│       ├── README.md
│       └── Simulation/
│
├── Team/
│   └── Team-Members.md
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
        ├── css/
        └── js/
```

---

## 📚 Documentation

Want to explore the technical details?

| Document | Description |
|---|---|
| [Project Overview](docs/Project-Overview.md) | Project concept and objectives |
| [System Architecture](docs/System-Architecture.md) | Overall system design |
| [Hardware Architecture](docs/Hardware-Architecture.md) | Hardware components and connections |
| [Software Architecture](docs/Software-Architecture.md) | Firmware and dashboard structure |
| [Communication Protocol](docs/Communication-Protocol.md) | Packet format and communication mechanisms |
| [Logic Design](Logic-Design/Circuit-01-Message-Encoding/README.md) | Input logic and simulation |

---

## 🔬 Current Status & Future Work

| Feature | Status |
|---|---|
| Initial communication | Developed |
| Structured protocol | Implemented |
| ACK and retransmission | Implemented |
| Duplicate detection | Implemented |
| OLED integration | Implemented |
| GPS integration | Implemented |
| microSD logging | Implemented in firmware |
| Dashboard interface | Developed with demonstration data |
| Live serial integration | Planned |
| Physical end-to-end validation | Pending |

### What's Next?

- [ ] Complete physical hardware integration.
- [ ] Validate transmitter-to-receiver communication.
- [ ] Test GPS accuracy and reliability.
- [ ] Verify microSD storage on physical hardware.
- [ ] Connect the receiver serial stream to the dashboard.
- [ ] Perform complete end-to-end testing.

---

## ⚠️ Important Notes

- NEXUS is an academic prototype, not a certified emergency communication product.
- Physical hardware testing is required before considering operational deployment.
- LoRa radio operation must comply with applicable local frequency and transmission regulations.
- The dashboard currently uses demonstration data rather than live receiver data.

---

<div align="center">

## ⚡ Beyond Communication. Towards Connection.

**NEXUS — Emergency Communication System**

*Embedded Systems · Wireless Communication · Software Integration*

<br>

Made with dedication by the NEXUS Project Team.

</div>
