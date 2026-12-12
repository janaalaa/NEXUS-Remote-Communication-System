OLED-Integration.md
# OLED Integration

## 1. Overview

The NEXUS project uses an OLED display to provide a visual interface for the Base Node (Receiver).

The display shows the current system status and incoming requests received from the Transmitter through LoRa communication.

## 2. Hardware Specifications

| Component | Specification |
|---|---|
| Microcontroller | ESP32 DevKit V1 |
| Display | SSD1306 OLED |
| Resolution | 128 × 64 pixels |
| Communication Interface | I2C |
| I2C Address | 0x3C |

## 3. Hardware Connections

The OLED display is connected to the Receiver ESP32 using the I2C interface.

| OLED Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

## 4. Required Libraries

The following libraries are used:

- `Wire.h`: Handles I2C communication.
- `Adafruit_GFX.h`: Provides graphics and text functions.
- `Adafruit_SSD1306.h`: Controls the SSD1306 OLED display.

## 5. Display Initialization

The display is configured with:

- Width: 128 pixels.
- Height: 64 pixels.
- Reset Pin: -1.
- I2C Address: 0x3C.

The `setupDisplay()` function initializes the display and shows the NEXUS startup screen.

After initialization, the display shows the normal system status.

## 6. Display Functions

Three main display functions are implemented:

### 6.1 Startup Display

Shows the NEXUS system name and initialization status when the Receiver starts.

### 6.2 Normal Status Display

Shows:

- NEXUS SYSTEM
- SYSTEM NORMAL

This screen appears when the system is in its normal state.

### 6.3 Request Display

Shows the received request type and its corresponding Request ID.

Supported requests:

- EMERGENCY
- HELP

## 7. System Integration

The OLED display is integrated into the Receiver ESP32.

When a valid LoRa packet is received:

1. The Receiver validates the packet structure.
2. The protocol version and message type are checked.
3. Duplicate messages are detected.
4. The corresponding LEDs are activated.
5. The OLED display is updated according to the received request.
6. An ACK confirmation is sent to the Transmitter.

ACK messages are not displayed on the OLED.

## 8. Testing Results

The OLED integration was tested successfully in the simulation environment.

| Test Case | Result |
|---|---|
| OLED Initialization | PASSED |
| NEXUS Startup Screen | PASSED |
| Normal Status Display | PASSED |
| Emergency Display | PASSED |
| Help Display | PASSED |
| Request ID Display | PASSED |
| Integration with LoRa Receiver | PASSED |

## 9. Conclusion

The OLED display successfully provides a visual monitoring interface for the NEXUS Base Node.

It allows the receiver to display incoming emergency and help requests while maintaining the existing LoRa communication protocol and ACK mechanism.