# Phase 04 – Receiver Code Documentation

## 1. Code Overview

The Receiver code is responsible for managing the NEXUS Base Station.

It receives LoRa packets from the Remote Hub, validates incoming requests, detects duplicate messages, manages recent Message IDs using an LRU Cache, processes requests, controls LEDs, updates the OLED display, stores request records on a MicroSD card, and sends acknowledgment responses.

The implementation is written in C++ using the Arduino framework for ESP32.

## 2. Required Libraries

| Library | Purpose |
|---|---|
| SPI.h | SPI communication with LoRa and MicroSD |
| LoRa.h | LoRa packet reception and transmission |
| string.h | String comparison and manipulation |
| Wire.h | I2C communication |
| Adafruit_GFX.h | Graphics functions for OLED |
| Adafruit_SSD1306.h | SSD1306 OLED display control |
| SD.h | MicroSD card operations |

## 3. Hardware Configuration

The code defines the GPIO pins used by the Base Station.

| Component | GPIO |
|---|---:|
| Red Emergency LED | 13 |
| Yellow Help LED | 25 |
| LoRa SCK | 18 |
| LoRa MISO | 19 |
| LoRa MOSI | 23 |
| LoRa CS | 5 |
| LoRa RST | 14 |
| LoRa DIO0 | 26 |
| MicroSD CS | 27 |
| OLED SDA | 21 |
| OLED SCL | 22 |

The OLED uses I2C communication, while LoRa and MicroSD share the SPI bus.

## 4. Code Structure

The Receiver code is organized into 13 main sections.

### Section 1 – Hardware Configuration

Defines the GPIO pins, OLED dimensions, I2C address, and hardware objects.

The following variables indicate whether the OLED and MicroSD modules initialized successfully:

- `oledReady`
- `sdReady`

These flags prevent the system from attempting display or storage operations when the corresponding component is unavailable.

### Section 2 – LRU Cache Configuration

```cpp
#define CACHE_SIZE 4

char messageCache[CACHE_SIZE][5];

int cacheCount = 0;
```

The cache stores up to four Message IDs.

Each ID contains four digits and a null terminator.

`cacheCount` tracks the number of currently stored entries.

### Section 3 – LED Control

Function:

`setLeds(bool emg, bool help)`

Controls the two status LEDs.

| Request Type | Red LED | Yellow LED |
|---|---|---|
| EMERGENCY | ON | OFF |
| HELP | OFF | ON |
| NORMAL | OFF | OFF |

### Section 4 – OLED Display Functions

Two functions are responsible for displaying system information.

**showNormalScreen()**

Displays the normal system status.

**showRequestScreen(title, id)**

Displays the received request type and its Message ID.

Both functions check `oledReady` before updating the screen.

### Section 5 – OLED Initialization

Function:

`setupDisplay()`

Responsibilities:

1. Initializes I2C using GPIO 21 and GPIO 22.
2. Initializes the SSD1306 display.
3. Checks whether initialization succeeded.
4. Displays the NEXUS startup screen.
5. Displays the normal system screen.

If initialization fails, `oledReady` remains false.

### Section 6 – MicroSD Initialization

Function:

`setupSD()`

Responsibilities:

1. Prints the SD initialization status.
2. Sets the LoRa CS pin HIGH before accessing the SD card.
3. Configures the SD CS pin.
4. Initializes the MicroSD card.
5. Checks whether `/requests.txt` exists.
6. Creates the file if it does not exist.

The `sdReady` flag indicates whether the storage module is available.

### Section 7 – MicroSD Message Storage

Function:

`saveRequestToSD(type, id, data)`

Stores newly received requests in:

`/requests.txt`

Each record contains:

- Message ID
- Request Type
- Request Data

The function uses `FILE_APPEND` to add new records without overwriting existing ones.

If storage is unavailable or the file cannot be opened, the function reports the error through Serial Monitor.

### Section 8 – Packet Parsing and Validation

Function:

`parseAndValidatePacket(packet, typeOut, idOut, dataOut)`

This function extracts the fields from an incoming packet using `strtok_r()`.

Expected packet structure:

`NEXUS|1|TYPE|MESSAGE_ID|DATA`

Validation includes:

1. Checking that all five fields exist.
2. Verifying the protocol identifier is `NEXUS`.
3. Verifying protocol version `1`.
4. Checking that the Message ID contains exactly four characters.
5. Ensuring all Message ID characters are numeric.
6. Checking that the request type is supported.
7. Checking the maximum lengths of the type and data fields.

Supported types:

- NORMAL
- EMERGENCY
- HELP

