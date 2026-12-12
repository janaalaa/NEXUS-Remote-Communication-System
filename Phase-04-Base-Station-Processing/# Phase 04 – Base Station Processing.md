# Phase 04 – Base Station Processing

## 1. Overview

Phase 04 focuses on developing the NEXUS Base Station, which is responsible for receiving emergency communication requests, validating incoming packets, processing messages, detecting duplicate requests, managing received message IDs using an LRU Cache, displaying request information, and storing request records on a MicroSD card.

This phase integrates the communication protocol with the Base Station's processing and storage functionalities.

The implementation was developed and tested using a simulation environment.

---

## 2. Objectives

The main objectives of this phase are:

- Receive incoming requests through LoRa communication.
- Parse and validate received packets.
- Send acknowledgment (ACK) responses to the transmitter.
- Identify different request types.
- Detect duplicate requests.
- Implement an LRU Cache to manage recently received message IDs.
- Display request information using an OLED screen.
- Activate the appropriate LEDs according to the request type.
- Store received requests in a MicroSD card.

---

## 3. System Architecture

The Base Station consists of an ESP32 connected to the following components:

| Component | Function |
|---|---|
| ESP32 | Main processing and control unit |
| LoRa SX1278 | Receives requests and sends ACK responses |
| OLED Display | Displays request status and information |
| Red LED | Indicates an emergency request |
| Yellow LED | Indicates a help request |
| MicroSD Card Module | Stores received request records |

### Processing Workflow

1. The Base Station receives a packet through LoRa.
2. The received packet is parsed.
3. The packet structure and message type are validated.
4. The system checks whether the Message ID already exists in the LRU Cache.
5. If the request is new, it is saved to the MicroSD card.
6. The Message Handler processes the request.
7. The OLED display and LEDs are updated.
8. The Base Station sends an ACK response to the transmitter.

If the Message ID is already stored in the cache, the request is identified as a duplicate. It is not processed or stored again, but an ACK is still sent to prevent unnecessary retransmissions.

---

## 4. Communication Protocol

The system uses a structured packet format.

### Request Packet

```text
NEXUS|1|TYPE|MESSAGE_ID|DATA
```

Example:

```text
NEXUS|1|EMERGENCY|0001|NONE
```

### Packet Fields

| Field | Description |
|---|---|
| NEXUS | Protocol identifier |
| 1 | Protocol version |
| TYPE | Request type |
| MESSAGE_ID | Unique request identifier |
| DATA | Additional request information |

### Supported Request Types

| Request Type | Description |
|---|---|
| NORMAL | Normal status request |
| EMERGENCY | Emergency request |
| HELP | Assistance request |

### ACK Packet

After receiving a valid request, the Base Station sends an acknowledgment packet:

```text
NEXUS|1|ACK|0001|NONE
```

The ACK contains the same Message ID as the original request.

The transmitter uses this ID to verify that the acknowledgment corresponds to its sent request.

---

## 5. Duplicate Detection

Duplicate detection prevents the Base Station from processing or storing the same request multiple times.

The system checks the received Message ID against the IDs currently stored in the LRU Cache.

### Duplicate Handling

- If the Message ID is new, the request is processed normally.
- If the Message ID already exists, the request is identified as a duplicate.
- Duplicate requests are not processed again.
- Duplicate requests are not saved again to the MicroSD card.
- An ACK is still sent for duplicate requests.

This mechanism prevents repeated execution of the same request when the transmitter retransmits a packet because of a delayed or missing acknowledgment.

---

## 6. LRU Cache Implementation

An LRU (Least Recently Used) Cache was implemented to manage recently received Message IDs.

### Cache Configuration

- Cache capacity: 4 entries.
- The most recently received ID is placed at the beginning.
- When a new request is received, its ID is added to the cache.
- If the cache is full, the least recently used ID is removed.

### Example

Assume the following requests arrive:

```text
0001
0002
0003
0004
```

The cache becomes:

```text
[0004, 0003, 0002, 0001]
```

When request `0005` arrives:

```text
[0005, 0004, 0003, 0002]
```

The oldest entry, `0001`, is removed.

When request `0006` arrives:

```text
[0006, 0005, 0004, 0003]
```

The oldest entry, `0002`, is removed.

This implementation helps prevent recently received requests from being processed repeatedly.

---

## 7. OLED Display Integration

An OLED display was integrated into the Base Station to provide visual feedback.

The display is initialized using the Adafruit SSD1306 and Adafruit GFX libraries.

### Display Responsibilities

- Display the system startup status.
- Indicate the current request status.
- Display relevant request information.
- Show emergency and help states.

The OLED used in the simulation is a 128×64 display with an I2C interface.

---

## 8. LED Control

Two LEDs were integrated to provide visual indicators for incoming requests.

| LED | GPIO | Function |
|---|---:|---|
| Red LED | GPIO 13 | Emergency indication |
| Yellow LED | GPIO 25 | Help indication |

### LED Behavior

- EMERGENCY: Red LED turns ON.
- HELP: Yellow LED turns ON.
- NORMAL: Both LEDs remain OFF.

The LEDs provide immediate visual feedback about the received request type.

---

## 9. MicroSD Storage Integration

A MicroSD card module was integrated into the Base Station to store received request records.

The system uses the ESP32 SPI interface to communicate with the SD card.

### Storage Initialization

During startup, the system:

1. Initializes the SD card.
2. Checks whether the card is available.
3. Creates the storage file `/requests.txt` if it does not already exist.
4. Prepares the storage system for incoming requests.

