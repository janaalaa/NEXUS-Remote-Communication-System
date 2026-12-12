# NEXUS – Communication Protocol

## 1. Overview

NEXUS uses a structured communication protocol to exchange emergency and help requests between the transmitter and receiver ESP32 boards.

The communication is carried out using LoRa SX1278 modules.

The protocol defines packet structure, message types, identifiers, acknowledgements, and retransmission behavior.

## 2. Packet Structure

All communication packets follow this format:

```text
NEXUS|1|TYPE|ID|DATA
```

The fields are separated by the pipe character (`|`).

| Field | Description |
|---|---|
| NEXUS | Protocol identifier |
| 1 | Protocol version |
| TYPE | Message type |
| ID | Four-digit message identifier |
| DATA | Additional message information |

### Example

```text
NEXUS|1|EMERGENCY|0001|LAT:31.123456,LON:31.654321
```

This packet represents an Emergency request with ID `0001` and GPS coordinates.

## 3. Message Types

The protocol supports the following request types:

| Type | Description |
|---|---|
| EMERGENCY | Critical emergency request |
| HELP | General assistance request |
| NORMAL | No active request |
| ACK | Acknowledgement response |

Emergency requests have priority over Help requests at the input logic stage.

## 4. Message Identification

Each request is assigned a four-digit message ID.

Examples:

```text
0001
0002
0003
0004
```

The message ID allows the receiver to distinguish between individual requests and identify retransmitted packets.

## 5. Acknowledgement (ACK)

After receiving and validating a request, the receiver sends an acknowledgement containing the same message ID.

ACK format:

```text
NEXUS|1|ACK|ID|NONE
```

Example:

```text
NEXUS|1|ACK|0001|NONE
```

The transmitter checks the received ACK to confirm that it matches the request currently being transmitted.

## 6. Retransmission Mechanism

The transmitter uses an ACK-based retransmission mechanism.

Current configuration:

| Parameter | Value |
|---|---:|
| ACK Timeout | 1500 ms |
| Maximum Attempts | 3 |

The process is:

1. The transmitter sends a request packet.
2. It waits for an ACK.
3. If the matching ACK arrives, the request is confirmed.
4. If no matching ACK arrives within the timeout, the transmitter retries.
5. After the maximum number of attempts, the transmission process stops.

This mechanism helps reduce the chance of losing requests due to temporary communication failures.

## 7. Duplicate Detection

The receiver uses an LRU (Least Recently Used) cache with a capacity of four message IDs.

When a packet arrives:

1. The receiver validates the packet.
2. It checks whether the message ID exists in the cache.
3. If the ID is new, the request is processed and stored.
4. If the ID is already present, duplicate processing and storage are skipped.
5. The receiver can resend the ACK for a duplicate packet.

This allows the transmitter to receive confirmation even when the original ACK was lost.

## 8. GPS Data Format

For requests containing location information, the DATA field contains latitude and longitude.

Format:

```text
LAT:<latitude>,LON:<longitude>
```

Example:

```text
LAT:31.123456,LON:31.654321
```

When valid GPS coordinates are unavailable, the transmitter uses:

```text
NO_GPS
```

## 9. Communication Workflow

```text
     TRANSMITTER
          |
          |  Request Packet
          v
      LoRa Link
          |
          v
       RECEIVER
          |
          | Validate Packet
          |
          v
    Duplicate Check
          |
     +----+----+
     |         |
    New      Duplicate
     |         |
     v         v
   Process   Skip Processing
     |         |
     +----+----+
          |
          v
      Send ACK
          |
          v
     TRANSMITTER
          |
    Verify ACK ID
          |
     +----+----+
     |         |
  Confirmed  Timeout
     |         |
     v         v
   Success   Retry
```

## 10. Protocol Validation

The receiver checks incoming packets before processing them.

Validation includes:

- Correct protocol identifier.
- Supported protocol version.
- Valid message type.
- Four-digit numeric message ID.
- Valid packet field lengths.

Packets that fail validation are rejected.

## 11. Protocol Limitations

The current protocol is designed for a prototype and has some limitations:

- Message IDs are limited to four digits.
- Duplicate detection only tracks a limited number of recent IDs.
- ACK-based retransmission does not guarantee delivery under all conditions.
- The protocol does not currently define encryption or authentication.
- Additional validation is required before deployment in real emergency scenarios.

## 12. Future Improvements

Possible improvements include:

- Adding message authentication.
- Introducing packet integrity checks.
- Defining a more robust message identification strategy.
- Improving delivery confirmation and error handling.
- Testing communication reliability under different environmental conditions.
