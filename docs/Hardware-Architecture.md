# NEXUS – Hardware Architecture

## 1. Overview

The NEXUS hardware architecture is based on two ESP32 development boards connected through LoRa wireless communication.

The hardware is divided into two main units:

- Transmitter Unit
- Receiver / Base Station Unit

Additional electronic components provide input processing, location acquisition, request visualization, and data storage.

## 2. Transmitter Unit

The transmitter unit collects user inputs, processes request signals, obtains location information, and sends requests to the base station.

### 2.1 ESP32 Development Board

The ESP32 acts as the main controller of the transmitter.

Responsibilities:

- Reading Emergency and Help signals.
- Processing request states.
- Communicating with the GPS module.
- Controlling the LoRa module.
- Managing ACK and retransmission operations.

### 2.2 LoRa SX1278 Module

The LoRa module provides wireless communication with the receiver.

It is connected to the ESP32 through the SPI interface.

### 2.3 GPS Module

The GPS module provides geographical coordinates when a valid satellite fix is available.

It communicates with the ESP32 through UART.

### 2.4 Logic Circuit

The input logic circuit uses:

- 74HC04 – NOT gates.
- 74HC08 – AND gates.

The circuit implements Emergency priority over Help.

The resulting signals are connected to the ESP32 input pins.

## 3. Receiver / Base Station Unit

The receiver unit processes incoming requests and provides local feedback.

### 3.1 ESP32 Development Board

The receiver ESP32 manages:

- LoRa packet reception.
- Packet validation.
- Duplicate detection.
- ACK transmission.
- OLED display updates.
- LED indicators.
- microSD storage.

### 3.2 LoRa SX1278 Module

The receiver LoRa module receives packets from the transmitter and sends acknowledgement messages.

### 3.3 OLED Display

A 0.96-inch OLED display with an SSD1306 controller is used.

It communicates through I2C and displays:

- System status.
- Request type.
- Request ID.
- Available GPS coordinates.

### 3.4 microSD Card Module

The microSD module provides local storage for received request records.

The receiver stores request information in a text file named `requests.txt`.

### 3.5 Status LEDs

Two LEDs indicate the received request type:

| LED | Function |
|---|---|
| Red LED | Emergency request |
| Yellow LED | Help request |

## 4. Hardware Interfaces and Pin Connections

### 4.1 Transmitter ESP32

| Component | ESP32 Pin | Interface |
|---|---:|---|
| Emergency Signal | GPIO 32 | Digital Input |
| Help Signal | GPIO 33 | Digital Input |
| GPS RX | GPIO 16 | UART2 |
| GPS TX | GPIO 17 | UART2 |
| LoRa SCK | GPIO 18 | SPI |
| LoRa MISO | GPIO 19 | SPI |
| LoRa MOSI | GPIO 23 | SPI |
| LoRa NSS / CS | GPIO 5 | SPI |
| LoRa RESET | GPIO 14 | Digital |
| LoRa DIO0 | GPIO 26 | Digital |

### 4.2 Receiver ESP32

| Component | ESP32 Pin | Interface |
|---|---:|---|
| LoRa SCK | GPIO 18 | SPI |
| LoRa MISO | GPIO 19 | SPI |
| LoRa MOSI | GPIO 23 | SPI |
| LoRa NSS / CS | GPIO 5 | SPI |
| LoRa RESET | GPIO 14 | Digital |
| LoRa DIO0 | GPIO 26 | Digital |
| OLED SDA | GPIO 21 | I2C |
| OLED SCL | GPIO 22 | I2C |
| microSD CS | GPIO 27 | SPI |
| Red LED | GPIO 13 | Digital Output |
| Yellow LED | GPIO 25 | Digital Output |

**Note:** Pin assignments should be verified against the final physical wiring before hardware deployment.

## 5. Power Considerations

The ESP32 and peripheral modules require suitable regulated power supplies.

Important considerations include:

- Use the correct operating voltage for each module.
- Avoid applying 5V directly to 3.3V-only signal pins.
- Provide stable power to the LoRa and GPS modules.
- Ensure a common ground between connected components.
- Verify power requirements before connecting the microSD and OLED modules.

## 6. Hardware Development Considerations

The hardware prototype requires additional testing to verify:

- Reliable LoRa communication.
- GPS coordinate accuracy.
- OLED display operation.
- microSD read/write performance.
- Stable power during transmission.
- Correct Emergency and Help priority behavior.

Actual LoRa operation must also comply with applicable local radio regulations.