### Request Logging

Each new valid request is appended to the storage file.

Example:

```text
ID: 0001 | TYPE: NORMAL | DATA: NONE
ID: 0002 | TYPE: EMERGENCY | DATA: NONE
ID: 0003 | TYPE: NORMAL | DATA: NONE
ID: 0004 | TYPE: EMERGENCY | DATA: NONE
ID: 0005 | TYPE: HELP | DATA: NONE
ID: 0006 | TYPE: NORMAL | DATA: NONE
```

### Important Behavior

- Only new requests are stored.
- Duplicate requests are not stored again.
- Existing records are preserved when new requests are appended.
- If SD initialization fails, the system can continue processing LoRa requests, but request storage will be unavailable.

---

## 10. Hardware Pin Configuration

The following pin configuration was used in the simulation:

| Component | ESP32 Pin |
|---|---:|
| LoRa SCK | GPIO 18 |
| LoRa MISO | GPIO 19 |
| LoRa MOSI | GPIO 23 |
| LoRa CS | GPIO 5 |
| LoRa RST | GPIO 14 |
| LoRa DIO0 | GPIO 26 |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| Red LED | GPIO 13 |
| Yellow LED | GPIO 25 |
| MicroSD CS | GPIO 27 |

### SPI Bus Sharing

The LoRa module and MicroSD card share the same SPI communication bus:

- SCK: GPIO 18
- MISO: GPIO 19
- MOSI: GPIO 23

Each module uses a separate Chip Select (CS) pin:

- LoRa CS: GPIO 5
- MicroSD CS: GPIO 27

This allows both modules to communicate with the ESP32 through the same SPI bus.

---

## 11. Testing and Results

The integrated Base Station was tested through multiple simulation scenarios.

### Test 1: System Initialization

**Objective:** Verify that all components initialize successfully.

**Observed Results:**

```text
[LoRa] Receiver Ready
[SD] Initializing...
[SD] Card Initialized Successfully
[SD] Storage File Created
[OLED] Display Ready
RX Phase 04 - LRU Cache + MicroSD Ready
[CACHE] Capacity: 4
```

**Result:** PASS

The LoRa receiver, SD card, storage file, OLED display, and LRU Cache initialized successfully.

### Test 2: Receiving and Processing Requests

**Objective:** Verify that different request types are received and processed correctly.

The following requests were tested:

| Message ID | Type | Expected Behavior |
|---|---|---|
| 0001 | NORMAL | Normal status |
| 0002 | EMERGENCY | Activate red LED |
| 0003 | NORMAL | Normal status |
| 0004 | EMERGENCY | Activate red LED |
| 0005 | HELP | Activate yellow LED |
| 0006 | NORMAL | Normal status |

**Observed Results:**

- All six requests were successfully received and processed.
- The appropriate LED indicators were activated.
- The OLED displayed the corresponding request states.
- Requests were saved to the MicroSD storage file.
- ACK responses were successfully exchanged.

**Result:** PASS

### Test 3: LRU Cache Management

**Objective:** Verify that the cache maintains its capacity of four entries.

After receiving requests from `0001` to `0006`, the cache removed the oldest entries as new requests arrived.

**Observed Results:**

- `0001` was evicted when `0005` arrived.
- `0002` was evicted when `0006` arrived.
- The cache maintained its maximum capacity of four entries.

**Result:** PASS

### Test 4: Duplicate Request Detection

**Objective:** Verify that duplicate Message IDs are not processed or stored multiple times.

A temporary transmitter test mode was used to send different request types with the same Message ID.

**Observed Results:**

- The first request with ID `0001` was processed and saved.
- Subsequent requests using ID `0001` were detected as duplicates.
- Duplicate requests were not processed again.
- No additional SD records were created for the duplicate ID.
- ACK responses were still sent.

**Result:** PASS

### Test 5: MicroSD Logging

**Objective:** Verify that received requests are stored correctly.

**Observed Results:**

- The SD card initialized successfully.
- The `/requests.txt` file was created.
- New requests were appended to the file.
- Duplicate requests were excluded from storage.

**Result:** PASS

---

## 12. Problems and Implementation Considerations

### Initial ACK Timeout

During the first transmission, the transmitter experienced an ACK timeout while the receiver was still initializing.

The transmitter retried the request, and the second attempt succeeded.

This was related to startup timing rather than a failure in the request-processing functionality.

### SPI Bus Sharing

The LoRa and MicroSD modules share the SPI bus. Separate CS pins were configured to distinguish communication with each module.

### Duplicate Requests

Repeated transmissions could cause the same request to arrive more than once.

The LRU Cache was implemented to identify recently received Message IDs and prevent repeated processing.

---

## 13. Phase 04 Final Status

The Base Station Processing phase was successfully implemented and tested in the simulation environment.

### Implemented Features

- LoRa request reception.
- Packet parsing and validation.
- ACK response handling.
- Message type handling.
- Duplicate request detection.
- LRU Cache with a capacity of four entries.
- OLED display integration.
- Red and yellow LED indicators.
- MicroSD initialization and request logging.
- SPI bus sharing between LoRa and MicroSD.

### Testing Status

All listed functionalities passed their simulation tests.

**Important:** The results above confirm successful simulation testing. Physical hardware testing, particularly MicroSD operation and the complete integrated Base Station, remains a separate validation step.

**Phase 04: Successfully Implemented and Simulation Tested.**