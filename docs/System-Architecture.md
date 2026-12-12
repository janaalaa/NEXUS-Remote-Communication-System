# NEXUS – System Architecture

## 1. Overview

The NEXUS system follows a transmitter–receiver architecture.

It consists of a remote transmitter unit, a wireless LoRa communication link, and a receiver/base station. A web-based dashboard is also included for monitoring system activity.

## 2. Main System Components

The system is divided into four main components:

### 2.1 Input and Logic Unit

This unit handles Emergency and Help input signals.

- Emergency input has the highest priority.
- Help requests are processed when Emergency is not active.
- Logic gates generate the signals read by the ESP32 transmitter.

### 2.2 Transmitter Unit

The transmitter ESP32:

- Reads the logic output signals.
- Determines the request type.
- Obtains GPS coordinates when available.
- Creates a structured NEXUS packet.
- Sends the packet through the LoRa module.
- Waits for an ACK response.
- Retries transmission if the ACK is not received.

### 2.3 Wireless Communication Link

The LoRa modules provide wireless communication between the transmitter and receiver.

The communication protocol uses:

- Structured packets.
- Message identifiers.
- Packet validation.
- Acknowledgement messages.
- Retransmission handling.

### 2.4 Receiver / Base Station

The receiver ESP32:

- Receives incoming packets.
- Validates packet fields.
- Checks message identifiers for duplicates using an LRU cache.
- Sends ACK responses.
- Activates status LEDs.
- Displays request information on the OLED.
- Stores received requests on the microSD card.

### 2.5 Web Dashboard

The dashboard provides a visual monitoring interface.

It consists of:

- Flask backend.
- HTML/CSS/JavaScript frontend.
- Request statistics and activity information.
- Map visualization using Leaflet.

The dashboard currently operates using demonstration data. Direct serial integration with the receiver is planned.

## 3. Data Flow

The normal system workflow is:

1. A user activates the Emergency or Help input.
2. The logic circuit applies the request priority.
3. The transmitter ESP32 reads the resulting signal.
4. GPS coordinates are collected when available.
5. The transmitter creates a structured packet.
6. The LoRa module transmits the packet.
7. The receiver obtains and validates the packet.
8. The receiver checks whether the request ID is a duplicate.
9. A new request is processed and stored.
10. The receiver sends an ACK to the transmitter.
11. The OLED and status LEDs display the request state.
12. The dashboard provides a separate interface for monitoring requests.

## 4. System Communication Diagram

```text
       USER INPUT
     Emergency / Help
             |
             v
      LOGIC CIRCUIT
     (Priority Control)
             |
             v
      ESP32 TRANSMITTER
       + GPS Module
             |
             v
        LoRa SX1278
             |
       Wireless Link
             |
             v
        LoRa SX1278
             |
             v
       ESP32 RECEIVER
             |
      +------+------+------+
      |      |      |      |
      v      v      v      v
     OLED   LEDs   microSD  ACK
                              |
                              v
                       ESP32 TRANSMITTER


       WEB DASHBOARD
      Flask + Frontend
             |
      Demonstration Data
```

**Note:** The dashboard is currently separate from the live receiver data flow. Direct integration is planned.

## 5. Request Processing Priority

The system supports three request states:

| Request Type | Description | Priority |
|---|---|---|
| EMERGENCY | Critical emergency request | Highest |
| HELP | General assistance request | Normal |
| NORMAL | No active request | Idle |

When both Emergency and Help inputs are active, Emergency takes priority.

## 6. Reliability Mechanisms

NEXUS implements several mechanisms to improve communication reliability:

- **Acknowledgement (ACK):** Confirms that a packet was received.
- **Retransmission:** Attempts to resend a packet when an ACK is not received.
- **Message ID:** Identifies individual requests.
- **Duplicate Detection:** Prevents repeated processing of previously received requests.
- **Packet Validation:** Rejects malformed or unsupported packets.

## 7. Architecture Limitations

The current architecture is a prototype and requires further physical testing.

The dashboard-to-receiver serial connection is not yet implemented, and the complete hardware communication workflow must be validated using the physical devices.
