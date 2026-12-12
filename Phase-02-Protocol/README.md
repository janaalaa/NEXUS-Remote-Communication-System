# Phase 02 - Communication Protocol

## Overview
This phase implements structured communication between the NEXUS Transmitter and Receiver using LoRa.

## Message Types
- EMERGENCY
- HELP
- NORMAL

## Packet Format
`NEXUS|1|TYPE|ID|DATA`

Each message has a unique four-digit ID.

## ACK & Retry
- Receiver sends an ACK after processing a valid request.
- ACK timeout: 1500 ms.
- Maximum attempts: 3.
- Transmitter retries if no matching ACK is received.

## Duplicate Detection
The Receiver stores the last processed message ID. Duplicate requests are not processed again, but an ACK is sent again.

## Hardware
- ESP32
- LoRa SX1278
- Frequency: 433 MHz
- Sync Word: `0xF3`

## Files
- `transmitter.ino`
- `receiver.ino`

## Status
Packet validation, ACK, retry, basic duplicate detection, and LED indication are implemented.