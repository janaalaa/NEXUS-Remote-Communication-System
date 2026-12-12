# NEXUS – Emergency Communication System

## 1. Introduction

NEXUS is an emergency communication system designed to transmit emergency and help requests between a remote transmitter unit and a base station using ESP32 microcontrollers and LoRa communication technology.

The system aims to provide a communication method for situations where conventional communication infrastructure may be unavailable or unreliable.

## 2. Problem Statement

In emergency situations, sending a request for help may become difficult when internet connectivity or conventional communication networks are unavailable.

NEXUS addresses this challenge by using a dedicated wireless communication system to transmit emergency information to a receiving base station.

## 3. Project Objectives

The main objectives of NEXUS are to:

- Provide wireless transmission of emergency and help requests.
- Give emergency requests higher priority than help requests.
- Improve communication reliability through acknowledgements (ACK) and retransmission.
- Display received requests on an OLED screen.
- Store received request records on a microSD card.
- Include GPS coordinates when location data is available.
- Provide a web-based dashboard for monitoring and visualizing received requests.

## 4. System Overview

NEXUS consists of two main hardware units:

### 4.1 Transmitter Unit

The transmitter unit is responsible for:

- Reading Emergency and Help input signals.
- Applying emergency priority logic.
- Obtaining GPS coordinates when available.
- Creating structured communication packets.
- Transmitting packets using a LoRa module.
- Waiting for an acknowledgement from the receiver.
- Retrying transmission when an acknowledgement is not received.

### 4.2 Receiver / Base Station Unit

The receiver unit is responsible for:

- Receiving LoRa packets.
- Validating the received packet format and content.
- Detecting duplicate requests.
- Sending acknowledgements to the transmitter.
- Activating the appropriate status LED.
- Displaying request information on an OLED screen.
- Saving received request records to a microSD card.

## 5. Web Dashboard

NEXUS includes a web-based dashboard developed using Python Flask, HTML, CSS, and JavaScript.

The dashboard provides an interface for:

- Viewing emergency and help requests.
- Monitoring system status.
- Displaying request statistics.
- Visualizing available locations on a map.
- Reviewing recent activity.

**Current implementation note:** The dashboard currently uses demonstration data. Direct integration with the ESP32 receiver through serial communication is planned as a future development step.

## 6. Technologies Used

| Technology / Component | Purpose |
|---|---|
| ESP32 | Main microcontroller |
| LoRa SX1278 | Wireless communication |
| GPS Module | Location acquisition |
| OLED Display | Local request visualization |
| microSD Card | Request data storage |
| 74HC Logic ICs | Input priority logic |
| Python Flask | Web dashboard backend |
| HTML, CSS, JavaScript | Dashboard frontend |
| Leaflet | Map visualization |

## 7. Development Phases

The project is organized into the following development phases:

1. **Phase 01 – Communication Test:** Initial communication and logic testing.
2. **Phase 02 – Protocol:** Structured packet communication and ACK handling.
3. **Phase 03 – OLED Integration:** Displaying system status and received requests.
4. **Phase 04 – Base Station Processing:** Request processing and duplicate detection.
5. **Phase 05 – Location Sharing:** GPS integration and location data transmission.
6. **Phase 06 – Dashboard:** Development of the web-based monitoring interface.

## 8. Project Scope and Limitations

The project demonstrates an emergency communication prototype using ESP32 and LoRa technology.

Its current scope includes hardware communication, request processing, location data handling, local storage, and a web dashboard prototype.

The following aspects require further development or validation:

- Physical end-to-end testing using the actual hardware.
- Integration between the receiver's serial output and the dashboard.
- Testing GPS performance under different environmental conditions.
- Verifying LoRa operation in compliance with applicable local radio regulations.

## 9. Expected Outcome

The expected outcome is a functional prototype capable of transmitting emergency and help requests, receiving and processing them at a base station, displaying request information, storing records, and providing a dashboard interface for monitoring.