If validation succeeds, the extracted values are copied into the output variables.

### Section 9 – LRU Cache Functions

Function:

`checkDuplicateAndUpdateCache(id)`

This function performs duplicate detection and updates the cache.

**For an existing Message ID:**

1. The ID is identified as a duplicate.
2. It is moved to the Most Recently Used (MRU) position.
3. The function returns `true`.

**For a new Message ID:**

1. The ID is inserted at the beginning of the cache.
2. Existing entries are shifted.
3. If the cache is full, the Least Recently Used (LRU) entry is removed.
4. The function returns `false`.

The cache capacity is four entries.

### Section 10 – ACK Transmission

Function:

`sendACK(id)`

Creates an acknowledgment packet using the same Message ID as the received request.

Example:

`NEXUS|1|ACK|0001|NONE`

The packet is transmitted using:

- `LoRa.beginPacket()`
- `LoRa.print()`
- `LoRa.endPacket()`

The transmitted ACK is also printed in Serial Monitor.

### Section 11 – Message Handler

Function:

`processPacket(packet)`

This is the main request-processing function.

It performs the following operations:

**Step 1 – Parse and Validate**

Calls `parseAndValidatePacket()`.

Invalid packets are rejected and are not processed.

**Step 2 – Duplicate Detection**

Calls `checkDuplicateAndUpdateCache()`.

If the Message ID is already present:

- The request is not processed again.
- The request is not stored again.
- An ACK is sent.
- The function returns.

**Step 3 – MicroSD Storage**

New valid requests are saved using `saveRequestToSD()`.

**Step 4 – Emergency Processing**

For EMERGENCY requests:

- Red LED ON.
- Yellow LED OFF.
- OLED displays EMERGENCY.
- Emergency status is printed in Serial Monitor.

**Step 5 – Help Processing**

For HELP requests:

- Red LED OFF.
- Yellow LED ON.
- OLED displays HELP.
- Help status is printed in Serial Monitor.

**Step 6 – Normal Processing**

For NORMAL requests:

- Both LEDs are turned OFF.
- OLED displays SYSTEM NORMAL.
- Normal status is printed in Serial Monitor.

**Step 7 – ACK Transmission**

After processing a new valid request, the Receiver sends an ACK containing the request's Message ID.

### Section 12 – Setup Function

Function:

`setup()`

Initializes the complete Base Station.

Initialization sequence:

1. Starts Serial Monitor at 115200 baud.
2. Configures the LED pins.
3. Turns both LEDs OFF.
4. Initializes the SPI bus.
5. Configures the LoRa pins.
6. Initializes the LoRa module at 433 MHz.
7. Configures the LoRa Sync Word to `0xF3`.
8. Initializes the MicroSD card.
9. Initializes the OLED display.
10. Prints the system startup message and cache capacity.

### Section 13 – Main Loop

Function:

`loop()`

Continuously checks for incoming LoRa packets using:

`LoRa.parsePacket()`

When a packet is available:

1. Reads the received bytes.
2. Stores them in a character buffer.
3. Adds a null terminator.
4. Prints the raw packet.
5. Passes the packet to `processPacket()`.

This allows the Base Station to continuously receive and process incoming requests.

---

## 5. Important Implementation Details

### SPI Bus Sharing

LoRa and MicroSD use the same SPI communication pins:

- SCK: GPIO 18
- MISO: GPIO 19
- MOSI: GPIO 23

Separate Chip Select pins are used:

- LoRa: GPIO 5
- MicroSD: GPIO 27

The code sets LoRa CS HIGH before initializing and accessing the SD card.

### Duplicate ACK Handling

A duplicate request still receives an ACK.

This is important because the transmitter may have retransmitted a request after not receiving the original ACK.

The Receiver acknowledges the duplicate without executing or storing it again.

### Storage Independence

The Receiver checks `sdReady` before writing to the card.

If the SD card is unavailable, request processing can continue, although storage functionality will be unavailable.

---

## 6. Testing Evidence

The following functionalities were successfully tested in simulation:

| Feature | Result |
|---|---|
| LoRa Initialization | PASS |
| Packet Reception | PASS |
| Packet Validation | PASS |
| ACK Transmission | PASS |
| Duplicate Detection | PASS |
| LRU Cache Management | PASS |
| OLED Display | PASS |
| Emergency LED | PASS |
| Help LED | PASS |
| MicroSD Initialization | PASS |
| Request Logging | PASS |

### Final Result

The Receiver successfully performs its Base Station responsibilities in the simulation environment.

Physical hardware validation remains necessary before considering the implementation fully tested on real devices.