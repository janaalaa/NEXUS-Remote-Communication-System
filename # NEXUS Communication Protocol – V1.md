\# NEXUS – Communication Protocol V1



\## 1. Overview



NEXUS uses a structured communication protocol to exchange emergency and assistance requests between two ESP32 devices through LoRa wireless communication.



The protocol is designed to support:

\- Emergency notifications.

\- Help requests.

\- Normal status messages.

\- Message identification.

\- Acknowledgment (ACK).

\- Automatic retransmission.

\- Duplicate message detection.

\- GPS location sharing.



\## 2. Packet Structure



Each NEXUS packet follows this structure:



```text

NEXUS|VERSION|TYPE|MESSAGE\_ID|DATA

```



| Field | Description |

|---|---|

| NEXUS | Protocol identifier |

| VERSION | Protocol version |

| TYPE | Message type |

| MESSAGE\_ID | Unique message identifier |

| DATA | Additional message information |



\### Example



```text

NEXUS|1|EMERGENCY|0001|NONE

```



\## 3. Message Types



NEXUS supports three primary message types:



| Type | Description | Receiver Action |

|---|---|---|

| EMERGENCY | Emergency notification | Activate emergency indication |

| HELP | Assistance request | Activate help indication |

| NORMAL | Normal operating status | Display normal status |



Emergency and Help requests have higher importance than Normal status messages.



\## 4. Message Identification



Every transmitted message contains a Message ID.



Examples:



```text

NEXUS|1|EMERGENCY|0001|NONE

NEXUS|1|HELP|0002|NONE

NEXUS|1|NORMAL|0003|NONE

```



Message IDs allow the receiver to identify individual messages and detect previously received packets.



\## 5. GPS Location Data



NEXUS integrates a NEO-6M GPS module with the transmitter.



When valid GPS coordinates are available, the location is included in the packet DATA field.



Example:



```text

NEXUS|1|EMERGENCY|0004|LAT:30.044420,LON:31.235712

```



When GPS coordinates are unavailable:



```text

NEXUS|1|EMERGENCY|0004|NO\_GPS

```



The receiver extracts the location information and makes it available for display and storage.



\## 6. Acknowledgment Mechanism (ACK)



After receiving and processing a valid packet, the receiver sends an acknowledgment to the transmitter.



ACK packet structure:



```text

NEXUS|1|ACK|MESSAGE\_ID|NONE

```



Example:



```text

NEXUS|1|ACK|0004|NONE

```



The transmitter checks the received ACK and confirms that it matches the original message ID.



\## 7. Automatic Retry Mechanism



NEXUS uses an acknowledgment-based retry mechanism.



Current configuration:



| Parameter | Value |

|---|---|

| ACK Timeout | 1500 ms |

| Maximum Attempts | 3 |



If the transmitter does not receive the expected ACK within the timeout period, it attempts to retransmit the packet.



After receiving the matching ACK, the transmitter confirms successful delivery.



\## 8. Duplicate Message Detection



The receiver implements an LRU (Least Recently Used) Cache to identify previously processed messages.



Current configuration:



```text

Cache Capacity: 4

```



When a previously received message ID is detected:

\- The duplicate message is ignored.

\- The request is not processed again.

\- Duplicate processing is prevented.



This helps avoid repeated actions caused by retransmission.



\## 9. Communication Flow



The communication process follows these steps:



1\. The transmitter reads the current system state.

2\. GPS coordinates are collected when available.

3\. A structured NEXUS packet is generated.

4\. The transmitter sends the packet through LoRa.

5\. The receiver validates and parses the packet.

6\. Duplicate detection is performed.

7\. New requests are processed.

8\. The receiver updates the OLED and status indicators.

9\. The request is stored on the microSD card.

10\. The receiver sends an ACK.

11\. The transmitter verifies the acknowledgment.



\## 10. Protocol Test Results



The initial Protocol V1 simulation verified the following functions:



| Test | Initial Result |

|---|---|

| Emergency Message | PASS |

| Help Message | PASS |

| Normal Message | PASS |

| Packet Reception | PASS |

| Protocol Validation | PASS |

| Message Type Extraction | PASS |

| Message ID Extraction | PASS |

| Emergency LED | PASS |

| Help LED | PASS |



Subsequent development added:



\- ACK System.

\- Automatic Retry Mechanism.

\- LRU Duplicate Detection.

\- GPS Location Sharing.

\- OLED Integration.

\- microSD Request Logging.



\## 11. Current Protocol Status



The protocol has evolved beyond its initial communication test.



Its current implementation includes structured packet transmission, acknowledgment handling, retransmission, duplicate detection, and location data integration.



Further improvements may include additional reliability and security mechanisms.



\---



\*\*Project:\*\* NEXUS – Emergency Communication System  

\*\*Protocol:\*\* NEXUS Communication Protocol  

\*\*Version:\*\* V1

